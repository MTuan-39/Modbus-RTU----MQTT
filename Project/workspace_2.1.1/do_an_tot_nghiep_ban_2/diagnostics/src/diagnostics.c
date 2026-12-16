/*
 * diagnostics.c
 *
 *  Created on: Oct 6, 2026
 *      Author: Admin
 */
/*
 * diagnostics.c
 */
#include "os_sync.h"
#include "diagnostics.h"
#include "log.h"
#include "stm32f4xx_hal.h"
#include <string.h>

/* Điểm móc đồng bộ đa luồng (Ngày 4 sẽ gắn FreeRTOS Mutex tại đây) (đã thay) */
#define DIAG_LOCK()             OS_Sync_Lock(OS_MUTEX_DIAG)
#define DIAG_UNLOCK()           OS_Sync_Unlock(OS_MUTEX_DIAG)

#define DIAG_LOG_TAG        "DIAG"

/* Mục quản lý lỗi lưu trong RAM */
typedef struct
{
    bool               active;
    bool               in_flight;
    Diag_ErrorRecord_t record;
} Diag_RamSlot_t;

/* Cache quản lý các lỗi MQTT đang Pending trên Flash W25Q32 */
typedef struct
{
    bool               active;
    bool               in_flight;
    uint16_t           flash_slot;
    Diag_ErrorRecord_t record;
} Diag_FlashCache_t;

static Diag_RamSlot_t    g_ram_slots[DIAG_MAX_RAM_RECORDS];
static Diag_FlashCache_t g_flash_cache[DIAG_MAX_FLASH_PENDING];

static Module_State_t    g_diag_state      = MODULE_STATE_UNINIT;
static uint32_t          g_next_event_id   = 1UL;
static W25QXX_JEDEC_ID_t g_jedec_id        = {0};
static uint16_t          g_corrupt_cnt     = 0U;
static uint32_t          g_recovered_cnt   = 0UL;
static uint32_t          g_duplicate_cnt   = 0UL;
static uint32_t          g_lost_cnt        = 0UL;
static uint32_t          g_confirmed_cnt   = 0UL;

const char *Diagnostics_SourceToStr(Diag_SourceModule_t src)
{
    switch (src)
    {
        case DIAG_SRC_CONFIG:         return "CONFIG";
        case DIAG_SRC_MODBUS_MASTER:  return "MB_MASTER";
        case DIAG_SRC_MODBUS_POLLING: return "MB_POLL";
        case DIAG_SRC_DATA_MAPPING:   return "DATA_MAP";
        case DIAG_SRC_STORAGE:        return "STORAGE";
        case DIAG_SRC_NETWORK:        return "NETWORK";
        case DIAG_SRC_MQTT_CLIENT:    return "MQTT";
        case DIAG_SRC_SYSTEM_CTRL:    return "SYS_CTRL";
        default:                      return "UNKNOWN";
    }
}

static void Diag_CopyMsg(char *dst, const char *src, size_t dst_size)
{
    if ((dst == NULL) || (dst_size == 0U))
    {
        return;
    }

    memset(dst, 0, dst_size);
    if (src != NULL)
    {
        strncpy(dst, src, dst_size - 1U);
        dst[dst_size - 1U] = '\0';
    }
}

static bool Diag_IsSameIncident(
    const Diag_ErrorRecord_t *rec,
    const Diag_ReportInput_t *in
)
{
    return (rec->source_module  == in->source_module) &&
           (rec->error_code     == in->error_code)    &&
           (rec->context_param1 == in->context_param1);
}

static void Diag_LogNewRecord(const Diag_ErrorRecord_t *rec)
{
    const char *store_str = (rec->storage_type == DIAG_STORE_FLASH) ? "FLASH" : "RAM";
    const char *src_str   = Diagnostics_SourceToStr(rec->source_module);

    if (rec->severity >= DIAG_SEV_ERROR)
    {
        LOG_E(DIAG_LOG_TAG,
              "ID=%lu [%s][%s] code=%u p1=%lu p2=%lu msg=%s",
              (unsigned long)rec->event_id,
              store_str,
              src_str,
              (unsigned int)rec->error_code,
              (unsigned long)rec->context_param1,
              (unsigned long)rec->context_param2,
              rec->context_msg);
    }
    else if (rec->severity == DIAG_SEV_WARNING)
    {
        LOG_W(DIAG_LOG_TAG,
              "ID=%lu [%s][%s] code=%u p1=%lu p2=%lu msg=%s",
              (unsigned long)rec->event_id,
              store_str,
              src_str,
              (unsigned int)rec->error_code,
              (unsigned long)rec->context_param1,
              (unsigned long)rec->context_param2,
              rec->context_msg);
    }
    else
    {
        LOG_I(DIAG_LOG_TAG,
              "ID=%lu [%s][%s] code=%u p1=%lu msg=%s",
              (unsigned long)rec->event_id,
              store_str,
              src_str,
              (unsigned int)rec->error_code,
              (unsigned long)rec->context_param1,
              rec->context_msg);
    }
}

/* Kiểm tra sự cố đã tồn tại trong RAM hoặc Flash cache hay chưa */
static bool Diag_CheckAndUpdateDuplicate(
    const Diag_ReportInput_t *in,
    uint32_t *out_existing_id
)
{
    for (uint16_t i = 0U; i < DIAG_MAX_FLASH_PENDING; i++)
    {
        if (g_flash_cache[i].active &&
            Diag_IsSameIncident(&g_flash_cache[i].record, in))
        {
            if (g_flash_cache[i].record.occurrence_count < 0xFFFFU)
            {
                g_flash_cache[i].record.occurrence_count++;
            }
            g_duplicate_cnt++;
            if (out_existing_id != NULL)
            {
                *out_existing_id = g_flash_cache[i].record.event_id;
            }
            return true;
        }
    }

    for (uint16_t i = 0U; i < DIAG_MAX_RAM_RECORDS; i++)
    {
        if (g_ram_slots[i].active &&
            Diag_IsSameIncident(&g_ram_slots[i].record, in))
        {
            if (g_ram_slots[i].record.occurrence_count < 0xFFFFU)
            {
                g_ram_slots[i].record.occurrence_count++;
            }
            g_duplicate_cnt++;
            if (out_existing_id != NULL)
            {
                *out_existing_id = g_ram_slots[i].record.event_id;
            }
            return true;
        }
    }

    return false;
}

static bool Diag_SaveToRam(const Diag_ErrorRecord_t *rec)
{
    for (uint16_t i = 0U; i < DIAG_MAX_RAM_RECORDS; i++)
    {
        if (!g_ram_slots[i].active)
        {
            g_ram_slots[i].active              = true;
            g_ram_slots[i].in_flight           = false;
            g_ram_slots[i].record              = *rec;
            g_ram_slots[i].record.storage_type = DIAG_STORE_RAM;
            return true;
        }
    }
    return false;
}

static bool Diag_AddToFlashCache(uint16_t flash_slot, const Diag_ErrorRecord_t *rec)
{
    for (uint16_t i = 0U; i < DIAG_MAX_FLASH_PENDING; i++)
    {
        if (!g_flash_cache[i].active)
        {
            g_flash_cache[i].active              = true;
            g_flash_cache[i].in_flight           = false;
            g_flash_cache[i].flash_slot          = flash_slot;
            g_flash_cache[i].record              = *rec;
            g_flash_cache[i].record.storage_type = DIAG_STORE_FLASH;
            return true;
        }
    }
    return false;
}

/* Quét toàn bộ vùng lỗi trên W25Q32 để khôi phục bản ghi PENDING và nối tiếp event_id */
static void Diag_RecoverFromFlash(void)
{
    uint32_t max_event_id = 0UL;
    g_corrupt_cnt         = 0U;
    g_recovered_cnt       = 0UL;

    for (uint16_t slot = 0U; slot < FLASH_DIAG_MAX_SLOTS; slot++)
    {
        Flash_ErrorRecord_t raw;
        Gateway_Status_t st = FlashErrorStore_ReadSlot(slot, &raw);

        if (st == GW_ERR_NOT_FOUND)
        {
            continue;
        }

        if (st == GW_ERR_CRC)
        {
            g_corrupt_cnt++;
            continue;
        }

        if (st != GW_OK)
        {
            g_diag_state = MODULE_STATE_DEGRADED;
            break;
        }

        if (raw.event_id > max_event_id)
        {
            max_event_id = raw.event_id;
        }

        if (raw.reported_flag == FLASH_ERR_FLAG_PENDING)
        {
            Diag_ErrorRecord_t rec;
            memset(&rec, 0, sizeof(rec));
            rec.event_id         = raw.event_id;
            rec.timestamp_ms     = raw.timestamp_ms;
            rec.error_code       = raw.error_code;
            rec.source_module    = (Diag_SourceModule_t)raw.source_module;
            rec.severity         = (Diag_Severity_t)raw.severity;
            rec.storage_type     = DIAG_STORE_FLASH;
            rec.context_param1   = raw.context_param1;
            rec.context_param2   = raw.context_param2;
            rec.occurrence_count = 1U;
            Diag_CopyMsg(rec.context_msg, raw.context_msg, sizeof(rec.context_msg));

            if (Diag_AddToFlashCache(slot, &rec))
            {
                g_recovered_cnt++;
            }
            else
            {
                g_lost_cnt++;
            }
        }
    }

    g_next_event_id = (max_event_id >= 0xFFFFFFFFUL) ? 1UL : (max_event_id + 1UL);
}

Gateway_Status_t Diagnostics_Init(void)
{
    DIAG_LOCK();

    memset(g_ram_slots, 0, sizeof(g_ram_slots));
    memset(g_flash_cache, 0, sizeof(g_flash_cache));
    memset(&g_jedec_id, 0, sizeof(g_jedec_id));

    g_next_event_id = 1UL;
    g_corrupt_cnt   = 0U;
    g_recovered_cnt = 0UL;
    g_duplicate_cnt = 0UL;
    g_lost_cnt      = 0UL;
    g_confirmed_cnt = 0UL;

    Gateway_Status_t flash_st = FlashErrorStore_Init(&g_jedec_id);
    if (flash_st == GW_OK)
    {
        g_diag_state = MODULE_STATE_READY;
        Diag_RecoverFromFlash();

        LOG_I(DIAG_LOG_TAG,
              "W25Q32 OK JEDEC=0x%02X-0x%02X-0x%02X | Recovered=%lu Corrupt=%u NextID=%lu",
              g_jedec_id.manufacturer_id,
              g_jedec_id.memory_type,
              g_jedec_id.capacity_id,
              (unsigned long)g_recovered_cnt,
              (unsigned int)g_corrupt_cnt,
              (unsigned long)g_next_event_id);
    }
    else
    {
        /* Flash lỗi -> chạy suy giảm (chỉ lưu RAM), không làm treo hệ thống */
        g_diag_state = MODULE_STATE_DEGRADED;
        LOG_E(DIAG_LOG_TAG,
              "W25Q32 INIT FAILED (JEDEC=0x%02X-0x%02X-0x%02X) -> DEGRADED",
              g_jedec_id.manufacturer_id,
              g_jedec_id.memory_type,
              g_jedec_id.capacity_id);
    }

    DIAG_UNLOCK();
    return (flash_st == GW_OK) ? GW_OK : GW_ERR_STORAGE;
}

Diag_RecordStatus_t Diagnostics_ReportError(
    const Diag_ReportInput_t *input,
    uint32_t *out_event_id
)
{
    if ((g_diag_state == MODULE_STATE_UNINIT) ||
        (input == NULL) ||
        (input->source_module == DIAG_SRC_NONE) ||
        (input->source_module >= DIAG_SRC_MAX))
    {
        return DIAG_REC_FAILED;
    }

    DIAG_LOCK();

    /* 1. Kiểm tra chống ghi trùng sự cố đang tồn tại */
    uint32_t existing_id = 0UL;
    if (Diag_CheckAndUpdateDuplicate(input, &existing_id))
    {
        if (out_event_id != NULL)
        {
            *out_event_id = existing_id;
        }
        DIAG_UNLOCK();
        return DIAG_REC_ALREADY_EXISTS;
    }

    /* 2. Khởi tạo bản ghi mới */
    Diag_ErrorRecord_t rec;
    memset(&rec, 0, sizeof(rec));
    rec.event_id         = g_next_event_id++;
    rec.timestamp_ms     = HAL_GetTick();
    rec.error_code       = input->error_code;
    rec.source_module    = input->source_module;
    rec.severity         = input->severity;
    rec.context_param1   = input->context_param1;
    rec.context_param2   = input->context_param2;
    rec.occurrence_count = 1U;
    Diag_CopyMsg(rec.context_msg, input->context_msg, sizeof(rec.context_msg));

    /* 3. Phân tuyến lưu trữ: lỗi MQTT -> Flash W25Q32; lỗi khác -> RAM */
    if (input->source_module == DIAG_SRC_MQTT_CLIENT)
    {
        bool saved_flash = false;

        if (FlashErrorStore_IsReady())
        {
            Flash_ErrorRecord_t f_rec;
            memset(&f_rec, 0, sizeof(f_rec));
            f_rec.event_id       = rec.event_id;
            f_rec.timestamp_ms   = rec.timestamp_ms;
            f_rec.error_code     = rec.error_code;
            f_rec.source_module  = (uint8_t)rec.source_module;
            f_rec.severity       = (uint8_t)rec.severity;
            f_rec.context_param1 = rec.context_param1;
            f_rec.context_param2 = rec.context_param2;
            Diag_CopyMsg(f_rec.context_msg, rec.context_msg, sizeof(f_rec.context_msg));

            uint16_t slot_idx = 0U;
            if (FlashErrorStore_Append(&f_rec, &slot_idx) == GW_OK)
            {
                rec.storage_type = DIAG_STORE_FLASH;
                if (Diag_AddToFlashCache(slot_idx, &rec))
                {
                    saved_flash = true;
                }
            }
            else
            {
                g_diag_state = MODULE_STATE_DEGRADED;
            }
        }

        if (saved_flash)
        {
            if (out_event_id != NULL)
            {
                *out_event_id = rec.event_id;
            }
            DIAG_UNLOCK();
            Diag_LogNewRecord(&rec);
            return DIAG_REC_SUCCESS;
        }

        /* Fallback về RAM nếu ghi Flash thất bại */
        if (Diag_SaveToRam(&rec))
        {
            rec.storage_type = DIAG_STORE_RAM;
            if (out_event_id != NULL)
            {
                *out_event_id = rec.event_id;
            }
            DIAG_UNLOCK();
            Diag_LogNewRecord(&rec);
            return DIAG_REC_SUCCESS;
        }

        g_lost_cnt++;
        DIAG_UNLOCK();
        return DIAG_REC_FAILED;
    }

    /* Lỗi thường (không phải MQTT) -> lưu RAM */
    if (Diag_SaveToRam(&rec))
    {
        rec.storage_type = DIAG_STORE_RAM;
        if (out_event_id != NULL)
        {
            *out_event_id = rec.event_id;
        }
        DIAG_UNLOCK();
        Diag_LogNewRecord(&rec);
        return DIAG_REC_SUCCESS;
    }

    g_lost_cnt++;
    DIAG_UNLOCK();
    return DIAG_REC_FAILED;
}

Gateway_Status_t Diagnostics_GetNextPending(Diag_ErrorRecord_t *out_record)
{
    if (out_record == NULL)
    {
        return GW_ERR_PARAM;
    }

    if (g_diag_state == MODULE_STATE_UNINIT)
    {
        return GW_ERR_STORAGE;
    }

    DIAG_LOCK();

    /* Ưu tiên bản ghi lỗi MQTT trong Flash trước */
    for (uint16_t i = 0U; i < DIAG_MAX_FLASH_PENDING; i++)
    {
        if (g_flash_cache[i].active && !g_flash_cache[i].in_flight)
        {
            g_flash_cache[i].in_flight = true;
            *out_record                = g_flash_cache[i].record;
            DIAG_UNLOCK();
            return GW_OK;
        }
    }

    /* Tiếp theo là bản ghi lỗi thường trong RAM */
    for (uint16_t i = 0U; i < DIAG_MAX_RAM_RECORDS; i++)
    {
        if (g_ram_slots[i].active && !g_ram_slots[i].in_flight)
        {
            g_ram_slots[i].in_flight = true;
            *out_record              = g_ram_slots[i].record;
            DIAG_UNLOCK();
            return GW_OK;
        }
    }

    DIAG_UNLOCK();
    return GW_ERR_NOT_FOUND;
}

Gateway_Status_t Diagnostics_ConfirmPublished(uint32_t event_id)
{
    if (event_id == 0UL)
    {
        return GW_ERR_PARAM;
    }

    DIAG_LOCK();

    /* Tìm trong cache Flash */
    for (uint16_t i = 0U; i < DIAG_MAX_FLASH_PENDING; i++)
    {
        if (g_flash_cache[i].active && (g_flash_cache[i].record.event_id == event_id))
        {
            Gateway_Status_t st = FlashErrorStore_MarkReported(g_flash_cache[i].flash_slot);
            if (st != GW_OK)
            {
                g_diag_state = MODULE_STATE_DEGRADED;
                DIAG_UNLOCK();
                return st;
            }

            memset(&g_flash_cache[i], 0, sizeof(g_flash_cache[i]));
            g_confirmed_cnt++;
            DIAG_UNLOCK();
            LOG_I(DIAG_LOG_TAG, "PUBACK confirmed FLASH EventID=%lu", (unsigned long)event_id);
            return GW_OK;
        }
    }

    /* Tìm trong RAM */
    for (uint16_t i = 0U; i < DIAG_MAX_RAM_RECORDS; i++)
    {
        if (g_ram_slots[i].active && (g_ram_slots[i].record.event_id == event_id))
        {
            memset(&g_ram_slots[i], 0, sizeof(g_ram_slots[i]));
            g_confirmed_cnt++;
            DIAG_UNLOCK();
            LOG_I(DIAG_LOG_TAG, "PUBACK confirmed RAM EventID=%lu", (unsigned long)event_id);
            return GW_OK;
        }
    }

    DIAG_UNLOCK();
    return GW_ERR_NOT_FOUND;
}

Gateway_Status_t Diagnostics_AbortPublish(uint32_t event_id)
{
    if (event_id == 0UL)
    {
        return GW_ERR_PARAM;
    }

    DIAG_LOCK();

    for (uint16_t i = 0U; i < DIAG_MAX_FLASH_PENDING; i++)
    {
        if (g_flash_cache[i].active && (g_flash_cache[i].record.event_id == event_id))
        {
            g_flash_cache[i].in_flight = false;
            DIAG_UNLOCK();
            return GW_OK;
        }
    }

    for (uint16_t i = 0U; i < DIAG_MAX_RAM_RECORDS; i++)
    {
        if (g_ram_slots[i].active && (g_ram_slots[i].record.event_id == event_id))
        {
            g_ram_slots[i].in_flight = false;
            DIAG_UNLOCK();
            return GW_OK;
        }
    }

    DIAG_UNLOCK();
    return GW_ERR_NOT_FOUND;
}

Gateway_Status_t Diagnostics_ReclaimFlash(void)
{
    return FlashErrorStore_Reclaim(false);
}

Gateway_Status_t Diagnostics_ClearAll(bool include_flash)
{
    DIAG_LOCK();
    memset(g_ram_slots, 0, sizeof(g_ram_slots));

    Gateway_Status_t st = GW_OK;
    if (include_flash)
    {
        memset(g_flash_cache, 0, sizeof(g_flash_cache));
        if (FlashErrorStore_IsReady())
        {
            st = FlashErrorStore_Reclaim(true);
        }
    }

    DIAG_UNLOCK();
    return st;
}

Module_State_t Diagnostics_GetState(void)
{
    return g_diag_state;
}

void Diagnostics_GetStats(Diag_Stats_t *out_stats)
{
    if (out_stats == NULL)
    {
        return;
    }

    DIAG_LOCK();

    uint16_t ram_cnt   = 0U;
    uint16_t flash_cnt = 0U;

    for (uint16_t i = 0U; i < DIAG_MAX_RAM_RECORDS; i++)
    {
        if (g_ram_slots[i].active)
        {
            ram_cnt++;
        }
    }

    for (uint16_t i = 0U; i < DIAG_MAX_FLASH_PENDING; i++)
    {
        if (g_flash_cache[i].active)
        {
            flash_cnt++;
        }
    }

    out_stats->state                 = g_diag_state;
    out_stats->flash_ready           = FlashErrorStore_IsReady();
    out_stats->flash_jedec_id        = g_jedec_id;
    out_stats->ram_pending_count     = ram_cnt;
    out_stats->flash_pending_count   = flash_cnt;
    out_stats->total_pending_count   = (uint16_t)(ram_cnt + flash_cnt);
    out_stats->flash_corrupt_count   = g_corrupt_cnt;
    out_stats->recovered_flash_count = g_recovered_cnt;
    out_stats->duplicate_count       = g_duplicate_cnt;
    out_stats->lost_event_count      = g_lost_cnt;
    out_stats->confirmed_count       = g_confirmed_cnt;

    DIAG_UNLOCK();
}


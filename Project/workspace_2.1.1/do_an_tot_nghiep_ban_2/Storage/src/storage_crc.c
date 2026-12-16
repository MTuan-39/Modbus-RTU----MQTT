/*
 * storage_crc.c
 *
 *  Created on: Oct 8, 2026
 *      Author: Admin
 */

/*
 * storage_crc.c
 */
#include "os_sync.h"
#include "storage_crc.h"
#include "crc32.h"
#include <stddef.h>
#include <string.h>

/* Điểm móc đồng bộ truy cập bus SPI1 (Ngày 4 sẽ gắn FreeRTOS Mutex tại đây) (đã thay) */
#define FLASH_STORE_LOCK()      OS_Sync_Lock(OS_MUTEX_FLASH)
#define FLASH_STORE_UNLOCK()    OS_Sync_Unlock(OS_MUTEX_FLASH)

#define FLASH_CRC_PAYLOAD_LEN   offsetof(Flash_ErrorRecord_t, crc32)
#define FLASH_COMMIT_OFFSET     offsetof(Flash_ErrorRecord_t, commit_flag)
#define FLASH_REPORTED_OFFSET   offsetof(Flash_ErrorRecord_t, reported_flag)

static bool     g_flash_ready     = false;
static uint16_t g_next_free_slot  = 0U;

static uint32_t FlashStore_SlotToAddr(uint16_t slot_index)
{
    return FLASH_REGION_DIAG_ERR_ADDR + ((uint32_t)slot_index * FLASH_DIAG_SLOT_SIZE);
}

static bool FlashStore_IsSlotErased(const Flash_ErrorRecord_t *rec)
{
    const uint8_t *raw = (const uint8_t *)rec;
    for (size_t i = 0U; i < sizeof(Flash_ErrorRecord_t); i++)
    {
        if (raw[i] != 0xFFU)
        {
            return false;
        }
    }
    return true;
}

static bool FlashStore_VerifyRecord(const Flash_ErrorRecord_t *rec)
{
    if ((rec->magic != FLASH_ERR_RECORD_MAGIC) ||
        (rec->commit_flag != FLASH_ERR_COMMIT_VALID))
    {
        return false;
    }

    uint32_t calc_crc = CRC32_Compute((const uint8_t *)rec, FLASH_CRC_PAYLOAD_LEN);
    return (calc_crc == rec->crc32);
}

static void FlashStore_ScanNextFreeSlot(void)
{
    Flash_ErrorRecord_t tmp;
    g_next_free_slot = FLASH_DIAG_MAX_SLOTS;

    for (uint16_t i = 0U; i < FLASH_DIAG_MAX_SLOTS; i++)
    {
        if (BSP_W25QXX_Read(FlashStore_SlotToAddr(i), (uint8_t *)&tmp, sizeof(tmp)) != HAL_OK)
        {
            break;
        }

        if (FlashStore_IsSlotErased(&tmp))
        {
            g_next_free_slot = i;
            return;
        }
    }
}

Gateway_Status_t FlashErrorStore_Init(W25QXX_JEDEC_ID_t *out_jedec_id)
{
    W25QXX_JEDEC_ID_t jedec = {0};

    FLASH_STORE_LOCK();

    if (BSP_W25QXX_Init() != HAL_OK)
    {
        g_flash_ready = false;
        FLASH_STORE_UNLOCK();
        return GW_ERR_STORAGE;
    }

    if (BSP_W25QXX_ReadID(&jedec) != HAL_OK)
    {
        g_flash_ready = false;
        FLASH_STORE_UNLOCK();
        return GW_ERR_STORAGE;
    }

    if (out_jedec_id != NULL)
    {
        *out_jedec_id = jedec;
    }
    /* Kiem tra JEDEC ID cua chip Flash SPI NOR:
         * - Manufacturer ID:
         *     + 0xEF = Winbond (W25Q32 tren mach PCB that)
         *     + 0xC8 = GigaDevice (GD25Q16 han san tren Mini Kit STM32F407VET6)
         * - Memory Type:     0x40 (SPI NOR Flash chuan)
         * - Capacity ID:
         *     + 0x16 = 4 MB (W25Q32 tren PCB that)
         *     + 0x15 = 2 MB (W25Q16 / GD25Q16 tren Mini Kit)
         * Luu y khi sang PCB that: co the giu nguyen hoac khoa cung 0xEF-0x40-0x16.
         */
        bool mfr_ok = (jedec.manufacturer_id == W25Q32_JEDEC_MFR_ID) ||
                      (jedec.manufacturer_id == 0xC8U); /* [MINI KIT] GigaDevice */

        bool cap_ok = (jedec.capacity_id == W25Q32_JEDEC_CAPACITY_ID) ||
                      (jedec.capacity_id == 0x15U);     /* [MINI KIT] 2 MB (16 Mbit) */

        if ((!mfr_ok) || (jedec.memory_type != W25Q32_JEDEC_MEM_TYPE) || (!cap_ok))
        {
            g_flash_ready = false;
            FLASH_STORE_UNLOCK();
            return GW_ERR_STORAGE;
        }

    FlashStore_ScanNextFreeSlot();
    g_flash_ready = true;

    FLASH_STORE_UNLOCK();
    return GW_OK;
}

bool FlashErrorStore_IsReady(void)
{
    return g_flash_ready;
}

Gateway_Status_t FlashErrorStore_Append(
    const Flash_ErrorRecord_t *record,
    uint16_t *out_slot_index
)
{
    if (!g_flash_ready)
    {
        return GW_ERR_STORAGE;
    }

    if (record == NULL)
    {
        return GW_ERR_PARAM;
    }

    FLASH_STORE_LOCK();

    /* Nếu hết slot trống, thử thu hồi các sector đã báo cáo hết */
    if (g_next_free_slot >= FLASH_DIAG_MAX_SLOTS)
    {
        FLASH_STORE_UNLOCK();
        (void)FlashErrorStore_Reclaim(false);
        FLASH_STORE_LOCK();

        if (g_next_free_slot >= FLASH_DIAG_MAX_SLOTS)
        {
            FLASH_STORE_UNLOCK();
            return GW_ERR_NO_MEMORY;
        }
    }

    Flash_ErrorRecord_t flash_rec = *record;
    flash_rec.magic         = FLASH_ERR_RECORD_MAGIC;
    flash_rec.crc32         = CRC32_Compute((const uint8_t *)&flash_rec, FLASH_CRC_PAYLOAD_LEN);
    flash_rec.commit_flag   = 0xFFU;
    flash_rec.reported_flag = FLASH_ERR_FLAG_PENDING;
    memset(flash_rec.reserved, 0xFF, sizeof(flash_rec.reserved));

    uint16_t slot = g_next_free_slot;
    uint32_t addr = FlashStore_SlotToAddr(slot);

    /* Pha 1: Ghi payload + CRC32 (56 byte đầu) */
    if (BSP_W25QXX_Write(addr, (const uint8_t *)&flash_rec, FLASH_COMMIT_OFFSET) != HAL_OK)
    {
        FLASH_STORE_UNLOCK();
        return GW_ERR_STORAGE;
    }

    /* Pha 2: Ghi byte commit_flag = 0xAA để xác nhận bản ghi hoàn chỉnh */
    uint8_t commit = FLASH_ERR_COMMIT_VALID;
    if (BSP_W25QXX_Write(addr + FLASH_COMMIT_OFFSET, &commit, 1U) != HAL_OK)
    {
        FLASH_STORE_UNLOCK();
        return GW_ERR_STORAGE;
    }

    g_next_free_slot++;
    if (out_slot_index != NULL)
    {
        *out_slot_index = slot;
    }

    FLASH_STORE_UNLOCK();
    return GW_OK;
}

Gateway_Status_t FlashErrorStore_ReadSlot(
    uint16_t slot_index,
    Flash_ErrorRecord_t *out_record
)
{
    if (!g_flash_ready)
    {
        return GW_ERR_STORAGE;
    }

    if ((out_record == NULL) || (slot_index >= FLASH_DIAG_MAX_SLOTS))
    {
        return GW_ERR_PARAM;
    }

    FLASH_STORE_LOCK();

    Flash_ErrorRecord_t tmp;
    if (BSP_W25QXX_Read(FlashStore_SlotToAddr(slot_index), (uint8_t *)&tmp, sizeof(tmp)) != HAL_OK)
    {
        FLASH_STORE_UNLOCK();
        return GW_ERR_STORAGE;
    }

    FLASH_STORE_UNLOCK();

    if (FlashStore_IsSlotErased(&tmp))
    {
        return GW_ERR_NOT_FOUND;
    }

    if (!FlashStore_VerifyRecord(&tmp))
    {
        return GW_ERR_CRC;
    }

    *out_record = tmp;
    return GW_OK;
}

Gateway_Status_t FlashErrorStore_MarkReported(uint16_t slot_index)
{
    if (!g_flash_ready)
    {
        return GW_ERR_STORAGE;
    }

    if (slot_index >= FLASH_DIAG_MAX_SLOTS)
    {
        return GW_ERR_PARAM;
    }

    FLASH_STORE_LOCK();

    /* NOR Flash cho phép ghi 1 byte từ 0xFF -> 0x00 trực tiếp không cần Erase */
    uint8_t reported = FLASH_ERR_FLAG_REPORTED;
    uint32_t addr    = FlashStore_SlotToAddr(slot_index) + FLASH_REPORTED_OFFSET;

    HAL_StatusTypeDef st = BSP_W25QXX_Write(addr, &reported, 1U);

    FLASH_STORE_UNLOCK();
    return (st == HAL_OK) ? GW_OK : GW_ERR_STORAGE;
}

Gateway_Status_t FlashErrorStore_Reclaim(bool force_erase)
{
    if (!g_flash_ready)
    {
        return GW_ERR_STORAGE;
    }

    FLASH_STORE_LOCK();

    for (uint8_t sec = 0U; sec < FLASH_REGION_DIAG_ERR_SECTORS; sec++)
    {
        bool has_pending = false;
        bool has_used    = false;

        if (!force_erase)
        {
            uint16_t start_slot = (uint16_t)(sec * FLASH_DIAG_SLOTS_PER_SECTOR);
            uint16_t end_slot   = (uint16_t)(start_slot + FLASH_DIAG_SLOTS_PER_SECTOR);

            for (uint16_t i = start_slot; i < end_slot; i++)
            {
                Flash_ErrorRecord_t tmp;
                if (BSP_W25QXX_Read(FlashStore_SlotToAddr(i), (uint8_t *)&tmp, sizeof(tmp)) != HAL_OK)
                {
                    FLASH_STORE_UNLOCK();
                    return GW_ERR_STORAGE;
                }

                if (!FlashStore_IsSlotErased(&tmp))
                {
                    has_used = true;
                    if (FlashStore_VerifyRecord(&tmp) &&
                        (tmp.reported_flag == FLASH_ERR_FLAG_PENDING))
                    {
                        has_pending = true;
                        break;
                    }
                }
            }
        }

        if (force_erase || (has_used && !has_pending))
        {
            uint32_t sec_addr = FLASH_REGION_DIAG_ERR_ADDR + ((uint32_t)sec * W25QXX_SECTOR_SIZE);
            if (BSP_W25QXX_EraseSector(sec_addr) != HAL_OK)
            {
                FLASH_STORE_UNLOCK();
                return GW_ERR_STORAGE;
            }
        }
    }

    FlashStore_ScanNextFreeSlot();

    FLASH_STORE_UNLOCK();
    return GW_OK;
}

void FlashErrorStore_GetStats(
    uint16_t *out_used_slots,
    uint16_t *out_pending_count,
    uint16_t *out_corrupt_count
)
{
    uint16_t used    = 0U;
    uint16_t pending = 0U;
    uint16_t corrupt = 0U;

    if (g_flash_ready)
    {
        FLASH_STORE_LOCK();

        for (uint16_t i = 0U; i < FLASH_DIAG_MAX_SLOTS; i++)
        {
            Flash_ErrorRecord_t tmp;
            if (BSP_W25QXX_Read(FlashStore_SlotToAddr(i), (uint8_t *)&tmp, sizeof(tmp)) != HAL_OK)
            {
                break;
            }

            if (FlashStore_IsSlotErased(&tmp))
            {
                continue;
            }

            used++;
            if (!FlashStore_VerifyRecord(&tmp))
            {
                corrupt++;
            }
            else if (tmp.reported_flag == FLASH_ERR_FLAG_PENDING)
            {
                pending++;
            }
        }

        FLASH_STORE_UNLOCK();
    }

    if (out_used_slots    != NULL) { *out_used_slots    = used;    }
    if (out_pending_count != NULL) { *out_pending_count = pending; }
    if (out_corrupt_count != NULL) { *out_corrupt_count = corrupt; }
}

/*
 * modbus_service.c
 */
#include "modbus_service.h"
#include "config_service.h"
#include "modbus_master.h"
#include "data_mapping.h"
#include "storage_service.h"
#include "diagnostics.h"
#include "log.h"
#include <string.h>

#define MB_POLL_LOG_TAG         "MB_POLL"

static Modbus_SlaveRuntime_t g_slave_rt[CONFIG_MAX_SLAVES];
static uint8_t               g_slave_count   = 0U;
static Module_State_t        g_service_state = MODULE_STATE_UNINIT;

/* So sánh thời gian an toàn khi bộ đếm uint32_t tràn (wrap-around) */
static bool ModbusService_IsTimeDue(uint32_t now_ms, uint32_t target_ms)
{
    return ((int32_t)(now_ms - target_ms) >= 0);
}

/* Cập nhật trạng thái tổng thể của module (RUNNING hoặc DEGRADED nếu có Slave Offline) */
static void ModbusService_UpdateModuleState(void)
{
    if ((g_service_state != MODULE_STATE_RUNNING) &&
        (g_service_state != MODULE_STATE_DEGRADED))
    {
        return;
    }

    bool any_offline = false;
    for (uint8_t i = 0U; i < g_slave_count; i++)
    {
        if (g_slave_rt[i].enabled &&
            (g_slave_rt[i].state == MODBUS_SLAVE_OFFLINE))
        {
            any_offline = true;
            break;
        }
    }

    g_service_state = any_offline ? MODULE_STATE_DEGRADED : MODULE_STATE_RUNNING;
}

/* Thực hiện 1 lượt hỏi cho Slave tại vị trí index */
static void ModbusService_PollSingleSlave(uint8_t index, uint32_t now_ms)
{
    const Slave_ConfigEntry_t *cfg = ConfigService_GetSlaveByIndex(index);
    if ((cfg == NULL) || (!cfg->enabled))
    {
        return;
    }

    Modbus_SlaveRuntime_t *rt = &g_slave_rt[index];
    Modbus_TransactionResult_t tx_res;

    Modbus_Status_t mb_st = ModbusMaster_ExecuteRead(&cfg->transaction, &tx_res);
    rt->last_modbus_err = mb_st;

    if (mb_st == MODBUS_OK)
    {
        DataMapping_Result_t map_res;
        Gateway_Status_t map_st = DataMapping_ProcessRegisters(
            cfg->slave_id,
            &cfg->decoder,
            tx_res.registers,
            tx_res.reg_count,
            now_ms,
            &map_res
        );

        rt->last_mapping_err = map_st;

        if (map_st == GW_OK)
        {
            if (rt->state == MODBUS_SLAVE_OFFLINE)
            {
                LOG_I(MB_POLL_LOG_TAG, "Slave %u recovered ONLINE", (unsigned int)cfg->slave_id);
            }

            rt->state       = MODBUS_SLAVE_ONLINE;
            rt->retry_count = 0U;
            rt->last_ok_ms  = now_ms;
            rt->ok_count++;
        }
        else
        {
            rt->fail_count++;

            Diag_ReportInput_t err_in = {
                .source_module  = DIAG_SRC_DATA_MAPPING,
                .error_code     = (uint16_t)map_st,
                .severity       = DIAG_SEV_ERROR,
                .context_param1 = cfg->slave_id,
                .context_param2 = map_res.last_data_id,
                .context_msg    = "Data mapping failed"
            };
            (void)Diagnostics_ReportError(&err_in, NULL);
        }

        /* Hoàn tất chu kỳ, hẹn lượt đọc tiếp theo theo polling_interval_ms */
        rt->next_poll_ms = now_ms + cfg->polling.polling_interval_ms;
        return;
    }

    /* Giao dịch Modbus thất bại */
    rt->fail_count++;

    /* Nếu Slave đã Offline sẵn: giữ trạng thái Offline, chờ chu kỳ polling kế tiếp để thử phục hồi */
    if (rt->state == MODBUS_SLAVE_OFFLINE)
    {
        rt->next_poll_ms = now_ms + cfg->polling.polling_interval_ms;
        return;
    }

    rt->retry_count++;

    uint8_t max_retry = (cfg->polling.retry_limit > 0U) ? cfg->polling.retry_limit : 1U;
    if (rt->retry_count < max_retry)
    {
        /* Còn lượt Retry: chuyển sang RETRYING và chờ retry_delay_ms */
        rt->state        = MODBUS_SLAVE_RETRYING;
        rt->retry_total++;
        rt->next_poll_ms = now_ms + cfg->polling.retry_delay_ms;
    }
    else
    {
        /* Hết lượt Retry: đánh dấu Slave Offline và vô hiệu hóa dữ liệu RAM của Slave này */
        rt->state       = MODBUS_SLAVE_OFFLINE;
        rt->retry_count = 0U;
        rt->offline_count++;

        (void)StorageService_InvalidateBySlave(cfg->slave_id);

        /* Báo sự cố Slave Offline lên Diagnostics (lưu vào RAM) */
        Diag_ReportInput_t err_in = {
            .source_module  = DIAG_SRC_MODBUS_POLLING,
            .error_code     = (uint16_t)mb_st,
            .severity       = DIAG_SEV_ERROR,
            .context_param1 = cfg->slave_id,
            .context_param2 = rt->offline_count,
            .context_msg    = "Slave offline after retry"
        };
        (void)Diagnostics_ReportError(&err_in, NULL);

        rt->next_poll_ms = now_ms + cfg->polling.polling_interval_ms;
    }
}

Gateway_Status_t ModbusService_Init(void)
{
    memset(g_slave_rt, 0, sizeof(g_slave_rt));
    g_slave_count = ConfigService_GetSlaveCount();

    if ((g_slave_count == 0U) || (g_slave_count > CONFIG_MAX_SLAVES))
    {
        g_service_state = MODULE_STATE_FAULT;
        return GW_ERR_CONFIG;
    }

    for (uint8_t i = 0U; i < g_slave_count; i++)
    {
        const Slave_ConfigEntry_t *cfg = ConfigService_GetSlaveByIndex(i);
        if (cfg == NULL)
        {
            g_service_state = MODULE_STATE_FAULT;
            return GW_ERR_CONFIG;
        }

        g_slave_rt[i].slave_id         = cfg->slave_id;
        g_slave_rt[i].enabled          = cfg->enabled;
        g_slave_rt[i].state            = MODBUS_SLAVE_UNKNOWN;
        g_slave_rt[i].last_modbus_err  = MODBUS_OK;
        g_slave_rt[i].last_mapping_err = GW_OK;
        g_slave_rt[i].next_poll_ms     = 0U;
    }

    g_service_state = MODULE_STATE_READY;
    return GW_OK;
}

Gateway_Status_t ModbusService_Start(void)
{
    if ((g_service_state != MODULE_STATE_READY) &&
        (g_service_state != MODULE_STATE_STOPPED))
    {
        return GW_ERR_INTERNAL;
    }

    g_service_state = MODULE_STATE_RUNNING;
    return GW_OK;
}

Gateway_Status_t ModbusService_Stop(void)
{
    if (g_service_state == MODULE_STATE_UNINIT)
    {
        return GW_ERR_INTERNAL;
    }

    g_service_state = MODULE_STATE_STOPPED;
    return GW_OK;
}

Gateway_Status_t ModbusService_Pause(void)
{
    if ((g_service_state != MODULE_STATE_RUNNING) &&
        (g_service_state != MODULE_STATE_DEGRADED))
    {
        return GW_ERR_INTERNAL;
    }

    g_service_state = MODULE_STATE_PAUSED;
    return GW_OK;
}

Gateway_Status_t ModbusService_Resume(void)
{
    if (g_service_state != MODULE_STATE_PAUSED)
    {
        return GW_ERR_INTERNAL;
    }

    g_service_state = MODULE_STATE_RUNNING;
    ModbusService_UpdateModuleState();
    return GW_OK;
}

void ModbusService_Process(uint32_t now_ms)
{
    if ((g_service_state != MODULE_STATE_RUNNING) &&
        (g_service_state != MODULE_STATE_DEGRADED))
    {
        return;
    }

    /* Tránh xung đột nếu bus Modbus Master đang bận */
    if (ModbusMaster_IsBusy())
    {
        return;
    }

    for (uint8_t i = 0U; i < g_slave_count; i++)
    {
        if (!g_slave_rt[i].enabled)
        {
            continue;
        }

        if (ModbusService_IsTimeDue(now_ms, g_slave_rt[i].next_poll_ms))
        {
            ModbusService_PollSingleSlave(i, now_ms);
            /* Mỗi lượt Process chỉ thực hiện 1 giao dịch bus để không chiếm CPU quá lâu */
            break;
        }
    }

    ModbusService_UpdateModuleState();
}

Module_State_t ModbusService_GetState(void)
{
    return g_service_state;
}

uint8_t ModbusService_GetSlaveCount(void)
{
    return g_slave_count;
}

Gateway_Status_t ModbusService_GetSlaveRuntime(
    uint8_t slave_id,
    Modbus_SlaveRuntime_t *out_rt
)
{
    if (out_rt == NULL)
    {
        return GW_ERR_PARAM;
    }

    for (uint8_t i = 0U; i < g_slave_count; i++)
    {
        if (g_slave_rt[i].slave_id == slave_id)
        {
            *out_rt = g_slave_rt[i];
            return GW_OK;
        }
    }

    return GW_ERR_NOT_FOUND;
}

Gateway_Status_t ModbusService_GetSlaveRuntimeByIndex(
    uint8_t index,
    Modbus_SlaveRuntime_t *out_rt
)
{
    if ((out_rt == NULL) || (index >= g_slave_count))
    {
        return GW_ERR_PARAM;
    }

    *out_rt = g_slave_rt[index];
    return GW_OK;
}

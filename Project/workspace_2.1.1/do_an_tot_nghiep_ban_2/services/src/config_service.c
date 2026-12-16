/*
 * config_service.c
 */
#include "config_service.h"
#include "config_slave/sht20.h"

/* Bảng cấu hình Slave tĩnh (sau này thêm cảm biến chỉ cần thêm 1 phần tử ở đây) */
static const Slave_ConfigEntry_t g_default_slaves[] =
{
    {
        .slave_id = SHT20_SLAVE_ID,
        .enabled  = true,
        .transaction =
        {
            .slave_addr    = SHT20_SLAVE_ID,
            .function_code = SHT20_FUNCTION_CODE,
            .start_reg     = SHT20_READ_START_REG,
            .reg_qty       = SHT20_READ_REG_COUNT,
            .timeout_ms    = SHT20_TX_TIMEOUT_MS
        },
        .decoder =
        {
            .item_count = 2U,
            .items =
            {
                {
                    .data_id    = SHT20_DATA_ID_TEMP,
                    .reg_offset = SHT20_OFFSET_TEMP,
                    .reg_count  = 1U,
                    .data_type  = GW_DTYPE_INT16,
                    .byte_order = GW_BYTE_ORDER_BIG_ENDIAN,
                    .word_order = GW_WORD_ORDER_AB_CD,
                    .scale      = SHT20_TEMP_SCALE,
                    .offset     = SHT20_TEMP_OFFSET
                },
                {
                    .data_id    = SHT20_DATA_ID_HUMI,
                    .reg_offset = SHT20_OFFSET_HUMI,
                    .reg_count  = 1U,
                    .data_type  = GW_DTYPE_UINT16,
                    .byte_order = GW_BYTE_ORDER_BIG_ENDIAN,
                    .word_order = GW_WORD_ORDER_AB_CD,
                    .scale      = SHT20_HUMI_SCALE,
                    .offset     = SHT20_HUMI_OFFSET
                }
            }
        },
        .polling =
        {
            .polling_interval_ms = SHT20_POLLING_INTERVAL_MS,
            .retry_limit         = SHT20_RETRY_LIMIT,
            .retry_delay_ms      = SHT20_RETRY_DELAY_MS
        }
    }
};

#define DEFAULT_SLAVE_COUNT \
    ((uint8_t)(sizeof(g_default_slaves) / sizeof(g_default_slaves[0])))

static bool g_config_initialized = false;

Gateway_Status_t ConfigService_Init(void)
{
    if (DEFAULT_SLAVE_COUNT > CONFIG_MAX_SLAVES)
    {
        return GW_ERR_CONFIG;
    }

    for (uint8_t i = 0U; i < DEFAULT_SLAVE_COUNT; i++)
    {
        const Modbus_TransactionConfig_t *tx = &g_default_slaves[i].transaction;
        const Modbus_DecoderConfig_t *dec    = &g_default_slaves[i].decoder;

        if ((tx->slave_addr == 0U) || (tx->slave_addr > 247U) ||
            (tx->reg_qty == 0U) || (tx->reg_qty > 125U) ||
            (tx->timeout_ms == 0U) ||
            (dec->item_count > CONFIG_MAX_DECODER_ITEMS))
        {
            return GW_ERR_CONFIG;
        }
    }

    g_config_initialized = true;
    return GW_OK;
}

uint8_t ConfigService_GetSlaveCount(void)
{
    if (!g_config_initialized)
    {
        return 0U;
    }
    return DEFAULT_SLAVE_COUNT;
}

const Slave_ConfigEntry_t *ConfigService_GetSlaveByIndex(uint8_t index)
{
    if ((!g_config_initialized) || (index >= DEFAULT_SLAVE_COUNT))
    {
        return NULL;
    }
    return &g_default_slaves[index];
}

const Modbus_TransactionConfig_t *ConfigService_GetTransactionConfig(uint8_t slave_id)
{
    if (!g_config_initialized)
    {
        return NULL;
    }

    for (uint8_t i = 0U; i < DEFAULT_SLAVE_COUNT; i++)
    {
        if (g_default_slaves[i].slave_id == slave_id)
        {
            return &g_default_slaves[i].transaction;
        }
    }
    return NULL;
}

const Modbus_DecoderConfig_t *ConfigService_GetDecoderConfig(uint8_t slave_id)
{
    if (!g_config_initialized)
    {
        return NULL;
    }

    for (uint8_t i = 0U; i < DEFAULT_SLAVE_COUNT; i++)
    {
        if (g_default_slaves[i].slave_id == slave_id)
        {
            return &g_default_slaves[i].decoder;
        }
    }
    return NULL;
}

const Modbus_PollingConfig_t *ConfigService_GetPollingConfig(uint8_t slave_id)
{
    if (!g_config_initialized)
    {
        return NULL;
    }

    for (uint8_t i = 0U; i < DEFAULT_SLAVE_COUNT; i++)
    {
        if (g_default_slaves[i].slave_id == slave_id)
        {
            return &g_default_slaves[i].polling;
        }
    }
    return NULL;
}

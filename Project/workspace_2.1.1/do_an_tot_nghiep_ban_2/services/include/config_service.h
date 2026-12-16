/*
 * config_service.h
 *
 * Module Slave Config: quản lý cấu hình Slave theo hướng Data-driven
 */
#ifndef INCLUDE_CONFIG_SERVICE_H_
#define INCLUDE_CONFIG_SERVICE_H_

#include "gateway_types.h"

#define CONFIG_MAX_SLAVES           8U
#define CONFIG_MAX_DECODER_ITEMS    4U

/* Nhóm 1: Cấu hình giao dịch Modbus RTU (cấp cho Modbus Master) */
typedef struct
{
    uint8_t  slave_addr;
    uint8_t  function_code;
    uint16_t start_reg;
    uint16_t reg_qty;
    uint32_t timeout_ms;
} Modbus_TransactionConfig_t;

/* Thông tin ánh xạ 1 điểm dữ liệu từ mảng thanh ghi sang Data ID */
typedef struct
{
    uint16_t            data_id;
    uint8_t             reg_offset;     /* Vị trí thanh ghi tính từ start_reg */
    uint8_t             reg_count;      /* 1 thanh ghi (16-bit) hoặc 2 thanh ghi (32-bit) */
    Gateway_DataType_t  data_type;
    Gateway_ByteOrder_t byte_order;
    Gateway_WordOrder_t word_order;
    float               scale;          /* Giá trị thực = raw * scale + offset */
    float               offset;
} Decoder_ItemConfig_t;

/* Nhóm 2: Cấu hình giải mã (cấp cho Data Processing) */
typedef struct
{
    uint8_t              item_count;
    Decoder_ItemConfig_t items[CONFIG_MAX_DECODER_ITEMS];
} Modbus_DecoderConfig_t;

/* Nhóm 3: Cấu hình lập lịch & Retry (cấp cho Modbus Polling) */
typedef struct
{
    uint32_t polling_interval_ms;
    uint8_t  retry_limit;
    uint32_t retry_delay_ms;
} Modbus_PollingConfig_t;

/* Bản ghi cấu hình hoàn chỉnh của 1 Slave */
typedef struct
{
    uint8_t                    slave_id;
    bool                       enabled;
    Modbus_TransactionConfig_t transaction;
    Modbus_DecoderConfig_t     decoder;
    Modbus_PollingConfig_t     polling;
} Slave_ConfigEntry_t;

/* API khởi tạo và truy xuất cấu hình chỉ đọc (const) */
Gateway_Status_t ConfigService_Init(void);
uint8_t ConfigService_GetSlaveCount(void);
const Slave_ConfigEntry_t *ConfigService_GetSlaveByIndex(uint8_t index);
const Modbus_TransactionConfig_t *ConfigService_GetTransactionConfig(uint8_t slave_id);
const Modbus_DecoderConfig_t *ConfigService_GetDecoderConfig(uint8_t slave_id);
const Modbus_PollingConfig_t *ConfigService_GetPollingConfig(uint8_t slave_id);

#endif /* INCLUDE_CONFIG_SERVICE_H_ */


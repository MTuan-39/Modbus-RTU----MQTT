/*
 * modbus_types.h
 *
 * Kiểu dữ liệu và mã lỗi giao thức cho tầng Middleware Modbus
 */
#ifndef MODBUS_INCLUDE_MODBUS_TYPES_H_
#define MODBUS_INCLUDE_MODBUS_TYPES_H_

#include "gateway_types.h"

#define MODBUS_MAX_ADU_SIZE         256U
#define MODBUS_MAX_READ_REGS        16U
#define MODBUS_READ_REQ_FRAME_LEN   8U
#define MODBUS_EXCEPTION_FRAME_LEN  5U

typedef enum
{
    MODBUS_OK = 0,
    MODBUS_ERR_PARAM,
    MODBUS_ERR_BUSY,
    MODBUS_ERR_UART,
    MODBUS_ERR_TIMEOUT,
    MODBUS_ERR_CRC,
    MODBUS_ERR_INVALID_RESPONSE,
    MODBUS_ERR_EXCEPTION
} Modbus_Status_t;

/* Kết quả một giao dịch Modbus Master trả về */
typedef struct
{
    Modbus_Status_t status;
    uint8_t         exception_code;
    uint16_t        reg_count;
    uint16_t        registers[MODBUS_MAX_READ_REGS];
} Modbus_TransactionResult_t;

#endif /* MODBUS_INCLUDE_MODBUS_TYPES_H_ */


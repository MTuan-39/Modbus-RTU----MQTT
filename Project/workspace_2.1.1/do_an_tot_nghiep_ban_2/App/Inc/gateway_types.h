/*
 * gateway_types.h
 *
 * Kiểu dữ liệu, mã lỗi và trạng thái dùng chung cho toàn bộ 9 module
 */
#ifndef INC_GATEWAY_TYPES_H_
#define INC_GATEWAY_TYPES_H_

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

/* Mã trạng thái / lỗi chuẩn toàn hệ thống */
typedef enum
{
    GW_OK = 0,
    GW_ERR_PARAM,
    GW_ERR_BUSY,
    GW_ERR_TIMEOUT,
    GW_ERR_COMM,
    GW_ERR_CRC,
    GW_ERR_FRAME,
    GW_ERR_MODBUS_EXCEPTION,
    GW_ERR_NOT_FOUND,
    GW_ERR_NO_MEMORY,
    GW_ERR_BUFFER_OVERFLOW,
    GW_ERR_CONFIG,
    GW_ERR_STORAGE,
    GW_ERR_NETWORK,
    GW_ERR_MQTT,
    GW_ERR_INTERNAL
} Gateway_Status_t;

/* Trạng thái vòng đời của từng module (báo về System Controller) */
typedef enum
{
    MODULE_STATE_UNINIT = 0,
    MODULE_STATE_READY,
    MODULE_STATE_RUNNING,
    MODULE_STATE_PAUSED,
    MODULE_STATE_DEGRADED,
    MODULE_STATE_FAULT,
    MODULE_STATE_STOPPED
} Module_State_t;

/* Kiểu dữ liệu sau giải mã (Data Processing & Storage) */
typedef enum
{
    GW_DTYPE_INT16 = 0,
    GW_DTYPE_UINT16,
    GW_DTYPE_INT32,
    GW_DTYPE_UINT32,
    GW_DTYPE_FLOAT32
} Gateway_DataType_t;

/* Thứ tự Byte trong 1 thanh ghi 16-bit */
typedef enum
{
    GW_BYTE_ORDER_BIG_ENDIAN = 0,    /* MSB trước (chuẩn Modbus RTU) */
    GW_BYTE_ORDER_LITTLE_ENDIAN
} Gateway_ByteOrder_t;

/* Thứ tự Word cho dữ liệu 32-bit (2 thanh ghi liên tiếp) */
typedef enum
{
    GW_WORD_ORDER_AB_CD = 0,         /* High Word trước */
    GW_WORD_ORDER_CD_AB              /* Low Word trước */
} Gateway_WordOrder_t;

#endif /* INC_GATEWAY_TYPES_H_ */


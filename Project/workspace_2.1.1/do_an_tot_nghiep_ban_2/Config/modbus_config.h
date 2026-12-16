/*
 * modbus_config.h
 *
 * Cấu hình tham số chung cho giao thức Modbus RTU
 */
#ifndef MODBUS_CONFIG_H_
#define MODBUS_CONFIG_H_

#include <stdint.h>

/* Tham số thời gian và retry cho Modbus RTU */
#define MODBUS_TX_TIMEOUT_MS         50U
#define MODBUS_RX_TIMEOUT_MS         150U
#define MODBUS_INTER_FRAME_MS        20U
#define MODBUS_MAX_RETRY             3U

/* Mã hàm Modbus chuẩn */
#define MODBUS_FC_READ_HOLDING_REGS  0x03U
#define MODBUS_FC_READ_INPUT_REGS    0x04U
#define MODBUS_FC_EXCEPTION_MASK     0x80U

#endif /* MODBUS_CONFIG_H_ */

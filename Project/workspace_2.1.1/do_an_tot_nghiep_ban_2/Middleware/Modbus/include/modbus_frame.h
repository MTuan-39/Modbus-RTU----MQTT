/*
 * modbus_frame.h
 *
 * Đóng gói Request Frame và kiểm tra/bóc tách Response Frame Modbus RTU
 */
#ifndef MODBUS_MODBUS_FRAME_H_
#define MODBUS_MODBUS_FRAME_H_

#include "modbus_types.h"
#include "config_service.h"

/* Tạo khung yêu cầu đọc thanh ghi (FC 0x03 / 0x04), dài 8 byte */
Modbus_Status_t Modbus_Frame_BuildReadRequest(
    const Modbus_TransactionConfig_t *tx_cfg,
    uint8_t *out_frame,
    uint16_t max_len,
    uint16_t *out_len
);

/* Kiểm tra CRC-16, địa chỉ, FC, Exception và tách mảng thanh ghi 16-bit */
Modbus_Status_t Modbus_Frame_ParseReadResponse(
    const Modbus_TransactionConfig_t *tx_cfg,
    const uint8_t *rx_frame,
    uint16_t rx_len,
    Modbus_TransactionResult_t *out_result
);

#endif /* MODBUS_MODBUS_FRAME_H_ */


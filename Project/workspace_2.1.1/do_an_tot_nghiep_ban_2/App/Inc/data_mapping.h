/*
 * data_mapping.h
 *
 * Module Data Processing: giải mã thanh ghi Modbus theo Decoder Config và ghi vào Storage (RAM)
 */
#ifndef INC_DATA_MAPPING_H_
#define INC_DATA_MAPPING_H_

#include "gateway_types.h"
#include "config_service.h"

/* Kết quả tổng hợp sau khi giải mã & cập nhật Storage cho 1 lần đọc thanh ghi */
typedef struct
{
    uint8_t          decoded_count;   /* Số Data ID giải mã & lưu RAM thành công */
    uint16_t         last_data_id;    /* Data ID cuối cùng được cập nhật (tiện trace) */
    Gateway_Status_t last_error;      /* Mã lỗi đầu tiên gặp phải (GW_OK nếu toàn bộ hợp lệ) */
} DataMapping_Result_t;

/* Giải mã mảng thanh ghi thô theo Decoder Config và đẩy vào RAM Storage */
Gateway_Status_t DataMapping_ProcessRegisters(
    uint8_t slave_id,
    const Modbus_DecoderConfig_t *decoder_cfg,
    const uint16_t *registers,
    uint16_t reg_count,
    uint32_t timestamp_ms,
    DataMapping_Result_t *out_result
);

#endif /* INC_DATA_MAPPING_H_ */

/*
 * storage_service.h
 *
 * Module Storage (RAM): lưu trữ và truy xuất giá trị dữ liệu theo Data ID
 */
#ifndef INCLUDE_STORAGE_SERVICE_H_
#define INCLUDE_STORAGE_SERVICE_H_

#include "gateway_types.h"

#define STORAGE_MAX_DATA_ENTRIES    32U

/* Bản ghi dữ liệu lưu trong RAM */
typedef struct
{
    uint16_t           data_id;       /* ID duy nhất của điểm dữ liệu (vd: 0x0101) */
    uint8_t            slave_id;      /* Slave sở hữu điểm dữ liệu này */
    Gateway_DataType_t data_type;     /* Kiểu dữ liệu gốc sau giải mã */
    float              value;         /* Giá trị kỹ thuật đã áp scale/offset */
    int32_t            raw_value;     /* Giá trị nguyên thô trước khi scale (tiện debug) */
    uint32_t           timestamp_ms;  /* Thời điểm cập nhật (ms) */
    bool               valid;         /* true: dữ liệu hợp lệ; false: chưa có hoặc Slave offline */
    bool               updated;       /* Cờ đánh dấu có dữ liệu mới chưa Publish */
} Storage_DataRecord_t;

/* Khởi tạo vùng RAM Storage */
Gateway_Status_t StorageService_Init(void);

/* Lấy trạng thái hoạt động hiện tại của Storage */
Module_State_t StorageService_GetState(void);

/* Ghi mới hoặc ghi đè bản ghi theo record->data_id */
Gateway_Status_t StorageService_Write(const Storage_DataRecord_t *record);

/* Đọc bản sao bản ghi theo data_id */
Gateway_Status_t StorageService_ReadById(
    uint16_t data_id,
    Storage_DataRecord_t *out_record
);

/* Đọc bản sao bản ghi theo vị trí index (dùng khi duyệt gửi MQTT) */
Gateway_Status_t StorageService_ReadByIndex(
    uint16_t index,
    Storage_DataRecord_t *out_record
);

/* Số lượng Data ID hiện đang lưu trong RAM */
uint16_t StorageService_GetEntryCount(void);

/* Xóa cờ updated sau khi đã Publish thành công */
Gateway_Status_t StorageService_ClearUpdatedFlag(uint16_t data_id);

/* Đánh dấu toàn bộ dữ liệu của 1 Slave là không hợp lệ (khi Slave Offline) */
Gateway_Status_t StorageService_InvalidateBySlave(uint8_t slave_id);

#endif /* INCLUDE_STORAGE_SERVICE_H_ */


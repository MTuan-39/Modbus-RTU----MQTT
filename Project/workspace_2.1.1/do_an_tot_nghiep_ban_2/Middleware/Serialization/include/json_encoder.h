/*
 * json_encoder.h
 *
 * Đóng gói bản tin JSON tĩnh (không cấp phát động) cho Telemetry và Diagnostics
 */
#ifndef SERIALIZATION_INCLUDE_JSON_ENCODER_H_
#define SERIALIZATION_INCLUDE_JSON_ENCODER_H_

#include "gateway_types.h"
#include "storage_service.h"
#include "diagnostics.h"

/* Đóng gói 1 bản ghi dữ liệu cảm biến thành chuỗi JSON */
Gateway_Status_t JsonEncoder_EncodeTelemetrySingle(
    const Storage_DataRecord_t *record,
    char *out_buf,
    size_t buf_size,
    size_t *out_len
);

/* Đóng gói danh sách nhiều bản ghi dữ liệu cảm biến hợp lệ trong 1 bản tin JSON */
Gateway_Status_t JsonEncoder_EncodeTelemetryBatch(
    const Storage_DataRecord_t *records,
    uint16_t count,
    uint32_t gateway_ts_ms,
    char *out_buf,
    size_t buf_size,
    size_t *out_len
);

/* Đóng gói 1 bản ghi lỗi Diagnostics (RAM hoặc Flash W25Q32) thành chuỗi JSON */
Gateway_Status_t JsonEncoder_EncodeDiagError(
    const Diag_ErrorRecord_t *err_record,
    char *out_buf,
    size_t buf_size,
    size_t *out_len
);

#endif /* SERIALIZATION_INCLUDE_JSON_ENCODER_H_ */


/*
 * diagnostics.h
 *
 * Module Diagnostics: tiếp nhận, phân loại, chống trùng và lưu trữ lỗi (RAM / Flash W25Q32)
 */
#ifndef INCLUDE_DIAGNOSTICS_H_
#define INCLUDE_DIAGNOSTICS_H_

#include "gateway_types.h"
#include "storage_crc.h"

#define DIAG_MAX_RAM_RECORDS        16U
#define DIAG_MAX_FLASH_PENDING      32U

/* Nguồn phát sinh lỗi */
typedef enum
{
    DIAG_SRC_NONE = 0,
    DIAG_SRC_CONFIG,
    DIAG_SRC_MODBUS_MASTER,
    DIAG_SRC_MODBUS_POLLING,
    DIAG_SRC_DATA_MAPPING,
    DIAG_SRC_STORAGE,
    DIAG_SRC_NETWORK,
    DIAG_SRC_MQTT_CLIENT,
    DIAG_SRC_SYSTEM_CTRL,
    DIAG_SRC_MAX
} Diag_SourceModule_t;

/* Mức độ nghiêm trọng */
typedef enum
{
    DIAG_SEV_INFO = 0,
    DIAG_SEV_WARNING,
    DIAG_SEV_ERROR,
    DIAG_SEV_CRITICAL
} Diag_Severity_t;

/* Nơi lưu trữ bản ghi lỗi */
typedef enum
{
    DIAG_STORE_RAM = 0,
    DIAG_STORE_FLASH
} Diag_StorageType_t;

/* Kết quả ghi nhận sự kiện lỗi */
typedef enum
{
    DIAG_REC_SUCCESS = 0,
    DIAG_REC_ALREADY_EXISTS,
    DIAG_REC_FAILED
} Diag_RecordStatus_t;

/* Bản ghi lỗi chuẩn cung cấp cho MQTT Client & System Controller */
typedef struct
{
    uint32_t            event_id;
    uint32_t            timestamp_ms;
    uint16_t            error_code;
    Diag_SourceModule_t source_module;
    Diag_Severity_t     severity;
    Diag_StorageType_t  storage_type;
    uint32_t            context_param1;
    uint32_t            context_param2;
    char                context_msg[FLASH_ERR_CONTEXT_MSG_LEN];
    uint16_t            occurrence_count;
} Diag_ErrorRecord_t;

/* Thông tin đầu vào khi các module gửi Error Report */
typedef struct
{
    Diag_SourceModule_t source_module;
    uint16_t            error_code;
    Diag_Severity_t     severity;
    uint32_t            context_param1;
    uint32_t            context_param2;
    const char         *context_msg;
} Diag_ReportInput_t;

/* Thống kê & trạng thái cung cấp cho System Controller */
typedef struct
{
    Module_State_t    state;
    bool              flash_ready;
    W25QXX_JEDEC_ID_t flash_jedec_id;
    uint16_t          ram_pending_count;
    uint16_t          flash_pending_count;
    uint16_t          total_pending_count;
    uint16_t          flash_corrupt_count;
    uint32_t          recovered_flash_count;
    uint32_t          duplicate_count;
    uint32_t          lost_event_count;
    uint32_t          confirmed_count;
} Diag_Stats_t;

/* Khởi tạo Diagnostics, kiểm tra W25Q32 và khôi phục bản ghi lỗi MQTT chưa PUBACK */
Gateway_Status_t Diagnostics_Init(void);

/* Tiếp nhận và phân loại lỗi (MQTT -> Flash W25Q32; lỗi khác -> RAM) */
Diag_RecordStatus_t Diagnostics_ReportError(
    const Diag_ReportInput_t *input,
    uint32_t *out_event_id
);

/* Lấy bản sao 1 bản ghi lỗi Pending (ưu tiên lỗi Flash trước, sau đó đến RAM) */
Gateway_Status_t Diagnostics_GetNextPending(Diag_ErrorRecord_t *out_record);

/* Xác nhận đã nhận PUBACK hợp lệ cho event_id (xóa RAM hoặc đánh dấu Reported trên Flash) */
Gateway_Status_t Diagnostics_ConfirmPublished(uint32_t event_id);

/* Hủy trạng thái đang gửi (khi Publish thất bại / mất kết nối) để giữ lại bản ghi Pending */
Gateway_Status_t Diagnostics_AbortPublish(uint32_t event_id);

/* Thu hồi vùng Flash có các sector đã Reported hết */
Gateway_Status_t Diagnostics_ReclaimFlash(void);

/* Xóa toàn bộ bản ghi (include_flash = true sẽ xóa sạch cả 2 sector lỗi trên W25Q32) */
Gateway_Status_t Diagnostics_ClearAll(bool include_flash);

/* Lấy trạng thái và bộ đếm thống kê */
Module_State_t Diagnostics_GetState(void);
void Diagnostics_GetStats(Diag_Stats_t *out_stats);
const char *Diagnostics_SourceToStr(Diag_SourceModule_t src);

#endif /* INCLUDE_DIAGNOSTICS_H_ */

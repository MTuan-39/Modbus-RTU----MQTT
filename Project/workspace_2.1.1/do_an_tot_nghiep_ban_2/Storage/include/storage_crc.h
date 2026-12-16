
/*
 * storage_crc.h
 *
 * Flash Storage API cho Diagnostics: đọc/ghi/xác nhận bản ghi lỗi MQTT có CRC32 trên W25Q32
 */
#ifndef INCLUDE_STORAGE_CRC_H_
#define INCLUDE_STORAGE_CRC_H_

#include "gateway_types.h"
#include "bsp_w25qxx.h"
#include "flash_layout.h"

#define FLASH_ERR_RECORD_MAGIC          0x47574552UL  /* "GWER" */
#define FLASH_ERR_COMMIT_VALID          0xAAU
#define FLASH_ERR_FLAG_PENDING          0xFFU
#define FLASH_ERR_FLAG_REPORTED         0x00U
#define FLASH_ERR_CONTEXT_MSG_LEN       28U

/*
 * Cấu trúc bản ghi lỗi lưu vật lý trên W25Q32 (đúng 64 byte).
 * CRC32 tính trên 52 byte đầu (magic -> context_msg).
 * commit_flag và reported_flag nằm sau CRC32 để hỗ trợ ghi 2 pha và đánh dấu 0xFF -> 0x00.
 */
typedef struct
{
    uint32_t magic;
    uint32_t event_id;
    uint32_t timestamp_ms;
    uint16_t error_code;
    uint8_t  source_module;
    uint8_t  severity;
    uint32_t context_param1;
    uint32_t context_param2;
    char     context_msg[FLASH_ERR_CONTEXT_MSG_LEN];
    uint32_t crc32;
    uint8_t  commit_flag;
    uint8_t  reported_flag;
    uint8_t  reserved[6];
} Flash_ErrorRecord_t;

_Static_assert(sizeof(Flash_ErrorRecord_t) == FLASH_DIAG_SLOT_SIZE,
               "Flash_ErrorRecord_t must be exactly 64 bytes");

/* Khởi tạo W25Q32, kiểm tra JEDEC ID và quét vùng nhớ lỗi */
Gateway_Status_t FlashErrorStore_Init(W25QXX_JEDEC_ID_t *out_jedec_id);

/* Kiểm tra trạng thái sẵn sàng của Flash Storage */
bool FlashErrorStore_IsReady(void);

/* Ghi bản ghi lỗi mới (tự tính CRC32 và ghi commit_flag). Trả về slot_index nếu cần */
Gateway_Status_t FlashErrorStore_Append(
    const Flash_ErrorRecord_t *record,
    uint16_t *out_slot_index
);

/* Đọc và kiểm tra toàn vẹn (magic + commit_flag + CRC32) của 1 slot */
Gateway_Status_t FlashErrorStore_ReadSlot(
    uint16_t slot_index,
    Flash_ErrorRecord_t *out_record
);

/* Đánh dấu 1 bản ghi đã được PUBACK (ghi đè 1 byte reported_flag 0xFF -> 0x00, không xóa sector) */
Gateway_Status_t FlashErrorStore_MarkReported(uint16_t slot_index);

/* Thu hồi các sector mà toàn bộ bản ghi đã Reported (hoặc xóa sạch toàn bộ khi force_erase = true) */
Gateway_Status_t FlashErrorStore_Reclaim(bool force_erase);

/* Thống kê nhanh số slot đang dùng và số bản ghi chưa được PUBACK */
void FlashErrorStore_GetStats(
    uint16_t *out_used_slots,
    uint16_t *out_pending_count,
    uint16_t *out_corrupt_count
);

#endif /* INCLUDE_STORAGE_CRC_H_ */

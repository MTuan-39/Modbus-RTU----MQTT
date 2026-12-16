/*
 * os_sync.h
 *
 * Lớp quản lý FreeRTOS Mutex tập trung bảo vệ tài nguyên dùng chung
 */
#ifndef FREERTOS_INCLUDE_OS_SYNC_H_
#define FREERTOS_INCLUDE_OS_SYNC_H_

#include "gateway_types.h"

typedef enum
{
    OS_MUTEX_STORAGE = 0,   /* Bảo vệ bảng RAM dữ liệu cảm biến (storage_service) */
    OS_MUTEX_FLASH,         /* Bảo vệ bus SPI1 & W25Q32 (storage_crc) */
    OS_MUTEX_DIAG,          /* Bảo vệ bảng lỗi RAM & cache Flash (diagnostics) */
    OS_MUTEX_LOG,           /* Bảo vệ bus USART1 xuất log (log) */
    OS_MUTEX_RS485,         /* Dự phòng bảo vệ bus USART2 RS-485 */
    OS_MUTEX_MAX
} OS_MutexId_t;

/* Khởi tạo toàn bộ Mutex (gọi 1 lần trước khi tạo Task và bật Scheduler) */
Gateway_Status_t OS_Sync_Init(void);

/* Khóa / Mở khóa Mutex (tự bỏ qua an toàn nếu Scheduler chưa chạy hoặc gọi từ ISR) */
void OS_Sync_Lock(OS_MutexId_t id);
void OS_Sync_Unlock(OS_MutexId_t id);

#endif /* FREERTOS_INCLUDE_OS_SYNC_H_ */

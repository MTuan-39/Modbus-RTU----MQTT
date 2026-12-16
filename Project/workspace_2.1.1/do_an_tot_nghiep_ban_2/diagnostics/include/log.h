
/*
 * log.h
 *
 * Xuất log phân mức qua BSP_USART1 (115200-8-N-1) phục vụ giám sát & gỡ lỗi
 */
#ifndef INCLUDE_LOG_H_
#define INCLUDE_LOG_H_

#include "gateway_types.h"
#include <stdarg.h>

#define LOG_LINE_BUF_SIZE       192U

typedef enum
{
    LOG_LEVEL_NONE  = 0,
    LOG_LEVEL_ERROR = 1,
    LOG_LEVEL_WARN  = 2,
    LOG_LEVEL_INFO  = 3,
    LOG_LEVEL_DEBUG = 4
} Log_Level_t;

/* Khởi tạo USART1 và thiết lập mức log mặc định */
Gateway_Status_t Log_Init(Log_Level_t default_level);

/* Thay đổi mức lọc log tại runtime */
void Log_SetLevel(Log_Level_t level);
Log_Level_t Log_GetLevel(void);

/* Xuất 1 dòng log có định dạng (tự động chèn timestamp, level, tag và \r\n) */
void Log_Write(Log_Level_t level, const char *tag, const char *fmt, ...);

/* Xuất chuỗi thô trực tiếp ra USART1 */
void Log_WriteRaw(const char *str);

/* Macro tiện dụng dùng thống nhất trong toàn bộ 9 module */
#define LOG_E(tag, fmt, ...)    Log_Write(LOG_LEVEL_ERROR, (tag), (fmt), ##__VA_ARGS__)
#define LOG_W(tag, fmt, ...)    Log_Write(LOG_LEVEL_WARN,  (tag), (fmt), ##__VA_ARGS__)
#define LOG_I(tag, fmt, ...)    Log_Write(LOG_LEVEL_INFO,  (tag), (fmt), ##__VA_ARGS__)
#define LOG_D(tag, fmt, ...)    Log_Write(LOG_LEVEL_DEBUG, (tag), (fmt), ##__VA_ARGS__)

#endif /* INCLUDE_LOG_H_ */

/*
 * log.c
 *
 *  Created on: Oct 6, 2026
 *      Author: Admin
 */
/*
 * log.c
 */
#include "os_sync.h"
#include "log.h"
#include "bsp_usart1.h"
#include "usart1_config.h"
#include <stdio.h>
#include <string.h>

/* Điểm móc đồng bộ truy cập USART1 (Ngày 4 sẽ gắn FreeRTOS Mutex tại đây) (đã thay) */
#define LOG_LOCK()              OS_Sync_Lock(OS_MUTEX_LOG)
#define LOG_UNLOCK()            OS_Sync_Unlock(OS_MUTEX_LOG)

static bool        g_log_ready = false;
static Log_Level_t g_log_level = LOG_LEVEL_INFO;

static const char *Log_LevelToStr(Log_Level_t level)
{
    switch (level)
    {
        case LOG_LEVEL_ERROR: return "ERROR";
        case LOG_LEVEL_WARN:  return "WARN ";
        case LOG_LEVEL_INFO:  return "INFO ";
        case LOG_LEVEL_DEBUG: return "DEBUG";
        default:              return "-----";
    }
}

static void Log_SendBytes(const uint8_t *data, uint16_t len)
{
    if ((!g_log_ready) || (data == NULL) || (len == 0U))
    {
        return;
    }

    UART_HandleTypeDef *huart = BSP_USART1_GetHandle();
    if (huart == NULL)
    {
        return;
    }

    (void)HAL_UART_Transmit(huart, (uint8_t *)data, len, USART1_TIMEOUT_MS);
}

Gateway_Status_t Log_Init(Log_Level_t default_level)
{
    if (BSP_USART1_Init() != HAL_OK)
    {
        g_log_ready = false;
        return GW_ERR_COMM;
    }

    g_log_level = default_level;
    g_log_ready = true;
    return GW_OK;
}

void Log_SetLevel(Log_Level_t level)
{
    g_log_level = level;
}

Log_Level_t Log_GetLevel(void)
{
    return g_log_level;
}

void Log_WriteRaw(const char *str)
{
    if ((!g_log_ready) || (str == NULL))
    {
        return;
    }

    size_t len = strlen(str);
    if (len == 0U)
    {
        return;
    }

    LOG_LOCK();
    Log_SendBytes((const uint8_t *)str, (uint16_t)len);
    LOG_UNLOCK();
}

void Log_Write(Log_Level_t level, const char *tag, const char *fmt, ...)
{
    if ((!g_log_ready) || (fmt == NULL))
    {
        return;
    }

    if ((level == LOG_LEVEL_NONE) || (level > g_log_level))
    {
        return;
    }

    char line_buf[LOG_LINE_BUF_SIZE];
    const char *safe_tag = (tag != NULL) ? tag : "SYS";
    uint32_t now_ms      = HAL_GetTick();

    /* Ghi phần đầu: [tick_ms][LEVEL][TAG] */
    int header_len = snprintf(
        line_buf,
        sizeof(line_buf),
        "[%08lu][%s][%s] ",
        (unsigned long)now_ms,
        Log_LevelToStr(level),
        safe_tag
    );

    if (header_len < 0)
    {
        return;
    }

    size_t offset = (size_t)header_len;
    if (offset >= (sizeof(line_buf) - 3U))
    {
        offset = sizeof(line_buf) - 3U;
    }

    /* Ghi phần nội dung định dạng */
    va_list args;
    va_start(args, fmt);
    int body_len = vsnprintf(
        &line_buf[offset],
        sizeof(line_buf) - offset - 2U,
        fmt,
        args
    );
    va_end(args);

    if (body_len > 0)
    {
        size_t max_body = sizeof(line_buf) - offset - 3U;
        offset += ((size_t)body_len < max_body) ? (size_t)body_len : max_body;
    }

    /* Kết thúc dòng chuẩn CRLF cho Terminal */
    line_buf[offset++] = '\r';
    line_buf[offset++] = '\n';
    line_buf[offset]   = '\0';

    LOG_LOCK();
    Log_SendBytes((const uint8_t *)line_buf, (uint16_t)offset);
    LOG_UNLOCK();
}


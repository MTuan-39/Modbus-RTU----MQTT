/*
 * watchdog_service.h
 *
 * Service giám sát Heartbeat các Task FreeRTOS trước khi nạp Watchdog phần cứng
 */
#ifndef INCLUDE_WATCHDOG_SERVICE_H_
#define INCLUDE_WATCHDOG_SERVICE_H_

#include "gateway_types.h"

#define WDG_SVC_HW_TIMEOUT_MS       6000U   /* Watchdog phần cứng reset sau 6 giây nếu treo */
#define WDG_SVC_TASK_STALL_MS       10000U  /* Ngưỡng xác định 1 Task bị treo cứng */

typedef struct
{
    bool     enabled;
    bool     last_reset_by_wdg;
    bool     modbus_alive;
    bool     mqtt_alive;
    uint32_t kick_count;
} Watchdog_Status_t;

/* Đọc cờ reset trước đó (gọi sớm lúc khởi động trước khi bật IWDG) */
bool WatchdogService_WasResetByWatchdog(void);

/* Khởi động Watchdog phần cứng và ghi nhận mốc Heartbeat ban đầu */
Gateway_Status_t WatchdogService_Start(uint32_t now_ms, uint32_t modbus_hb, uint32_t mqtt_hb);

/* Giám sát Heartbeat của ModbusTask & MqttTask; chỉ Refresh IWDG khi cả 2 còn sống */
void WatchdogService_Process(uint32_t now_ms, uint32_t modbus_hb, uint32_t mqtt_hb);

/* Lấy trạng thái phục vụ System Controller / Live Expressions */
void WatchdogService_GetStatus(Watchdog_Status_t *out_status);

#endif /* INCLUDE_WATCHDOG_SERVICE_H_ */

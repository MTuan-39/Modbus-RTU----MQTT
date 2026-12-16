/*
 * gateway_app.h
 *
 * System Controller: khởi tạo 6 tầng, giám sát sức khỏe toàn hệ thống,
 * điều khiển LED trạng thái, nút nhấn và Watchdog
 */
#ifndef INC_GATEWAY_APP_H_
#define INC_GATEWAY_APP_H_

#include "gateway_types.h"
#include "task_manager.h"
#include "diagnostics.h"
#include "connection_manager.h"
#include "mqtt_service.h"
#include "watchdog_service.h"

/* Trạng thái vận hành tổng thể của Gateway */
typedef enum
{
    GW_SYS_BOOT = 0,
    GW_SYS_RUNNING,     /* Modbus Online + Network Ready + MQTT Connected */
    GW_SYS_DEGRADED,    /* Mất Slave RS-485 hoặc mất LAN/Broker (tự phục hồi) */
    GW_SYS_FAULT        /* Lỗi nghiêm trọng (khởi tạo thất bại / tràn Stack / Stall) */
} Gateway_SystemState_t;

/* Ảnh chụp tổng hợp toàn bộ hệ thống (soi trực tiếp trên Live Expressions) */
typedef struct
{
    Gateway_SystemState_t      sys_state;
    bool                       modbus_all_online;
    bool                       modbus_paused;
    bool                       data_valid;
    float                      temp_c;
    float                      humi_rh;
    uint32_t                   uptime_sec;
    uint32_t                   system_hb;
    uint32_t                   mqtt_hb;
    ConnectionManager_Status_t net_status;
    MQTT_Service_Stats_t       mqtt_stats;
    Diag_Stats_t               diag_stats;
    TaskManager_Stats_t        tm_stats;
    Watchdog_Status_t          wdg_status;
} Gateway_AppSnapshot_t;

/* Khởi tạo toàn bộ 6 tầng (gọi trong main() trước khi bật Scheduler) */
Gateway_Status_t GatewayApp_Init(void);

/* Bắt đầu chạy FreeRTOS Scheduler (không trả về nếu thành công) */
void GatewayApp_Run(void);

/* Giai đoạn hoàn tất khởi tạo sau khi Scheduler đã chạy (gọi 1 lần đầu SystemTask) */
void GatewayApp_OnSchedulerStarted(void);

/* Vòng xử lý điều phối hệ thống (gọi định kỳ mỗi 20 ms từ SystemTask) */
void GatewayApp_Process(uint32_t now_ms);

/* Truy xuất trạng thái và ảnh chụp hệ thống */
Gateway_SystemState_t GatewayApp_GetState(void);
void GatewayApp_GetSnapshot(Gateway_AppSnapshot_t *out_snapshot);

#endif /* INC_GATEWAY_APP_H_ */

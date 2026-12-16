/*
 * mqtt_service.h
 *
 * Module MQTT Service: điều phối kết nối Broker, Reconnect Backoff,
 * ưu tiên Publish lỗi Diagnostics (Flash/RAM) trước Telemetry QoS 1
 */
#ifndef INCLUDE_MQTT_SERVICE_H_
#define INCLUDE_MQTT_SERVICE_H_

#include "gateway_types.h"
#include "mqtt_types.h"

typedef struct
{
    Module_State_t     module_state;
    MQTT_ClientState_t client_state;
    uint32_t           connect_ok_count;
    uint32_t           connect_fail_count;
    uint32_t           telemetry_pub_ok_count;
    uint32_t           diag_pub_ok_count;
    uint32_t           pub_fail_count;
    uint32_t           reconnect_count;
    uint16_t           last_puback_packet_id;
    uint8_t            last_error;
    uint8_t            consecutive_fail_count;
} MQTT_Service_Stats_t;

/* Khởi tạo MQTT Service */
Gateway_Status_t MQTT_Service_Init(void);

/* Bắt đầu / Dừng dịch vụ MQTT */
Gateway_Status_t MQTT_Service_Start(void);
void             MQTT_Service_Stop(void);

/* Vòng xử lý chính (gọi định kỳ từ mqtt_task) */
void             MQTT_Service_Process(uint32_t now_ms);

/* Truy vấn trạng thái và thống kê cho System Controller / Live Expressions */
Module_State_t   MQTT_Service_GetState(void);
bool             MQTT_Service_IsConnected(void);
void             MQTT_Service_GetStats(MQTT_Service_Stats_t *out_stats);

#endif /* INCLUDE_MQTT_SERVICE_H_ */

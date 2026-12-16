/*
 * mqtt_task.h
 *
 * Task FreeRTOS điều phối MQTT Service (Connect, Publish QoS 1, PUBACK, Reconnect)
 */
#ifndef INCLUDE_MQTT_TASK_H_
#define INCLUDE_MQTT_TASK_H_

#include "gateway_types.h"
#include "FreeRTOS.h"
#include "task.h"

#define MQTT_TASK_NAME              "MqttTask"
#define MQTT_TASK_STACK_WORDS       512U    /* 512 * 4 = 2048 bytes */
#define MQTT_TASK_PRIORITY          3U      /* System(2) < MQTT(3) < Modbus(4) < ETH(5) */
#define MQTT_TASK_PERIOD_MS         20U

/* Tạo MqttTask và đăng ký handle vào TaskManager */
Gateway_Status_t MqttTask_Create(void);

/* Truy xuất handle và thông số giám sát */
TaskHandle_t MqttTask_GetHandle(void);
uint32_t     MqttTask_GetHeartbeat(void);
uint32_t     MqttTask_GetStackHighWaterMark(void);

#endif /* INCLUDE_MQTT_TASK_H_ */

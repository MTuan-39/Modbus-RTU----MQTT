/*
 * mqtt_task.c
 *
 *  Created on: Oct 8, 2026
 *      Author: Admin
 */
/*
 * mqtt_task.c
 */
#include "mqtt_task.h"
#include "mqtt_service.h"
#include "task_manager.h"
#include "log.h"
#include "stm32f4xx_hal.h"

#define MQTT_TASK_LOG_TAG   "MQTT_TASK"

static TaskHandle_t      g_mqtt_task_handle = NULL;
static volatile uint32_t g_mqtt_heartbeat   = 0UL;

static void MqttTask_Entry(void *pvParameters)
{
    (void)pvParameters;

    LOG_I(MQTT_TASK_LOG_TAG, "Started (prio=%u, stack=%u words, period=%u ms)",
          (unsigned int)MQTT_TASK_PRIORITY,
          (unsigned int)MQTT_TASK_STACK_WORDS,
          (unsigned int)MQTT_TASK_PERIOD_MS);

    /* Khởi chạy máy trạng thái MQTT Service (sẽ tự chờ ConnectionManager Ready) */
    (void)MQTT_Service_Start();

    for (;;)
    {
        MQTT_Service_Process(HAL_GetTick());
        g_mqtt_heartbeat++;

        vTaskDelay(pdMS_TO_TICKS(MQTT_TASK_PERIOD_MS));
    }
}

Gateway_Status_t MqttTask_Create(void)
{
    if (g_mqtt_task_handle != NULL)
    {
        return GW_OK;
    }

    BaseType_t ret = xTaskCreate(
        MqttTask_Entry,
        MQTT_TASK_NAME,
        MQTT_TASK_STACK_WORDS,
        NULL,
        MQTT_TASK_PRIORITY,
        &g_mqtt_task_handle
    );

    if (ret != pdPASS)
    {
        g_mqtt_task_handle = NULL;
        return GW_ERR_NO_MEMORY;
    }

    (void)TaskManager_RegisterHandle(TM_TASK_MQTT, g_mqtt_task_handle);
    return GW_OK;
}

TaskHandle_t MqttTask_GetHandle(void)
{
    return g_mqtt_task_handle;
}

uint32_t MqttTask_GetHeartbeat(void)
{
    return g_mqtt_heartbeat;
}

uint32_t MqttTask_GetStackHighWaterMark(void)
{
    if (g_mqtt_task_handle == NULL)
    {
        return 0UL;
    }

    return (uint32_t)uxTaskGetStackHighWaterMark(g_mqtt_task_handle);
}


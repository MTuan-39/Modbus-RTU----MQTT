/*
 * system_task.c
 *
 *  Created on: Oct 8, 2026
 *      Author: Admin
 */
/*
 * system_task.c
 */
#include "system_task.h"
#include "gateway_app.h"
#include "task_manager.h"
#include "log.h"
#include "stm32f4xx_hal.h"

#define SYS_TASK_LOG_TAG    "SYS_TASK"

static TaskHandle_t      g_system_task_handle = NULL;
static volatile uint32_t g_system_heartbeat   = 0UL;

static void SystemTask_Entry(void *pvParameters)
{
    (void)pvParameters;

    LOG_I(SYS_TASK_LOG_TAG, "Started (prio=%u, stack=%u words, period=%u ms)",
          (unsigned int)SYSTEM_TASK_PRIORITY,
          (unsigned int)SYSTEM_TASK_STACK_WORDS,
          (unsigned int)SYSTEM_TASK_PERIOD_MS);

    /* Hoàn tất khởi tạo LwIP + LAN8720A + IWDG sau khi Scheduler đã chạy */
    GatewayApp_OnSchedulerStarted();

    TickType_t last_wake_tick = xTaskGetTickCount();
    const TickType_t period_ticks = pdMS_TO_TICKS(SYSTEM_TASK_PERIOD_MS);

    for (;;)
    {
        g_system_heartbeat++;
        GatewayApp_Process(HAL_GetTick());

        vTaskDelayUntil(&last_wake_tick, period_ticks);
    }
}

Gateway_Status_t SystemTask_Create(void)
{
    if (g_system_task_handle != NULL)
    {
        return GW_OK;
    }

    BaseType_t ret = xTaskCreate(
        SystemTask_Entry,
        SYSTEM_TASK_NAME,
        SYSTEM_TASK_STACK_WORDS,
        NULL,
        SYSTEM_TASK_PRIORITY,
        &g_system_task_handle
    );

    if (ret != pdPASS)
    {
        g_system_task_handle = NULL;
        return GW_ERR_NO_MEMORY;
    }

    (void)TaskManager_RegisterHandle(TM_TASK_SYSTEM, g_system_task_handle);
    return GW_OK;
}

TaskHandle_t SystemTask_GetHandle(void)
{
    return g_system_task_handle;
}

uint32_t SystemTask_GetHeartbeat(void)
{
    return g_system_heartbeat;
}

uint32_t SystemTask_GetStackHighWaterMark(void)
{
    if (g_system_task_handle == NULL)
    {
        return 0UL;
    }

    return (uint32_t)uxTaskGetStackHighWaterMark(g_system_task_handle);
}


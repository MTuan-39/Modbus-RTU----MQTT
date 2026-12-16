/*
 * modbus_task.c
 *
 *  Created on: Oct 8, 2026
 *      Author: Admin
 */
/*
 * modbus_task.c
 */
#include "modbus_task.h"
#include "modbus_service.h"
#include "os_sync.h"
#include "log.h"
#include "stm32f4xx_hal.h"

#define MB_TASK_LOG_TAG     "MB_TASK"

static TaskHandle_t      g_modbus_task_handle = NULL;
static volatile uint32_t g_modbus_heartbeat   = 0UL;

static void ModbusTask_Entry(void *pvParameters)
{
    (void)pvParameters;

    TickType_t last_wake_tick = xTaskGetTickCount();
    const TickType_t period_ticks = pdMS_TO_TICKS(MODBUS_TASK_PERIOD_MS);

    LOG_I(MB_TASK_LOG_TAG, "Started (prio=%u, stack=%u words, period=%u ms)",
          (unsigned int)MODBUS_TASK_PRIORITY,
          (unsigned int)MODBUS_TASK_STACK_WORDS,
          (unsigned int)MODBUS_TASK_PERIOD_MS);

    for (;;)
    {
        /* Khóa bus RS-485 để chống xung đột nếu sau này có lệnh ghi/đọc từ task khác */
        OS_Sync_Lock(OS_MUTEX_RS485);
        ModbusService_Process(HAL_GetTick());
        OS_Sync_Unlock(OS_MUTEX_RS485);

        g_modbus_heartbeat++;

        vTaskDelayUntil(&last_wake_tick, period_ticks);
    }
}

Gateway_Status_t ModbusTask_Create(void)
{
    if (g_modbus_task_handle != NULL)
    {
        return GW_OK;
    }

    BaseType_t ret = xTaskCreate(
        ModbusTask_Entry,
        MODBUS_TASK_NAME,
        MODBUS_TASK_STACK_WORDS,
        NULL,
        MODBUS_TASK_PRIORITY,
        &g_modbus_task_handle
    );

    if (ret != pdPASS)
    {
        g_modbus_task_handle = NULL;
        return GW_ERR_NO_MEMORY;
    }

    return GW_OK;
}

TaskHandle_t ModbusTask_GetHandle(void)
{
    return g_modbus_task_handle;
}

uint32_t ModbusTask_GetHeartbeat(void)
{
    return g_modbus_heartbeat;
}

uint32_t ModbusTask_GetStackHighWaterMark(void)
{
    if (g_modbus_task_handle == NULL)
    {
        return 0UL;
    }

    return (uint32_t)uxTaskGetStackHighWaterMark(g_modbus_task_handle);
}


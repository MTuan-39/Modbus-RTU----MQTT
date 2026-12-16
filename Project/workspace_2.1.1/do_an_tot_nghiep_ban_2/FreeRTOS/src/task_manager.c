/*
 * task_manager.c
 */
#include "task_manager.h"
#include "os_sync.h"
#include "modbus_task.h"
#include "log.h"
#include <string.h>

#define TM_LOG_TAG      "TASK_MGR"

static TaskHandle_t g_task_handles[TM_TASK_MAX] = {0};

Gateway_Status_t TaskManager_Init(void)
{
    memset(g_task_handles, 0, sizeof(g_task_handles));

    /* 1. Tạo toàn bộ Mutex trước khi tạo bất kỳ Task nào */
    Gateway_Status_t st = OS_Sync_Init();
    if (st != GW_OK)
    {
        LOG_E(TM_LOG_TAG, "OS_Sync_Init failed (%u)", (unsigned int)st);
        return st;
    }

    /* 2. Tạo ModbusTask (Ngày 4) */
    st = ModbusTask_Create();
    if (st != GW_OK)
    {
        LOG_E(TM_LOG_TAG, "ModbusTask_Create failed (%u)", (unsigned int)st);
        return st;
    }

    g_task_handles[TM_TASK_MODBUS] = ModbusTask_GetHandle();

    LOG_I(TM_LOG_TAG, "Init OK | FreeHeap=%lu B",
          (unsigned long)xPortGetFreeHeapSize());

    return GW_OK;
}

Gateway_Status_t TaskManager_RegisterHandle(TaskManager_Id_t id, TaskHandle_t handle)
{
    if ((id >= TM_TASK_MAX) || (handle == NULL))
    {
        return GW_ERR_PARAM;
    }

    g_task_handles[id] = handle;
    return GW_OK;
}

void TaskManager_StartScheduler(void)
{
    LOG_I(TM_LOG_TAG, "Starting FreeRTOS Scheduler...");
    vTaskStartScheduler();

    /* Chỉ chạy tới đây nếu thiếu Heap để tạo Idle/Timer Task */
    LOG_E(TM_LOG_TAG, "Scheduler FAILED to start (out of heap)!");
    for (;;)
    {
    }
}

void TaskManager_GetStats(TaskManager_Stats_t *out_stats)
{
    if (out_stats == NULL)
    {
        return;
    }

    memset(out_stats, 0, sizeof(TaskManager_Stats_t));

    out_stats->free_heap_bytes          = (uint32_t)xPortGetFreeHeapSize();
    out_stats->min_ever_free_heap_bytes = (uint32_t)xPortGetMinimumEverFreeHeapSize();
    out_stats->modbus_stack_free_words  = ModbusTask_GetStackHighWaterMark();
    out_stats->modbus_heartbeat         = ModbusTask_GetHeartbeat();

    if (g_task_handles[TM_TASK_SYSTEM] != NULL)
    {
        out_stats->system_stack_free_words =
            (uint32_t)uxTaskGetStackHighWaterMark(g_task_handles[TM_TASK_SYSTEM]);
    }

    if (g_task_handles[TM_TASK_MQTT] != NULL)
    {
        out_stats->mqtt_stack_free_words =
            (uint32_t)uxTaskGetStackHighWaterMark(g_task_handles[TM_TASK_MQTT]);
    }
}

void TaskManager_LogStats(void)
{
    TaskManager_Stats_t st;
    TaskManager_GetStats(&st);

    LOG_I(TM_LOG_TAG,
          "Heap=%luB (min=%luB) | MB_StackFree=%luW HB=%lu | SYS_StackFree=%luW",
          (unsigned long)st.free_heap_bytes,
          (unsigned long)st.min_ever_free_heap_bytes,
          (unsigned long)st.modbus_stack_free_words,
          (unsigned long)st.modbus_heartbeat,
          (unsigned long)st.system_stack_free_words);
}

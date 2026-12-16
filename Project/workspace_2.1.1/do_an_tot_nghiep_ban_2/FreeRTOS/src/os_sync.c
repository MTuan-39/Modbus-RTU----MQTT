/*
 * os_sync.c
 */
#include "os_sync.h"
#include "FreeRTOS.h"
#include "semphr.h"
#include "task.h"

static SemaphoreHandle_t g_os_mutexes[OS_MUTEX_MAX] = {0};

Gateway_Status_t OS_Sync_Init(void)
{
    for (uint8_t i = 0U; i < (uint8_t)OS_MUTEX_MAX; i++)
    {
        if (g_os_mutexes[i] == NULL)
        {
            g_os_mutexes[i] = xSemaphoreCreateRecursiveMutex();
            if (g_os_mutexes[i] == NULL)
            {
                return GW_ERR_NO_MEMORY;
            }
        }
    }
    return GW_OK;
}

void OS_Sync_Lock(OS_MutexId_t id)
{
    if ((id >= OS_MUTEX_MAX) || (g_os_mutexes[id] == NULL))
    {
        return;
    }

    if ((xTaskGetSchedulerState() != taskSCHEDULER_RUNNING) ||
        (xPortIsInsideInterrupt() == pdTRUE))
    {
        return;
    }

    (void)xSemaphoreTakeRecursive(g_os_mutexes[id], portMAX_DELAY);
}

void OS_Sync_Unlock(OS_MutexId_t id)
{
    if ((id >= OS_MUTEX_MAX) || (g_os_mutexes[id] == NULL))
    {
        return;
    }

    if ((xTaskGetSchedulerState() != taskSCHEDULER_RUNNING) ||
        (xPortIsInsideInterrupt() == pdTRUE))
    {
        return;
    }

    (void)xSemaphoreGiveRecursive(g_os_mutexes[id]);
}

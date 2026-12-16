/*
 * freertos_hooks.c
 */
#include "freertos_hooks.h"
#include "FreeRTOS.h"
#include "task.h"
#include <string.h>

volatile uint32_t g_rtos_stack_overflow_cnt = 0UL;
volatile uint32_t g_rtos_malloc_failed_cnt  = 0UL;
volatile char     g_rtos_fault_task_name[16] = {0};

void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
    (void)xTask;
    g_rtos_stack_overflow_cnt++;

    if (pcTaskName != NULL)
    {
        strncpy((char *)g_rtos_fault_task_name, pcTaskName, sizeof(g_rtos_fault_task_name) - 1U);
        g_rtos_fault_task_name[sizeof(g_rtos_fault_task_name) - 1U] = '\0';
    }

    taskDISABLE_INTERRUPTS();
    for (;;)
    {
        /* Dừng tại đây để kiểm tra g_rtos_fault_task_name trên Debugger */
    }
}

void vApplicationMallocFailedHook(void)
{
    g_rtos_malloc_failed_cnt++;

    taskDISABLE_INTERRUPTS();
    for (;;)
    {
        /* Hết Heap FreeRTOS -> tăng configTOTAL_HEAP_SIZE */
    }
}

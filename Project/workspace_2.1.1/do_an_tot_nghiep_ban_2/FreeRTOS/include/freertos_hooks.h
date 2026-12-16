
/*
 * freertos_hooks.h
 *
 * Khai báo biến chẩn đoán và hàm Hook bắt lỗi Stack Overflow / Malloc Failed
 */
#ifndef FREERTOS_FREERTOS_HOOKS_H_
#define FREERTOS_FREERTOS_HOOKS_H_

#include <stdint.h>

/* Biến soi trên Live Expressions nếu xảy ra lỗi FreeRTOS */
extern volatile uint32_t g_rtos_stack_overflow_cnt;
extern volatile uint32_t g_rtos_malloc_failed_cnt;
extern volatile char     g_rtos_fault_task_name[16];

#endif /* FREERTOS_FREERTOS_HOOKS_H_ */

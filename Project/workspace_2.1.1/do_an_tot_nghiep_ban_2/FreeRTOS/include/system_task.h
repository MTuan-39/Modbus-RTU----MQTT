/*
 * system_task.h
 *
 * Task FreeRTOS chạy System Controller (ConnectionManager, LED, Button, Watchdog)
 */
#ifndef INCLUDE_SYSTEM_TASK_H_
#define INCLUDE_SYSTEM_TASK_H_

#include "gateway_types.h"
#include "FreeRTOS.h"
#include "task.h"

#define SYSTEM_TASK_NAME            "SystemTask"
#define SYSTEM_TASK_STACK_WORDS     512U    /* 512 * 4 = 2048 bytes */
#define SYSTEM_TASK_PRIORITY        2U      /* System(2) < MQTT(3) < Modbus(4) < ETH(5) */
#define SYSTEM_TASK_PERIOD_MS       20U

/* Tạo SystemTask và đăng ký handle vào TaskManager */
Gateway_Status_t SystemTask_Create(void);

/* Truy xuất handle và thông số giám sát */
TaskHandle_t SystemTask_GetHandle(void);
uint32_t     SystemTask_GetHeartbeat(void);
uint32_t     SystemTask_GetStackHighWaterMark(void);

#endif /* INCLUDE_SYSTEM_TASK_H_ */

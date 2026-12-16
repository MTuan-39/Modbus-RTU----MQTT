/*
 * modbus_task.h
 *
 * Task FreeRTOS điều phối Modbus Polling -> Data Mapping -> Storage (RAM)
 */
#ifndef INCLUDE_MODBUS_TASK_H_
#define INCLUDE_MODBUS_TASK_H_

#include "gateway_types.h"
#include "FreeRTOS.h"
#include "task.h"

#define MODBUS_TASK_NAME            "ModbusTask"
#define MODBUS_TASK_STACK_WORDS     512U    /* 512 * 4 = 2048 bytes */
#define MODBUS_TASK_PRIORITY        4U
#define MODBUS_TASK_PERIOD_MS       20U

/* Tạo ModbusTask (gọi từ TaskManager trước khi bật Scheduler) */
Gateway_Status_t ModbusTask_Create(void);

/* Truy xuất handle và thông số giám sát */
TaskHandle_t ModbusTask_GetHandle(void);
uint32_t     ModbusTask_GetHeartbeat(void);
uint32_t     ModbusTask_GetStackHighWaterMark(void);

#endif /* INCLUDE_MODBUS_TASK_H_ */

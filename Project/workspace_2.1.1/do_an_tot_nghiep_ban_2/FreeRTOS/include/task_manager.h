
/*
 * task_manager.h
 *
 * Quản lý tập trung vòng đời Task, Heap và Stack High Water Mark trên FreeRTOS
 */
#ifndef INCLUDE_TASK_MANAGER_H_
#define INCLUDE_TASK_MANAGER_H_

#include "gateway_types.h"
#include "FreeRTOS.h"
#include "task.h"

typedef enum
{
    TM_TASK_MODBUS = 0,
    TM_TASK_MQTT,
    TM_TASK_SYSTEM,
    TM_TASK_MAX
} TaskManager_Id_t;

typedef struct
{
    uint32_t free_heap_bytes;
    uint32_t min_ever_free_heap_bytes;
    uint32_t modbus_stack_free_words;
    uint32_t modbus_heartbeat;
    uint32_t system_stack_free_words;
    uint32_t mqtt_stack_free_words;
} TaskManager_Stats_t;

/* Khởi tạo toàn bộ Mutex (OS_Sync_Init) và tạo các Task lõi */
Gateway_Status_t TaskManager_Init(void);

/* Đăng ký handle bổ sung (ví dụ task giám sát tạm ở Ngày 4 hoặc System/MQTT Task ở Ngày 6-7) */
Gateway_Status_t TaskManager_RegisterHandle(TaskManager_Id_t id, TaskHandle_t handle);

/* Khởi động FreeRTOS Scheduler (hàm không trả về nếu thành công) */
void TaskManager_StartScheduler(void);

/* Đọc thống kê Heap và Stack High Water Mark */
void TaskManager_GetStats(TaskManager_Stats_t *out_stats);

/* In báo cáo nhanh Heap & Stack High Water Mark ra USART1 */
void TaskManager_LogStats(void);

#endif /* INCLUDE_TASK_MANAGER_H_ */

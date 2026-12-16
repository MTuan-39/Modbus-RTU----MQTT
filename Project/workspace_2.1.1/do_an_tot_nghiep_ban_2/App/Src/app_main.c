/*
 * app_main.c
 *
 * STM32F407 Gateway RTU -> MQTT (6-Layer Architecture)
 * Điểm vào chính: SysTick dùng chung HAL/FreeRTOS + khởi chạy System Controller
 */
#include "stm32f4xx_hal.h"
#include "FreeRTOS.h"
#include "task.h"
#include "gateway_app.h"

extern void xPortSysTickHandler(void);

void SysTick_Handler(void)
{
    HAL_IncTick();

    if (xTaskGetSchedulerState() != taskSCHEDULER_NOT_STARTED)
    {
        xPortSysTickHandler();
    }
}

int main(void)
{
    if (GatewayApp_Init() != GW_OK)
    {
        /* Lỗi khởi tạo nghiêm trọng: LED1 + LED4 đã bật sáng cố định báo FAULT */
        for (;;) { }
    }

    /* Bắt đầu chạy FreeRTOS Scheduler (không trả về) */
    GatewayApp_Run();

    for (;;) { }
}

/*
 * watchdog_hw.h
 *
 * Driver Independent Watchdog (IWDG) cho STM32F407 (LSI ~32 kHz)
 */
#ifndef MCU_STM32F407_INC_WATCHDOG_HW_H_
#define MCU_STM32F407_INC_WATCHDOG_HW_H_

#include <stdint.h>
#include <stdbool.h>

/* Kiểm tra và xóa cờ nguyên nhân Reset do Watchdog (gọi 1 lần lúc boot) */
bool Watchdog_HW_CheckAndClearResetFlag(void);

/* Khởi động IWDG với chu kỳ timeout_ms (100 ms .. 8000 ms) */
void Watchdog_HW_Init(uint32_t timeout_ms);

/* Nạp lại bộ đếm Watchdog */
void Watchdog_HW_Refresh(void);

#endif /* MCU_STM32F407_INC_WATCHDOG_HW_H_ */

/*
 * watchdog.c
 *
 *  Created on: Oct 8, 2026
 *      Author: Admin
 */
/*
 * watchdog_hw.c
 */
#include "watchdog_hw.h"
#include "stm32f4xx_hal.h"

#define WDG_KEY_RELOAD          0xAAAAUL
#define WDG_KEY_ENABLE          0xCCCCUL
#define WDG_KEY_WRITE_ACCESS    0x5555UL

#define WDG_PR_DIV_64           0x04UL      /* LSI 32 kHz / 64 = 500 Hz (2 ms / tick) */
#define WDG_MAX_RLR             4095UL
#define WDG_MIN_TIMEOUT_MS      100UL
#define WDG_MAX_TIMEOUT_MS      8000UL

bool Watchdog_HW_CheckAndClearResetFlag(void)
{
    bool was_wdg_reset = ((RCC->CSR & RCC_CSR_IWDGRSTF) != 0UL);

    /* Xóa toàn bộ cờ reset cũ để lần khởi động sau nhận diện chính xác */
    RCC->CSR |= RCC_CSR_RMVF;

    return was_wdg_reset;
}

void Watchdog_HW_Init(uint32_t timeout_ms)
{
    if (timeout_ms < WDG_MIN_TIMEOUT_MS)
    {
        timeout_ms = WDG_MIN_TIMEOUT_MS;
    }
    else if (timeout_ms > WDG_MAX_TIMEOUT_MS)
    {
        timeout_ms = WDG_MAX_TIMEOUT_MS;
    }

    /* Đóng băng bộ đếm IWDG khi CPU dừng ở Breakpoint trong phiên Debug ST-Link */
    DBGMCU->APB1FZ |= DBGMCU_APB1_FZ_DBG_IWDG_STOP;

    /* 500 Hz -> số tick = timeout_ms / 2 */
    uint32_t reload = (timeout_ms / 2UL);
    if (reload == 0UL)
    {
        reload = 1UL;
    }
    if (reload > WDG_MAX_RLR)
    {
        reload = WDG_MAX_RLR;
    }

    IWDG->KR  = WDG_KEY_ENABLE;
    IWDG->KR  = WDG_KEY_WRITE_ACCESS;
    IWDG->PR  = WDG_PR_DIV_64;
    IWDG->RLR = reload;

    /* Chờ đồng bộ thanh ghi sang miền clock LSI (có giới hạn vòng lặp tránh treo) */
    uint32_t guard = 100000UL;
    while ((IWDG->SR != 0UL) && (guard > 0UL))
    {
        guard--;
    }

    IWDG->KR = WDG_KEY_RELOAD;
}

void Watchdog_HW_Refresh(void)
{
    IWDG->KR = WDG_KEY_RELOAD;
}


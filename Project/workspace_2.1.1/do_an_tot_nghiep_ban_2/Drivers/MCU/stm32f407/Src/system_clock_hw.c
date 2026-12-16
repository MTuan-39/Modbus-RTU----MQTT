/*
 * system_clock_hw.c
 *
 *  Created on: Oct 12, 2026
 *      Author: Admin
 */

#include "system_clock_hw.h"
#include "system_clock_config.h"

HAL_StatusTypeDef System_Clock_HW_Init(void)
{
    RCC_OscInitTypeDef osc_config = {0};
    RCC_ClkInitTypeDef clk_config = {0};

    /* Enable power interface clock */
    __HAL_RCC_PWR_CLK_ENABLE();

    /* Configure voltage scaling */
    __HAL_PWR_VOLTAGESCALING_CONFIG(
        PWR_REGULATOR_VOLTAGE_SCALE1
    );

    /* Configure external oscillator */
    osc_config.OscillatorType = RCC_OSCILLATORTYPE_HSE;

    // Nhớ đổi khi chuyển từ module sang mạch PCB (ON --> BYPASS . Lý do là chuyển từ thụ động (ON) sang tích cực BYPASS).
    /* Active oscillator uses bypass mode */
    osc_config.HSEState = RCC_HSE_ON;

    /* Enable PLL */
    osc_config.PLL.PLLState = RCC_PLL_ON;
    osc_config.PLL.PLLSource = RCC_PLLSOURCE_HSE;

    /* PLL parameters */
    osc_config.PLL.PLLM = PLL_M;
    osc_config.PLL.PLLN = PLL_N;
    osc_config.PLL.PLLP = PLL_P;
    osc_config.PLL.PLLQ = PLL_Q;

    if (HAL_RCC_OscConfig(&osc_config) != HAL_OK)
    {
        return HAL_ERROR;
    }

    /* Configure CPU and bus clocks */
    clk_config.ClockType =
        RCC_CLOCKTYPE_SYSCLK |
        RCC_CLOCKTYPE_HCLK   |
        RCC_CLOCKTYPE_PCLK1  |
        RCC_CLOCKTYPE_PCLK2;

    clk_config.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;

    clk_config.AHBCLKDivider = RCC_SYSCLK_DIV1;
    clk_config.APB1CLKDivider = RCC_HCLK_DIV4;
    clk_config.APB2CLKDivider = RCC_HCLK_DIV2;

    if (HAL_RCC_ClockConfig(
            &clk_config,
            FLASH_LATENCY_5) != HAL_OK)
    {
        return HAL_ERROR;
    }

    return HAL_OK;
}

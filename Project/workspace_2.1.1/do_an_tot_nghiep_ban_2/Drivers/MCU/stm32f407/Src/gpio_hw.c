/*
 * gpio_hw.c
 *
 *  Created on: Oct 6, 2026
 *      Author: Admin
 */


#include "gpio_hw.h"
#include "board_config.h"

HAL_StatusTypeDef GPIO_HW_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /* Enable GPIOE peripheral clock */
    __HAL_RCC_GPIOE_CLK_ENABLE();

    /* Set LEDs OFF before configuring output */
    HAL_GPIO_WritePin(GPIOE,
                      LED1_PIN | LED2_PIN |
                      LED3_PIN | LED4_PIN,
                      GPIO_PIN_RESET);

    /* Configure LED pins as push-pull outputs */
    GPIO_InitStruct.Pin = LED1_PIN | LED2_PIN |
                          LED3_PIN | LED4_PIN;

    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;

    HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

    /* Configure button pins as pull-up inputs */
    GPIO_InitStruct.Pin = BUTTON1_PIN | BUTTON2_PIN;

    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;

    HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

    return HAL_OK;
}

void GPIO_HW_WritePin(GPIO_TypeDef *GPIOx,
                      uint16_t GPIO_Pin,
                      GPIO_PinState PinState)
{
    HAL_GPIO_WritePin(GPIOx, GPIO_Pin, PinState);
}

GPIO_PinState GPIO_HW_ReadPin(GPIO_TypeDef *GPIOx,
                              uint16_t GPIO_Pin)
{
    return HAL_GPIO_ReadPin(GPIOx, GPIO_Pin);
}

void GPIO_HW_TogglePin(GPIO_TypeDef *GPIOx,
                       uint16_t GPIO_Pin)
{
    HAL_GPIO_TogglePin(GPIOx, GPIO_Pin);
}


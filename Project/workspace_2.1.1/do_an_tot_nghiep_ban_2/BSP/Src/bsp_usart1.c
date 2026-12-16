/*
 * bsp_usart1.c
 *
 *  Created on: Oct 12, 2026
 *      Author: Admin
 */

#include "bsp_usart1.h"
#include "usart1_config.h"

/* Private USART1 handle */
static UART_HandleTypeDef huart1;

/* Private function prototypes */
static void BSP_USART1_Clock_Init(void);
static void BSP_USART1_GPIO_Init(void);

/* Enable peripheral clocks */
static void BSP_USART1_Clock_Init(void)
{
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_USART1_CLK_ENABLE();
}

/* Configure PA9 and PA10 */
static void BSP_USART1_GPIO_Init(void)
{
    GPIO_InitTypeDef gpio_config = {0};

    gpio_config.Pin =
        USART1_TX_PIN | USART1_RX_PIN;

    gpio_config.Mode = GPIO_MODE_AF_PP;
    gpio_config.Pull = GPIO_PULLUP;
    gpio_config.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    gpio_config.Alternate = USART1_GPIO_AF;

    HAL_GPIO_Init(
        USART1_GPIO_PORT,
        &gpio_config
    );
}

/* Initialize USART1 */
HAL_StatusTypeDef BSP_USART1_Init(void)
{
    BSP_USART1_Clock_Init();
    BSP_USART1_GPIO_Init();

    huart1.Instance = USART1;

    huart1.Init.BaudRate = USART1_BAUDRATE;
    huart1.Init.WordLength = USART1_WORD_LENGTH;
    huart1.Init.StopBits = USART1_STOP_BITS;
    huart1.Init.Parity = USART1_PARITY;

    huart1.Init.Mode = USART1_MODE;

    huart1.Init.HwFlowCtl =
        USART1_HW_FLOW_CONTROL;

    huart1.Init.OverSampling =
        USART1_OVERSAMPLING;

    return HAL_UART_Init(&huart1);
}

/* Return USART1 handle address */
UART_HandleTypeDef *BSP_USART1_GetHandle(void)
{
    return &huart1;
}

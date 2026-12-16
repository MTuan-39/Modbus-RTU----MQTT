/*
 * bsp_usart1.h
 *
 *  Created on: Oct 12, 2026
 *      Author: Admin
 */

#ifndef INC_BSP_USART1_H_
#define INC_BSP_USART1_H_

#include "stm32f4xx_hal.h"

HAL_StatusTypeDef BSP_USART1_Init(void);

UART_HandleTypeDef *BSP_USART1_GetHandle(void);

#endif /* INC_BSP_USART1_H_ */

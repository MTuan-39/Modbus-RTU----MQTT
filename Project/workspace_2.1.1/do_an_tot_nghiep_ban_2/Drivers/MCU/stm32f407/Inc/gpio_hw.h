/*
 * gpio_hw.h
 *
 *  Created on: Oct 6, 2026
 *      Author: Admin
 */

#ifndef MCU_INC_GPIO_HW_H_
#define MCU_INC_GPIO_HW_H_

#include "stm32f4xx_hal.h"

/* Initialize LED and button GPIO pins */
HAL_StatusTypeDef GPIO_HW_Init(void);

/* Write to a GPIO output */
void GPIO_HW_WritePin(GPIO_TypeDef *GPIOx,
                      uint16_t GPIO_Pin,
                      GPIO_PinState PinState);

/* Read a GPIO input */
GPIO_PinState GPIO_HW_ReadPin(GPIO_TypeDef *GPIOx,
                              uint16_t GPIO_Pin);

/* Toggle a GPIO output */
void GPIO_HW_TogglePin(GPIO_TypeDef *GPIOx,
                       uint16_t GPIO_Pin);

#endif /* MCU_INC_GPIO_HW_H_ */

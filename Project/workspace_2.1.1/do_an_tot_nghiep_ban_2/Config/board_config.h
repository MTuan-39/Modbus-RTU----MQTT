/*
 * board.h
 *
 *  Created on: Oct 6, 2026
 *      Author: Admin
 */

#ifndef BOARD_CONFIG_H_
#define BOARD_CONFIG_H_

#include "stm32f4xx_hal.h"

/* LED pins - Active HIGH */
#define LED1_PORT       GPIOE
#define LED1_PIN        GPIO_PIN_0

#define LED2_PORT       GPIOE
#define LED2_PIN        GPIO_PIN_1

#define LED3_PORT       GPIOE
#define LED3_PIN        GPIO_PIN_2

#define LED4_PORT       GPIOE
#define LED4_PIN        GPIO_PIN_3

/* Button pins - Active LOW */
#define BUTTON1_PORT    GPIOE
#define BUTTON1_PIN     GPIO_PIN_4

#define BUTTON2_PORT    GPIOE
#define BUTTON2_PIN     GPIO_PIN_5

/* Button debounce time in milliseconds */
#define BUTTON_DEBOUNCE_MS    20U

#endif /* BOARD_CONFIG_H_ */

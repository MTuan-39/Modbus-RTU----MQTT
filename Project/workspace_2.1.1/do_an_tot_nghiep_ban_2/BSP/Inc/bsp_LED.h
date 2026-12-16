/*
 * bsp_LED.h
 *
 *  Created on: Oct 14, 2026
 *      Author: Admin
 */

#ifndef INC_BSP_LED_H_
#define INC_BSP_LED_H_

#include <stdbool.h>
#include "stm32f4xx_hal.h"

typedef enum
{
    BSP_LED_1 = 0,
    BSP_LED_2,
    BSP_LED_3,
    BSP_LED_4,
    BSP_LED_COUNT
} BSP_LED_ID_t;

/* Initialize LED states */
void BSP_LED_Init(void);

/* Turn LED ON */
void BSP_LED_On(BSP_LED_ID_t led);

/* Turn LED OFF */
void BSP_LED_Off(BSP_LED_ID_t led);

/* Toggle LED */
void BSP_LED_Toggle(BSP_LED_ID_t led);

/* Set LED ON or OFF */
void BSP_LED_Set(BSP_LED_ID_t led, bool enable);

#endif /* INC_BSP_LED_H_ */

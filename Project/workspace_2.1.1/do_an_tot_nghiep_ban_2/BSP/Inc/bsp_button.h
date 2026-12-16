/*
 * bsp_button.h
 *
 *  Created on: Oct 14, 2026
 *      Author: Admin
 */

#ifndef INC_BSP_BUTTON_H_
#define INC_BSP_BUTTON_H_

#include <stdbool.h>
#include "stm32f4xx_hal.h"

typedef enum
{
    BSP_BUTTON_1 = 0,
    BSP_BUTTON_2,
    BSP_BUTTON_COUNT
} BSP_BUTTON_ID_t;

/* Initialize button state */
void BSP_Button_Init(void);

/* Update debounced button states */
void BSP_Button_Update(void);

/* Return true if button is being pressed */
bool BSP_Button_IsPressed(BSP_BUTTON_ID_t button);

/* Return true once for each new press */
bool BSP_Button_TakePressed(BSP_BUTTON_ID_t button);

#endif /* INC_BSP_BUTTON_H_ */

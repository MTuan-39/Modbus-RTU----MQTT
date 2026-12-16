/*
 * bsp_LED.c
 *
 *  Created on: Oct 14, 2026
 *      Author: Admin
 */


#include "bsp_led.h"
#include "gpio_hw.h"
#include "board_config.h"

typedef struct
{
    GPIO_TypeDef *port;
    uint16_t pin;
} BSP_LED_Hardware_t;

/* Mapping between logical LEDs and physical pins */
static const BSP_LED_Hardware_t led_table[BSP_LED_COUNT] =
{
    {LED1_PORT, LED1_PIN},
    {LED2_PORT, LED2_PIN},
    {LED3_PORT, LED3_PIN},
    {LED4_PORT, LED4_PIN}
};

static bool BSP_LED_IsValid(BSP_LED_ID_t led)
{
    return ((unsigned int)led <
            (unsigned int)BSP_LED_COUNT);
}

void BSP_LED_Init(void)
{
    for (unsigned int i = 0U;
         i < (unsigned int)BSP_LED_COUNT;
         i++)
    {
        BSP_LED_Off((BSP_LED_ID_t)i);
    }
}

void BSP_LED_Set(BSP_LED_ID_t led, bool enable)
{
    if (!BSP_LED_IsValid(led))
    {
        return;
    }

    GPIO_HW_WritePin(led_table[led].port,
                     led_table[led].pin,
                     enable ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void BSP_LED_On(BSP_LED_ID_t led)
{
    BSP_LED_Set(led, true);
}

void BSP_LED_Off(BSP_LED_ID_t led)
{
    BSP_LED_Set(led, false);
}

void BSP_LED_Toggle(BSP_LED_ID_t led)
{
    if (!BSP_LED_IsValid(led))
    {
        return;
    }

    GPIO_HW_TogglePin(led_table[led].port,
                      led_table[led].pin);
}


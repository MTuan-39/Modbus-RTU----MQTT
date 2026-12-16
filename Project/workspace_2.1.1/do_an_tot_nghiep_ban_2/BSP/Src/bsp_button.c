/*
 * bsp_button.c
 *
 *  Created on: Oct 14, 2026
 *      Author: Admin
 */


#include "bsp_button.h"
#include "gpio_hw.h"
#include "board_config.h"

typedef struct
{
    GPIO_TypeDef *port;
    uint16_t pin;
} BSP_Button_Hardware_t;

typedef struct
{
    bool raw_pressed;
    bool stable_pressed;
    bool press_event;
    uint32_t last_change_ms;
} BSP_Button_State_t;

/* Physical button mapping */
static const BSP_Button_Hardware_t button_table[BSP_BUTTON_COUNT] =
{
    {BUTTON1_PORT, BUTTON1_PIN},
    {BUTTON2_PORT, BUTTON2_PIN}
};

/* Private button states */
static BSP_Button_State_t button_state[BSP_BUTTON_COUNT];

static bool BSP_Button_IsValid(BSP_BUTTON_ID_t button)
{
    return ((unsigned int)button <
            (unsigned int)BSP_BUTTON_COUNT);
}

static bool BSP_Button_ReadRaw(BSP_BUTTON_ID_t button)
{
    GPIO_PinState pin_state;

    pin_state = GPIO_HW_ReadPin(
        button_table[button].port,
        button_table[button].pin
    );

    /* Active LOW */
    return (pin_state == GPIO_PIN_RESET);
}

void BSP_Button_Init(void)
{
    uint32_t now = HAL_GetTick();

    for (unsigned int i = 0U;
         i < (unsigned int)BSP_BUTTON_COUNT;
         i++)
    {
        bool pressed = BSP_Button_ReadRaw((BSP_BUTTON_ID_t)i);

        button_state[i].raw_pressed = pressed;
        button_state[i].stable_pressed = pressed;
        button_state[i].press_event = false;
        button_state[i].last_change_ms = now;
    }
}

void BSP_Button_Update(void)
{
    uint32_t now = HAL_GetTick();

    for (unsigned int i = 0U;
         i < (unsigned int)BSP_BUTTON_COUNT;
         i++)
    {
        BSP_Button_State_t *state = &button_state[i];

        bool raw = BSP_Button_ReadRaw((BSP_BUTTON_ID_t)i);

        /* Detect a raw input transition */
        if (raw != state->raw_pressed)
        {
            state->raw_pressed = raw;
            state->last_change_ms = now;
        }

        /* Accept a change after debounce interval */
        if ((uint32_t)(now - state->last_change_ms)
            >= BUTTON_DEBOUNCE_MS)
        {
            if (state->stable_pressed != state->raw_pressed)
            {
                state->stable_pressed = state->raw_pressed;

                /* Generate event on press, not release */
                if (state->stable_pressed)
                {
                    state->press_event = true;
                }
            }
        }
    }
}

bool BSP_Button_IsPressed(BSP_BUTTON_ID_t button)
{
    if (!BSP_Button_IsValid(button))
    {
        return false;
    }

    return button_state[button].stable_pressed;
}

bool BSP_Button_TakePressed(BSP_BUTTON_ID_t button)
{
    if (!BSP_Button_IsValid(button))
    {
        return false;
    }

    bool event = button_state[button].press_event;
    button_state[button].press_event = false;

    return event;
}


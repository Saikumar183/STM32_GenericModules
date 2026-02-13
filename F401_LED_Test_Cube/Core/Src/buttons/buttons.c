/*
 * buttons.c
 *
 *  Created on: Jan 5, 2026
 *      Author: Dell
 */

#define BUTTONS_FILE
#include "buttons.h"

#define DEBOUNCE_MS  50

static uint32_t lastTick = 0;
static uint8_t  lastState = 0;

#include "main.h"
/* Optional future use */
void Button_Init(void)
{
    /* GPIO already initialized by CubeMX */
    /* Keep for future extensions (EXTI, timers, etc.) */
}
uint8_t Button_IsPressed(const ButtonConfig_t *btn)
{
    GPIO_PinState state = HAL_GPIO_ReadPin(btn->port, btn->pin);

    if (btn->polarity == BUTTON_ACTIVE_LOW)
        return (state == GPIO_PIN_RESET);
    else
        return (state == GPIO_PIN_SET);
}

uint8_t Button_WasPressed(const ButtonConfig_t *btn)
{
    uint32_t now = HAL_GetTick();
    uint8_t current = Button_IsPressed(btn);

    if (current != lastState && (now - lastTick) > DEBOUNCE_MS)
    {
    	HAL_GPIO_WritePin(BuzzerPin_GPIO_Port, BuzzerPin_Pin,GPIO_PIN_SET);
        lastTick = now;
        lastState = current;
        if (current)
    	{
        	HAL_GPIO_WritePin(BuzzerPin_GPIO_Port, BuzzerPin_Pin,GPIO_PIN_RESET);
            return 1;
    	}
    }
    return 0;
}

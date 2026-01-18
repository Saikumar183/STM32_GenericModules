/*
 * led.c
 *
 *  Created on: Jan 5, 2026
 *      Author: Dell
 */

#define LED_FILE
#include "led.h"


/* Green LED: PA8 */
/* Red LED  : PC5 */

void LED_Init(void)
{
    /* GPIO is already initialized by CubeMX */
}

void LED_On(const LedConfig_t *led)
{
    HAL_GPIO_WritePin(
        led->port,
        led->pin,
        (led->polarity == LED_ACTIVE_LOW) ? GPIO_PIN_RESET : GPIO_PIN_SET
    );
}

void LED_Off(const LedConfig_t *led)
{
    HAL_GPIO_WritePin(
        led->port,
        led->pin,
        (led->polarity == LED_ACTIVE_LOW) ? GPIO_PIN_SET : GPIO_PIN_RESET
    );
}

void LED_Toggle(const LedConfig_t *led)
{
    HAL_GPIO_TogglePin(led->port, led->pin);
}

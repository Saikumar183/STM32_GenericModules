/*
 * app.c
 *
 *  Created on: Jan 5, 2026
 *      Author: Dell
 */
#define APP_FILE

#include "app.h"
#include "../Led/led.h"
#include "../buttons/buttons.h"

/* Hardware mapping (ONLY place with GPIO knowledge) */
static const LedConfig_t greenLed = { GPIOA, GPIO_PIN_8, LED_ACTIVE_LOW };
static const LedConfig_t redLed   = { GPIOC, GPIO_PIN_5, LED_ACTIVE_LOW };
static const ButtonConfig_t clearBtn = { GPIOA, GPIO_PIN_0, BUTTON_ACTIVE_LOW };

void APP_Init(void)
{
	state = SYSTEM_OK;
	lastTick = 0;

	LED_Init();
    LED_Off(&greenLed);
    LED_Off(&redLed);
}

void APP_Run(void)
{
    switch (state)
    {
        case SYSTEM_OK:
            if (HAL_GetTick() - lastTick > 500)
            {
                LED_Toggle(&greenLed);
                LED_Off(&redLed);
                lastTick = HAL_GetTick();
            	state = SYSTEM_FAULT;
            }
            break;

        case SYSTEM_FAULT:
            if (HAL_GetTick() - lastTick > 200)
            {
                LED_Toggle(&redLed);
                LED_Off(&greenLed);
                lastTick = HAL_GetTick();
            }

            if (Button_WasPressed(&clearBtn))
            {
            	state = SYSTEM_OK;
            }
            break;
    }
}

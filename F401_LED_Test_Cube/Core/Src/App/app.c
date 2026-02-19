/*
 * app.c
 *
 *  Created on: Jan 5, 2026
 *      Author: Dell
 */
#define APP_FILE

#include "app.h"
#include "usart.h"
#include "../Led/led.h"
#include "../buttons/buttons.h"
#include "../SerialCom/SerialCom.h"
#include "../Lcd/lcd.h"
#include "main.h"
#include "string.h"

/* Hardware mapping (ONLY place with GPIO knowledge) */
static const LedConfig_t greenLed = { GPIOA, GPIO_PIN_8, LED_ACTIVE_LOW };
static const LedConfig_t redLed   = { GPIOC, GPIO_PIN_5, LED_ACTIVE_LOW };
static const ButtonConfig_t clearBtn = { GPIOA, GPIO_PIN_0, BUTTON_ACTIVE_LOW };

void APP_Init(void)
{
    /* Initial system state */
    state = SYSTEM_OK;
    prevState = SYSTEM_OK;
    lastTick = 0;

    LCD_Init();

    /* Initialize hardware modules */
    LED_Init();
    LED_Off(&greenLed);
    LED_Off(&redLed);

    Button_Init();   // safe even if empty

    /* UART initialization */
    UART_Init(&debugUart, &huart1);
    UART_StartReceiveIT(&debugUart);
    UART_SendString(&debugUart, "System Boot OK\r\n");

    HAL_UART_Receive_IT(&huart6, &rxData, 1);

}

void APP_Run(void)
{
    uint8_t uartRxByte;

    LCD_Task();

    if (LCD_IsReady())
    {
    	LCD_SetCursor(0,0);
    	LCD_Print("Hello World");

    	LCD_SetCursor(1,0);
    	LCD_Print("STM32 BareMetal");
    }

    if(Application.Flags.GenerateApplicationDelay ||(Button_IsPressed(&clearBtn)))
    {
    	char msg[] = "Hello from STM32\r\n";

    	HAL_UART_Transmit(&huart6, (uint8_t*)msg, strlen(msg), HAL_MAX_DELAY);
    	HAL_Delay(1000);

    	Application.Flags.GenerateApplicationDelay = RESET;
    }
    switch (state)
    {
        case SYSTEM_OK:
            /* Green heartbeat */
            if (HAL_GetTick() - lastTick > 500)
            {
                LED_Toggle(&greenLed);
                LED_Off(&redLed);
                lastTick = HAL_GetTick();
            }

            /* UART event */
            if (UART_ReadByte(&debugUart, &uartRxByte))
            {
                prevState = state;
                state = SYSTEM_UART;
            }
            break;

        case SYSTEM_FAULT:
            /* Red fast blink */
            if (HAL_GetTick() - lastTick > 200)
            {
                LED_Toggle(&redLed);
                LED_Off(&greenLed);
                lastTick = HAL_GetTick();
                buzzerBeep(50);
            }

            /* Button clears fault */
            if (Button_WasPressed(&clearBtn))
            {
                UART_SendString(&debugUart, "FAULT CLEARED\r\n");
                state = SYSTEM_OK;
            }

            /* UART event */
            if (UART_ReadByte(&debugUart, &uartRxByte))
            {
                prevState = state;
                state = SYSTEM_UART;
            }
            break;

        case SYSTEM_UART:
            /* ---- UART COMMAND HANDLER ---- */
            switch (uartRxByte)
            {
                case 's':
                    UART_SendString(&debugUart,
                        (prevState == SYSTEM_FAULT) ?
                        "STATUS: FAULT\r\n" :
                        "STATUS: OK\r\n");
                    break;

                case 'f':
                    UART_SendString(&debugUart, "FORCED FAULT\r\n");
                    state = SYSTEM_FAULT;
                    break;

                case 'c':
                    UART_SendString(&debugUart, "FAULT CLEARED\r\n");
                    state = SYSTEM_OK;
                    break;

                default:
                    UART_SendString(&debugUart, "UNKNOWN CMD\r\n");
                    break;
            }

            /* Return to previous state if unchanged */
            if (state == SYSTEM_UART)
            {
                state = prevState;
            }
            break;
    }
}
void buzzerBeep(int16_t msDelay)
{
	HAL_GPIO_WritePin(BuzzerPin_GPIO_Port, BuzzerPin_Pin,GPIO_PIN_SET);
	HAL_Delay(msDelay);
	HAL_GPIO_WritePin(BuzzerPin_GPIO_Port, BuzzerPin_Pin,GPIO_PIN_RESET);
}


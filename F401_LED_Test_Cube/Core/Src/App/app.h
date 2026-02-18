/*
 * app.h
 *
 *  Created on: Jan 5, 2026
 *      Author: Dell
 */

#ifndef APP_APP_H_
#define APP_APP_H_

#ifdef APP_FILE
#define APP_FILE_EXTERN
#else
#define APP_FILE_EXTERN extern
#endif


#include "stm32f4xx_hal.h"

typedef enum
{
    SYSTEM_OK = 0,
    SYSTEM_FAULT,
	SYSTEM_UART
} SystemState_t;
typedef struct
{
	uint8_t GenerateApplicationDelay:1;
}Flags_st;

typedef struct
{
	Flags_st Flags;
}Application_st;
APP_FILE_EXTERN Application_st Application;
APP_FILE_EXTERN SystemState_t state ;

APP_FILE_EXTERN SystemState_t prevState ;
APP_FILE_EXTERN uint32_t lastTick ;

APP_FILE_EXTERN uint8_t uartRxByte;
APP_FILE_EXTERN uint8_t rxData;


APP_FILE_EXTERN void APP_Init(void);
APP_FILE_EXTERN void APP_Run(void);

APP_FILE_EXTERN void buzzerBeep(int16_t msDelay);

#endif /* APP_APP_H_ */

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
    SYSTEM_FAULT
} SystemState_t;


APP_FILE_EXTERN SystemState_t state ;
APP_FILE_EXTERN uint32_t lastTick ;

APP_FILE_EXTERN void APP_Init(void);
APP_FILE_EXTERN void APP_Run(void);


#endif /* APP_APP_H_ */

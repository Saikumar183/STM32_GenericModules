/*
 * buttons.h
 *
 *  Created on: Jan 5, 2026
 *      Author: Dell
 */

#ifndef BUTTONS_BUTTONS_H_
#define BUTTONS_BUTTONS_H_

#include "stm32f4xx_hal.h"
#include <stdint.h>

#ifdef BUTTONS_FILE
#define BUTTONS_FILE_EXTERN
#else
#define BUTTONS_FILE_EXTERN extern
#endif

/* Button polarity */
typedef enum
{
    BUTTON_ACTIVE_HIGH = 0,
    BUTTON_ACTIVE_LOW
} ButtonPolarity_t;

/* Button configuration */
typedef struct
{
    GPIO_TypeDef     *port;
    uint16_t          pin;
    ButtonPolarity_t  polarity;
} ButtonConfig_t;

/* APIs */
BUTTONS_FILE_EXTERN uint8_t Button_IsPressed(const ButtonConfig_t *btn);
BUTTONS_FILE_EXTERN uint8_t Button_WasPressed(const ButtonConfig_t *btn);
BUTTONS_FILE_EXTERN void Button_Init(void);



#endif /* BUTTONS_BUTTONS_H_ */

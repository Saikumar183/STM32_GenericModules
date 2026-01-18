/*
 * led.h
 *
 *  Created on: Jan 5, 2026
 *      Author: Dell
 */

#ifndef LED_LED_H_
#define LED_LED_H_

#include "stm32f4xx_hal.h"

#ifdef LED_FILE
#define LED_FILE_EXTERN
#else
#define LED_FILE_EXTERN extern
#endif

/* LED identifiers */
typedef enum
{
    LED_GREEN = 0,
    LED_RED
} LED_t;

/* LED polarity */
typedef enum
{
    LED_ACTIVE_HIGH = 0,
    LED_ACTIVE_LOW
} LedPolarity_t;

/* LED configuration structure */
typedef struct
{
    GPIO_TypeDef *port;
    uint16_t      pin;
    LedPolarity_t polarity;
} LedConfig_t;

/* APIs */

LED_FILE_EXTERN void LED_Init(void);
LED_FILE_EXTERN void LED_On(const LedConfig_t *led);
LED_FILE_EXTERN void LED_Off(const LedConfig_t *led);
LED_FILE_EXTERN void LED_Toggle(const LedConfig_t *led);

#endif /* LED_LED_H_ */

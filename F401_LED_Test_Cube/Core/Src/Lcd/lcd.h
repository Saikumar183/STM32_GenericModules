/*
 * lcd.h
 *
 *  Created on: Feb 17, 2026
 *      Author: Dell
 */

#ifndef SRC_LCD_LCD_H_
#define SRC_LCD_LCD_H_

#ifdef LCD_FILE
#define LCD_FILE_EXTERN
#else
#define LCD_FILE_EXTERN extern
#endif


#include "stm32f4xx_hal.h"

/* Public Functions ----------------------------------------------------------*/
LCD_FILE_EXTERN void LCD_Init(void);
LCD_FILE_EXTERN void LCD_SendCommand(uint8_t cmd);
LCD_FILE_EXTERN void LCD_SendData(uint8_t data);
LCD_FILE_EXTERN void LCD_SendString(char *str);
LCD_FILE_EXTERN void LCD_SetCursor(uint8_t row, uint8_t col);
LCD_FILE_EXTERN void LCD_Clear(void);



#endif /* SRC_LCD_LCD_H_ */

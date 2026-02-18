/*
 * lcd.c
 *
 *  Created on: Feb 17, 2026
 *      Author: Dell
 */

#define LCD_FILE

#include "lcd.h"

/* Pin Definitions -----------------------------------------------------------*/
#define LCD_PORT        GPIOB

#define LCD_D4_PIN      GPIO_PIN_0
#define LCD_D5_PIN      GPIO_PIN_1
#define LCD_D6_PIN      GPIO_PIN_2
#define LCD_D7_PIN      GPIO_PIN_3

#define LCD_RS_PIN      GPIO_PIN_4
#define LCD_RW_PIN      GPIO_PIN_5
#define LCD_EN_PIN      GPIO_PIN_8

/* Private Functions ---------------------------------------------------------*/
static void LCD_EnablePulse(void);
static void LCD_Send4Bits(uint8_t data);

/* Small Delay */
static void LCD_Delay(uint32_t ms)
{
    HAL_Delay(ms);
}

/* Enable Pulse */
static void LCD_EnablePulse(void)
{
    HAL_GPIO_WritePin(LCD_PORT, LCD_EN_PIN, GPIO_PIN_SET);
    HAL_Delay(1);
    HAL_GPIO_WritePin(LCD_PORT, LCD_EN_PIN, GPIO_PIN_RESET);
    HAL_Delay(1);
}

/* Send 4 Bits */
static void LCD_Send4Bits(uint8_t data)
{
    HAL_GPIO_WritePin(LCD_PORT, LCD_D4_PIN, (data & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD_PORT, LCD_D5_PIN, (data & 0x02) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD_PORT, LCD_D6_PIN, (data & 0x04) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD_PORT, LCD_D7_PIN, (data & 0x08) ? GPIO_PIN_SET : GPIO_PIN_RESET);

    LCD_EnablePulse();
}

/* Send Command */
void LCD_SendCommand(uint8_t cmd)
{
    HAL_GPIO_WritePin(LCD_PORT, LCD_RS_PIN, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD_PORT, LCD_RW_PIN, GPIO_PIN_RESET);

    LCD_Send4Bits(cmd >> 4);
    LCD_Send4Bits(cmd & 0x0F);

    HAL_Delay(2);
}

/* Send Data */
void LCD_SendData(uint8_t data)
{
    HAL_GPIO_WritePin(LCD_PORT, LCD_RS_PIN, GPIO_PIN_SET);
    HAL_GPIO_WritePin(LCD_PORT, LCD_RW_PIN, GPIO_PIN_RESET);

    LCD_Send4Bits(data >> 4);
    LCD_Send4Bits(data & 0x0F);

    HAL_Delay(2);
}

/* Initialize LCD */
void LCD_Init(void)
{
    HAL_Delay(50);

    HAL_GPIO_WritePin(LCD_PORT, LCD_RS_PIN | LCD_RW_PIN | LCD_EN_PIN, GPIO_PIN_RESET);

    /* Force 8-bit mode */
    LCD_Send4Bits(0x03);
    HAL_Delay(5);

    LCD_Send4Bits(0x03);
    HAL_Delay(1);

    LCD_Send4Bits(0x03);
    HAL_Delay(1);

    /* Set 4-bit mode */
    LCD_Send4Bits(0x02);
    HAL_Delay(1);

    /* Function Set: 4-bit, 2 lines, 5x8 font */
    LCD_SendCommand(0x28);

    /* Display ON, Cursor OFF */
    LCD_SendCommand(0x0C);

    /* Clear Display */
    LCD_SendCommand(0x01);

    /* Entry Mode */
    LCD_SendCommand(0x06);

    LCD_SetCursor(0,0);
    LCD_SendString("Hello");

    LCD_SetCursor(1,0);
    LCD_SendString("STM32");
}

/* Set Cursor */
void LCD_SetCursor(uint8_t row, uint8_t col)
{
    uint8_t address;

    if (row == 0)
        address = 0x00 + col;
    else
        address = 0x40 + col;

    LCD_SendCommand(0x80 | address);
}

/* Send String */
void LCD_SendString(char *str)
{
    while (*str)
    {
        LCD_SendData(*str++);
    }
}

/* Clear */
void LCD_Clear(void)
{
    LCD_SendCommand(0x01);
    HAL_Delay(2);
}

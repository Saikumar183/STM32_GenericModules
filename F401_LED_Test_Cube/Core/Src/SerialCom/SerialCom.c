/*
 * SerialCom.c
 *
 *  Created on: Jan 18, 2026
 *      Author: Dell
 */


#define SERIALCOM_FILE

#include "SerialCom.h"
/*
void UART_Init(UartDrv_t *uart, UART_HandleTypeDef *huart)
{
    uart->huart = huart;
}

HAL_StatusTypeDef UART_Send(UartDrv_t *uart, uint8_t *data, uint16_t len)
{
    return HAL_UART_Transmit(uart->huart, data, len, HAL_MAX_DELAY);
}

HAL_StatusTypeDef UART_SendString(UartDrv_t *uart, const char *str)
{
    return HAL_UART_Transmit(
        uart->huart,
        (uint8_t *)str,
        strlen(str),
        HAL_MAX_DELAY
    );
}

HAL_StatusTypeDef UART_Receive(
    UartDrv_t *uart,
    uint8_t *data,
    uint16_t len,
    uint32_t timeout)
{
    return HAL_UART_Receive(uart->huart, data, len, timeout);
}
*/
void UART_Init(UartDrv_t *uart, UART_HandleTypeDef *huart)
{
    uart->huart = huart;
    UartRB_Init(&uart->rxRb);
}

void UART_StartReceiveIT(UartDrv_t *uart)
{
    if(HAL_UART_Receive_IT(uart->huart, &uart->rxByte, 1) == HAL_OK)
    {
//        HAL_GPIO_TogglePin(BuzzerPin_GPIO_Port, BuzzerPin_Pin);
    }
}

HAL_StatusTypeDef UART_Send(UartDrv_t *uart, uint8_t *data, uint16_t len)
{
    return HAL_UART_Transmit(uart->huart, data, len, HAL_MAX_DELAY);
}

HAL_StatusTypeDef UART_SendString(UartDrv_t *uart, const char *str)
{
    return HAL_UART_Transmit(
        uart->huart,
        (uint8_t *)str,
        strlen(str),
        HAL_MAX_DELAY
    );
}

uint8_t UART_ReadByte(UartDrv_t *uart, uint8_t *byte)
{
    return UartRB_Get(&uart->rxRb, byte);
}

/*
 * SerialCom.h
 *
 *  Created on: Jan 18, 2026
 *      Author: Dell
 */

#ifndef SRC_SERIALCOM_SERIALCOM_H_
#define SRC_SERIALCOM_SERIALCOM_H_

#include "stm32f4xx_hal.h"
#include "uart_rb.h"
#include <stdint.h>

#ifdef SERIALCOM_FILE
#define SERIALCOM_FILE_EXTERN
#else
#define SERIALCOM_FILE_EXTERN extern
#endif


/* UART handle wrapper */
typedef struct
{
    UART_HandleTypeDef *huart;
    UartRingBuffer_t   rxRb;
    uint8_t            rxByte;
} UartDrv_t;

SERIALCOM_FILE_EXTERN UartDrv_t debugUart;

/* APIs */
SERIALCOM_FILE_EXTERN void UART_Init(UartDrv_t *uart, UART_HandleTypeDef *huart);
SERIALCOM_FILE_EXTERN void UART_StartReceiveIT(UartDrv_t *uart);
SERIALCOM_FILE_EXTERN HAL_StatusTypeDef UART_Send(UartDrv_t *uart, uint8_t *data, uint16_t len);
SERIALCOM_FILE_EXTERN HAL_StatusTypeDef UART_SendString(UartDrv_t *uart, const char *str);
SERIALCOM_FILE_EXTERN uint8_t UART_ReadByte(UartDrv_t *uart, uint8_t *byte);
/*
SERIALCOM_FILE_EXTERN void UART_Init(UartDrv_t *uart, UART_HandleTypeDef *huart);
SERIALCOM_FILE_EXTERN HAL_StatusTypeDef UART_Send(UartDrv_t *uart, uint8_t *data, uint16_t len);
SERIALCOM_FILE_EXTERN HAL_StatusTypeDef UART_SendString(UartDrv_t *uart, const char *str);
SERIALCOM_FILE_EXTERN HAL_StatusTypeDef UART_Receive(UartDrv_t *uart, uint8_t *data, uint16_t len, uint32_t timeout);
*/
#endif /* SRC_SERIALCOM_SERIALCOM_H_ */

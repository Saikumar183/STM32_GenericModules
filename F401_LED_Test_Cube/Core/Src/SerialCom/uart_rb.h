/*
 * uart_rb.h
 *
 *  Created on: Jan 18, 2026
 *      Author: Dell
 */

#ifndef SRC_SERIALCOM_UART_RB_H_
#define SRC_SERIALCOM_UART_RB_H_

#include <stdint.h>

#ifdef UARTRB_FILE
#define UARTRB_FILE_EXTERN
#else
#define UARTRB_FILE_EXTERN extern
#endif

#define UART_RB_SIZE   64

typedef struct
{
    uint8_t buffer[UART_RB_SIZE];
    volatile uint16_t head;
    volatile uint16_t tail;
} UartRingBuffer_t;

UARTRB_FILE_EXTERN void UartRB_Init(UartRingBuffer_t *rb);
UARTRB_FILE_EXTERN uint8_t UartRB_IsEmpty(UartRingBuffer_t *rb);
UARTRB_FILE_EXTERN uint8_t UartRB_IsFull(UartRingBuffer_t *rb);
UARTRB_FILE_EXTERN void UartRB_Put(UartRingBuffer_t *rb, uint8_t data);
UARTRB_FILE_EXTERN uint8_t UartRB_Get(UartRingBuffer_t *rb, uint8_t *data);


#endif /* SRC_SERIALCOM_UART_RB_H_ */

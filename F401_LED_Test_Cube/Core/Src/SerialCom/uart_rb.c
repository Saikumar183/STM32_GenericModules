/*
 * uart_rb.c
 *
 *  Created on: Jan 18, 2026
 *      Author: Dell
 */

#define UARTRB_FILE

#include "uart_rb.h"

void UartRB_Init(UartRingBuffer_t *rb)
{
    rb->head = 0;
    rb->tail = 0;
}

uint8_t UartRB_IsEmpty(UartRingBuffer_t *rb)
{
    return (rb->head == rb->tail);
}

uint8_t UartRB_IsFull(UartRingBuffer_t *rb)
{
    return ((rb->head + 1) % UART_RB_SIZE) == rb->tail;
}

void UartRB_Put(UartRingBuffer_t *rb, uint8_t data)
{
    if (!UartRB_IsFull(rb))
    {
        rb->buffer[rb->head] = data;
        rb->head = (rb->head + 1) % UART_RB_SIZE;
    }
}

uint8_t UartRB_Get(UartRingBuffer_t *rb, uint8_t *data)
{
    if (UartRB_IsEmpty(rb))
        return 0;

    *data = rb->buffer[rb->tail];
    rb->tail = (rb->tail + 1) % UART_RB_SIZE;
    return 1;
}

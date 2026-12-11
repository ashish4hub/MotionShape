#ifndef USART_H

#define USART_H

#include <stdint.h>

/* USART TX Status */
typedef enum
{
    USART_READY,
    USART_OK,
    USART_BUSY,
    USART_DONE,
    USART_ERROR
}USART_TX_status;


void usart_init(uint32_t baud);
USART_TX_status usart_transmit(const uint8_t *data, uint16_t length);

uint8_t usart_read(void);

#endif
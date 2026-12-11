#ifndef USART_H
#define USART_H

#include <stdint.h>

/* USART TX Status */
typedef enum
{
    USART_TX_READY,
    USART_TX_OK,
    USART_TX_BUSY,
    USART_TX_ERROR
}USART_TX_status;

/* USART RX Status */
typedef enum
{
    USART_RX_READY,
    USART_RX_BUSY,
    USART_RX_OK,
    USART_RX_ERROR
} USART_RX_status;

/*------------------------------- General Functionality ---------------------------*/

void usart_init(uint32_t baud);               // Initialize USART2 with Baud rate

USART_TX_status usart_transmit(const uint8_t *data, uint16_t length);             // Transmit data over USART

USART_RX_status usart_receive(uint8_t *data, uint16_t length);                   // Receive USART data

USART_TX_status usart_tx_status(void);                          // Returns USART Transmission status

USART_RX_status usart_rx_status(void);                         // Returns USART Receiver status


/*-------------------------- Callback Implementation -------------------------*/
typedef void (*usart_tx_callback_t) (void);
typedef void (*usart_rx_callback_t) (void);

void usart_register_tx_callback(usart_rx_callback_t callback);
void usart_register_rx_callback(usart_tx_callback_t callback);

#endif
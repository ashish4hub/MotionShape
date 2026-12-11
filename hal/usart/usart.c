/*========================================================= USART Driver =========================================================*/

/*
* MCU = STM32F401CCU6
* Core = ARM Cortex-M4
* Flash = 256 KB
* SRAM = 64 KB
* Peripheral = USART2
* Pins: PA2 --> TX, PA3 --> RX
*/

/*
* => Driver is Developed under MotionShape Project [https://github.com/ashish4hub/MotionShape]
*/


#include "../core/stm32f401xx.h"
#include "../gpio/gpio.h"
#include "../core/stm32f401xx_init/stm32f401xx_init.h"
#include "../nvic/nvic.h"
#include "../gpio/gpio.h"
#include "../usart/usart.h"

#define NULL 0UL

/* TX handling structure */
typedef struct
{
    const uint8_t *tx_data;
    uint16_t tx_length;
    uint16_t tx_position;
    volatile USART_TX_status tx_state;
} USART_TX_handle;
static USART_TX_handle tx_handle;

/* RX handling structure */
typedef struct
{
    uint8_t *rx_data;
    uint16_t rx_length;
    uint16_t rx_position;
    volatile USART_RX_status rx_state;
} USART_RX_handle;
static USART_RX_handle rx_handle;

/*----------------------------------------- USART Status APIs --------------------------------------*/

USART_TX_status usart_tx_status(void)
{
    return tx_handle.tx_state;
}

USART_RX_status usart_rx_status(void)
{
    return rx_handle.rx_state;
}


/*--------------------------------------- General USART Functions ------------------------------*/

/* USART Initialization */
void usart_init(uint32_t baud)
{
    /* Enable USART2 peripheral clock */
    RCC->RCC_APB1ENR |= (1U << 17);

    /* Configure Pin PA2 for TX and PA3 for RX */
    gpio_init(GPIOA, 2, GPIO_MODE_ALTERNATE);
    gpio_init(GPIOA, 3, GPIO_MODE_ALTERNATE);

    /* Set output type */
    gpio_set_out_type(GPIOA, 2, GPIO_OTYPE_PUSH_PULL);

    /* Set Alternate Function*/
    gpio_set_alternate_function(GPIOA, 2, 7);
    gpio_set_alternate_function(GPIOA, 3, 7);

    uint32_t PCLK1 = system_get_pclk1();

    /* Mantissa */
    uint32_t mantissa = PCLK1 / (16U * baud);

    /* Remainder */
    uint32_t remainder = PCLK1 - (mantissa * 16U * baud);

    /* Fraction Part */
    uint32_t fraction = ((remainder * 16U) + (8U * baud)) / (16U * baud);

    uint32_t brr = (mantissa << 4U) | fraction;

    /* USART2 BRR */
    USART2->BRR = brr;

    /* Enable TX and RX */
    USART2->CR1 |= (1 << 3U);
    USART2->CR1 |= (1 << 2U);

    /* USART2 Enable */
    USART2->CR1 |= (1 << 13U);

    /* USART2 Interrupt Enable */
    nvic_enable(USART2_IRQn);
}

/* USART Transmit */
USART_TX_status usart_transmit(const uint8_t *data, uint16_t length)
{
    /* Validate parameters */
    if(data == NULL || length == NULL) return USART_TX_ERROR;

    /* Return BUSY if Transmission is still ongoing */
    if(tx_handle.tx_state == USART_TX_BUSY) return USART_TX_BUSY;

    /* Initialize Transmission */
    tx_handle.tx_data = data;
    tx_handle.tx_length = length;
    tx_handle.tx_position = 0;
    tx_handle.tx_state = USART_TX_BUSY;

    /* Enable TXEIE Interrupt */
    USART2->CR1 |= (1U << 7);

    return USART_TX_OK;
}

/* USART Receive */
USART_RX_status usart_receive(uint8_t *data, uint16_t length)
{
    /* Validate parameters */
    if(data == NULL || length == NULL) return USART_RX_ERROR;

    /* Return BUSY if previous message is still being received */
    if(rx_handle.rx_state == USART_RX_BUSY) return USART_RX_BUSY;

    /* Initialize Receiving */
    rx_handle.rx_data = data;
    rx_handle.rx_length = length;
    rx_handle.rx_position = 0;
    rx_handle.rx_state = USART_RX_BUSY;

    /* Enable RXNEIE Interrupt */
    USART2->CR1 |= (1U << 5);

    return USART_RX_OK;
}


/*-------------------------------------- Callback Implementaion ----------------------------*/

/* RX Callback */
static usart_rx_callback_t rx_callback = NULL;

void usart_register_rx_callback(usart_rx_callback_t callback)
{
    rx_callback = callback;
}

/* TX Callback */
static usart_tx_callback_t tx_callback = NULL;

void usart_register_tx_callback(usart_tx_callback_t callback)
{
    tx_callback = callback;
}


/*--------------------------------- USART2 Interrupt Service Routine -----------------------------*/
void USART2_IRQHandler(void)
{
    /*------------------------------ RX Handling --------------------------*/
    if((USART2->SR & (1U << 5)) && (USART2->CR1 & (1U << 5)))
    {
        if(rx_handle.rx_position < rx_handle.rx_length)
        {
            uint8_t received_byte;
            received_byte = USART2->DR;
            rx_handle.rx_data[rx_handle.rx_position] = received_byte;
            rx_handle.rx_position++;
        }
        
        if (rx_handle.rx_position == rx_handle.rx_length)
        {
            USART2->CR1 &= ~(1U << 5);                     // Disable RXNEIE Interrupt
            rx_handle.rx_state = USART_RX_READY;

            /* RX Callback */
            if(rx_callback != NULL)
            {
                rx_callback();
            }
        }
    }

    /*----------------------------- TX Handling --------------------------*/
    if((USART2->SR & (1U << 7)) && (USART2->CR1 & (1U << 7)))
    {
        if(tx_handle.tx_position < tx_handle.tx_length)
        {
            USART2->DR = tx_handle.tx_data[tx_handle.tx_position];

            tx_handle.tx_position++;
        }

        /* Disable TXEIE interrupt and Enable TCIE Interrupt if requested number of bytes are loaded */
        if(tx_handle.tx_position == tx_handle.tx_length)
        {
            USART2->CR1 &= ~(1U << 7);
            USART2->CR1 |= (1U << 6);
        }
    }

    /* Disable TCIE Interrupt after complition */
    if((USART2->SR & (1U << 6)) && (USART2->CR1 & (1U << 6)))
    {
        USART2->CR1 &= ~(1U << 6);
        tx_handle.tx_state = USART_TX_READY;

        if(tx_callback != NULL)
        {
            tx_callback();
        }
    }
}
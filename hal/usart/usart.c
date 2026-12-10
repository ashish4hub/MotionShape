/* USART Driver */

/*
Interrupt driven USART data Transmitting and Receiving
*/

/*
* MCU = STM32F401CCU6
* Peripheral = USART2
*/


#include <stdbool.h>
#include "../core/stm32f401xx.h"
#include "../gpio/gpio.h"
#include "../core/stm32f401xx_init/stm32f401xx_init.h"
#include "../nvic/nvic.h"
#include "../gpio/gpio.h"


/*-------------------------------------------- Buffer ----------------------------------------*/
#define TX_buffer_size 64
#define RX_buffer_size 64

volatile uint8_t TX_BUFFER[TX_buffer_size];
volatile uint8_t TX_HEAD = 0;
volatile uint8_t TX_TAIL = 0;

volatile uint8_t RX_BUFFER[RX_buffer_size];
volatile uint8_t RX_HEAD = 0;
volatile uint8_t RX_TAIL = 0;

/*---------------------------------------- Buffer status APIs ----------------------------------*/
bool tx_buffer_empty(void)
{
    if(TX_HEAD == TX_TAIL) return true;
    else return false;
}

bool tx_buffer_full(void)
{
    if((TX_HEAD + 1) % TX_buffer_size == TX_TAIL) return true;
    else return false;
}

bool rx_buffer_empty(void)
{
    if(RX_HEAD == RX_TAIL) return true;
    else return false;
}

bool rx_buffer_full(void)
{
    if((RX_HEAD + 1) % RX_buffer_size == RX_TAIL) return true;
    else return false;
}

/*------------------------------------- Internal Operation Functions ----------------------------*/

/* Push byte into TX buffer */
bool tx_push_byte(uint8_t data)
{
    if(tx_buffer_full() == true) return false;

    TX_BUFFER[TX_HEAD] = data;
    TX_HEAD = (TX_HEAD + 1) % TX_buffer_size;
    return true;
}

/* Retrieve byte from TX buffer */
bool tx_pop_byte(uint8_t *data)
{
    if(tx_buffer_empty() == true) return false;

    *data = TX_BUFFER[TX_TAIL];
    TX_TAIL = (TX_TAIL + 1) % TX_buffer_size;

    return true;
}

/* Store received byte into RX buffer */
bool rx_store_byte(uint8_t data)
{
    if(rx_buffer_full() == true) return false;

    RX_BUFFER[RX_HEAD] = data;
    RX_HEAD = (RX_HEAD + 1) % RX_buffer_size;
    return true;
}

/* Read received byte from RX buffer */
bool rx_pop_byte(uint8_t *data)
{
    if(rx_buffer_empty() == true) return false;
    
    *data = RX_BUFFER[RX_TAIL];
    RX_TAIL = (RX_TAIL + 1) % RX_buffer_size;

    return true;
}


/*--------------------------------------- Public Interface Functions ------------------------------*/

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

    /* Enable RX Interrupt */
    USART2->CR1 |= (1U << 5);

    /* USART2 Interrupt Enable */
    nvic_enable(USART2_IRQn);
}

/* USART Transmit */
void usart_print(const char *string)
{
    while(*string)
    {
        tx_push_byte(*string++);
        USART2->CR1 |= (1U << 7);
    }
}

/* USART Read */
uint8_t usart_read(void)
{

}

/*--------------------------------- USART2 Interrupt Service Routine -----------------------------*/
void USART2_IRQHandler(void)
{
    /* TX Handling */
    if((USART2->SR & (1U << 7)) && (USART2->CR1 & (1U << 7)))
    {
        uint8_t tx_data;

        if(tx_pop_byte(&tx_data))
        {
            USART2->DR = tx_data;
        }
        else
        {
            USART2->CR1 &= ~(1U << 7);
        }
    }

    /* RX Handling */
    if(USART2->SR & (1U << 5))
    {
        uint8_t rx_data = (uint8_t)USART2->DR;
        rx_store_byte(rx_data);
    }
}
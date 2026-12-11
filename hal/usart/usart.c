/*========================================================= USART Driver =========================================================*/
/*
* MCU = STM32F401CCU6
* Core = ARM Cortex-M4
* Flash = 256 KB
* SRAM = 65 KB
* Peripheral = USART2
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

USART_TX_handle tx_handle;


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
USART_TX_status usart_transmit(const uint8_t *data, uint16_t length)
{
    if(data == NULL || length == NULL) return USART_ERROR;

    if(tx_handle.tx_state == USART_BUSY) return USART_BUSY;

    /* Initialize Transmission */
    tx_handle.tx_data = data;
    tx_handle.tx_length = length;
    tx_handle.tx_position = 0;
    tx_handle.tx_state = USART_BUSY;

    USART2->CR1 |= (1U << 7);

    return USART_OK;
}

/* USART Read */
uint8_t usart_read(void)
{

}

/*--------------------------------- USART2 Interrupt Service Routine -----------------------------*/
void USART2_IRQHandler(void)
{
    /* RX Handling */
    if(USART2->SR & (1U << 5))
    {
    }

    /* TX Handling */
    if((USART2->SR & (1U << 7)) && (USART2->CR1 & (1U << 7)))
    {
        if(tx_handle.tx_position < tx_handle.tx_length)
        {
            USART2->DR = tx_handle.tx_data[tx_handle.tx_position];

            tx_handle.tx_position++;
        }

        else
        /* Disable TXEIE interrupt and Enable TCIE Interrupt */
        {
            USART2->CR1 &= ~(1U << 7);
            USART2->CR1 |= (1U << 6);
        }

        /* Disable TCIE Interrupt after complition */
        if((USART2->SR & (1U << 7)) && (USART2->CR1 & (1U << 6)))
        {
            USART2->CR1 &= ~(1U << 6);
            tx_handle.tx_state = USART_READY;
        }
    }
}
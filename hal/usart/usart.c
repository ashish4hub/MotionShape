/* USART Driver */

/*
* MCU = STM32F401CCU6
* Peripheral = USART2
*/

#include "../core/stm32f401xx.h"
#include "../gpio/gpio.h"
#include "../core/root/system_init/stm32f401xx_init.h"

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
}

/* USART Transmit */
void usart_write(uint8_t data)
{
    while ((USART2->SR & (1U << 7)) == 0)
    {
        
    }
    USART2->DR = data;
}
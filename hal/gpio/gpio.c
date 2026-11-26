/* GPIO Driver For STM32F401 */

#include "gpio.h"

/* RCC Base Address */
#define RCC_BASE 0x40023800UL

/* RCC_AHB1ENR Offset */
#define RCC_AHB1ENR_OFFSET 0x30U

/* RCC_AH1BNR Register Address */
#define RCC_AHB1ENR (*(volatile uint32_t *)(RCC_BASE + RCC_AHB1ENR_OFFSET))

/* RCC_AHB1ENR Bits */
#define GPIO_A_EN 0
#define GPIO_B_EN 1
#define GPIO_C_EN 2
#define GPIO_D_EN 3
#define GPIO_E_EN 4
#define GPIO_H_EN 7


/* Enable GPIO Clock for Selected Port */
static void gpio_clck_enb(gpio_reg_t *GPIOx)
{
    if (GPIOx == GPIOA)
    {
        RCC_AHB1ENR |= (1U << GPIO_A_EN);
    }
    else if (GPIOx == GPIOB)
    {
        RCC_AHB1ENR |= (1U << GPIO_B_EN);
    }
    else if (GPIOx == GPIOC)
    {
        RCC_AHB1ENR |= (1U << GPIO_C_EN);
    }
    else if (GPIOx == GPIOD)
    {
        RCC_AHB1ENR |= (1U << GPIO_D_EN);
    }
    else if (GPIOx == GPIOE)
    {
        RCC_AHB1ENR |= (1U << GPIO_E_EN);
    }
    else if (GPIOx == GPIOH)
    {
        RCC_AHB1ENR |= (1U << GPIO_H_EN);
    }
}

/* GPIO Initialization */
void gpio_init(gpio_reg_t *GPIOx, uint8_t pin, GPIO_mode_t mode)
{
    /* GPIO Peripheral Clock Enable */
    gpio_clck_enb(GPIOx);

    /* MODER Register */
    uint32_t shift = 2U * pin;
    uint32_t mask = 3U << shift;

    GPIOx->MODER &= ~mask;                           // Clear Bits
    GPIOx->MODER |= ((uint32_t)mode << shift);      // Set Bits

    /* OTYPER Register */
    GPIOx->OTYPER &= ~(1U << pin);             // Push-pull


    /* OSPEEDR Register */
    GPIOx->OSPEEDR &= ~mask;
    GPIOx->OSPEEDR |= ((uint32_t)1 << shift);         // Medium speed
}
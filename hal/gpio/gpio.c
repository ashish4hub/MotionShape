/* GPIO Driver For STM32F401 */

/*
* Target MCU = STM32F401
* F_CPU = 84 MHz
*/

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
    GPIOx->OSPEEDR |= ((uint32_t)0 << shift);         // Low speed
}

/* GPIO Write Function */
void gpio_write(gpio_reg_t *GPIOx, uint8_t pin, GPIO_state_t state)
{
    if(state == GPIO_HIGH)
    {
        GPIOx->ODR |= (GPIO_HIGH << pin);
    }
    else if (state == GPIO_LOW)
    {
        GPIOx->ODR &= ~(GPIO_HIGH << pin);
    }
}

/* GPIO Output Type Set Function */
void gpio_set_out_type(gpio_reg_t *GPIOx, uint8_t pin, GPIO_OutputType_t out_type)
{
    if(out_type == GPIO_OTYPE_OPEN_DRAIN)
    {
        GPIOx->OTYPER |= (1U << pin);
    }
    if (out_type == GPIO_OTYPE_PUSH_PULL)
    {
        GPIOx->OTYPER &= ~(1U << pin);
    }
}

/* GPIO Output Speed */
void gpio_set_out_speed(gpio_reg_t *GPIOx, uint8_t pin, GPIO_ospeedr_t out_speed)
{
    /* OSPEEDR Register */
    uint32_t shift = 2U * pin;
    uint32_t mask = 3U << shift;

    /* Clear Bit */
    GPIOx->OSPEEDR &= ~mask;

    if (out_speed == GPIO_OUT_SPEED_LOW)
    {
        GPIOx->OSPEEDR &= ~mask;
    }
    else if (out_speed == GPIO_OUT_SPEED_MEDIUM)
    {
        GPIOx->OSPEEDR |= (GPIO_OUT_SPEED_MEDIUM << shift);
    }
    else if (out_speed == GPIO_OUT_SPEED_HIGH)
    {
        GPIOx->OSPEEDR |= (GPIO_OUT_SPEED_HIGH << shift);
    }
    else if (out_speed == GPIO_OUT_SPEED_VERY_HIGH)
    {
        GPIOx->OSPEEDR |= (GPIO_OUT_SPEED_VERY_HIGH << shift);
    }

}

/* GPIO Pull-up/Pull-down */
void gpio_set_pull(gpio_reg_t *GPIOx, uint8_t pin, GPIO_pull_up_down_t gpio_pull)
{
    /* GPIO_PUPDR Registetr */
    uint32_t shift = 2U * pin;
    uint32_t mask = (3U << shift);

    /* Clear Bit */
    GPIOx->PUPDR &= ~mask;

    if (gpio_pull == GPIO_NO_PULL)
    {
        GPIOx->PUPDR &= ~(GPIO_NO_PULL << shift);
    }
    else if (gpio_pull == GPIO_PULL_UP)
    {
        GPIOx->PUPDR |= (GPIO_PULL_UP << shift);
    }
    else if (gpio_pull == GPIO_PULL_DOWN)
    {
        GPIOx->PUPDR |= (GPIO_PULL_DOWN << shift);
    }
}

/* GPIO Read */
GPIO_state_t gpio_read(gpio_reg_t *GPIOx, uint8_t pin)
{
    uint32_t value = GPIOx->IDR >> pin;

    if ((value & 1) == 1U)
    {
        return GPIO_HIGH;
    }
    else return GPIO_LOW;
}

/* GPIO Alternate Function */
void gpio_set_alternate_function(gpio_reg_t *GPIOx, uint8_t pin, uint8_t alternate_fnc)
{
    /* AFRL & AFRH Register */
    uint32_t shift = (4U * (pin % 8));
    uint32_t mask = 0xFU << shift;

    if (pin <= 7)
    {
        GPIOx->AFRL &= ~mask;
        GPIOx->AFRL |= (alternate_fnc << shift);
    }
    else if (pin > 7)
    {
        GPIOx->AFRH &= ~mask;
        GPIOx->AFRH |= (alternate_fnc << shift);
    }
}

/* GPIO Toggle Pin */
void gpio_toggle(gpio_reg_t *GPIOx, uint8_t pin)
{
    GPIOx->ODR ^= (1U << pin);
}
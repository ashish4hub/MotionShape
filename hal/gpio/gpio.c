/* GPIO Driver For STM32F401 */

#include "gpio.h"

/* GPIOx Register Offset */
#define GPIOx_MODER_OFFSET 0x00U
#define GPIOx_OTYPER_OFFSET 0x04U
#define GPIOx_OSPEEDR_OFFEST 0x08U
#define GPIOx_PUPDR_OFFSET 0x0CU
#define GPIOx_IDR_OFFSET 0x10U
#define GPIOx_ODR_OFFSET 0x14U
#define GPIOx_BSRR_OFFSET 0x18U
#define GPIOx_LCKR_OFFSET 0x1CU
#define GPIOx_AFRl_OFFSET 0x20U
#define GPIOx_AFRH_OFFSET 0x24U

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
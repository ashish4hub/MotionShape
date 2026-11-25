#ifndef GPIO_H

#define GPIO_H

#include <stdint.h>

/* GPIO Base Address */
#define GPIOA_BASE 0x40020000UL
#define GPIOB_BASE 0x40020400UL
#define GPIOC_BASE 0x40020800UL
#define GPIOD_BASE 0x40020C00UL
#define GPIOE_BASE 0x40021000UL
#define GPIOH_BASE 0x40021C00UL

/* Operation Mode */
typedef enum
{
    GPIO_MODE_INPUT = 0,
    GPIO_MODE_OUTPUT,
    GPIO_MODE_ALTERNATE,
    GPIO_MODE_ANALOG
}GPIO_mode_t;

/* GPIO State */
typedef enum
{
    GPIO_LOW = 0,
    GPIO_HIGH
}GPIO_state_t;

/* Register Structure */
typedef struct 
{
    volatile uint32_t moder;
    volatile uint32_t otyper;
    volatile uint32_t ospeedr;
    volatile uint32_t pupdr;
    volatile uint32_t idr;
    volatile uint32_t odr;
    volatile uint32_t bsrr;
    volatile uint32_t lcklr;
    volatile uint32_t afrl;
    volatile uint32_t afrh;
} gpio_reg_t;

#define GPIOA ((gpio_reg_t *)GPIOA_BASE)
#define GPIOB ((gpio_reg_t *)GPIOB_BASE)
#define GPIOC ((gpio_reg_t *)GPIOC_BASE)
#define GPIOD ((gpio_reg_t *)GPIOD_BASE)
#define GPIOE ((gpio_reg_t *)GPIOE_BASE)
#define GPIOH ((gpio_reg_t *)GPIOH_BASE)

void gpio_init(void);
void gpio_write(void);
void gpio_read(void);
void gpio_toggle(void);

#endif
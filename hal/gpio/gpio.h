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

/* GPIO Output Type */
typedef enum
{
    GPIO_OTYPE_PUSH_PULL = 0,
    GPIO_OTYPE_OPEN_DRAIN
} GPIO_OutputType_t;

/* GPIO Output Speed Register */
typedef enum
{
    GPIO_OUT_SPEED_LOW = 0,
    GPIO_OUT_SPEED_MEDIUM,
    GPIO_OUT_SPEED_HIGH,
    GPIO_OUT_SPEED_VERY_HIGH
}GPIO_ospeedr_t;

/* GPIO Pull-up Pull-down */
typedef enum
{
    GPIO_NO_PULL = 0,
    GPIO_PULL_UP,
    GPIO_PULL_DOWN,
}GPIO_pull_up_down_t;

/* Register Structure */
typedef struct 
{
    volatile uint32_t MODER;
    volatile uint32_t OTYPER;
    volatile uint32_t OSPEEDR;
    volatile uint32_t PUPDR;
    volatile uint32_t IDR;
    volatile uint32_t ODR;
    volatile uint32_t BSRR;
    volatile uint32_t LCKR;
    volatile uint32_t AFRL;
    volatile uint32_t AFRH;
} gpio_reg_t;

/* GPIO Register Address */
#define GPIOA ((gpio_reg_t *)GPIOA_BASE)
#define GPIOB ((gpio_reg_t *)GPIOB_BASE)
#define GPIOC ((gpio_reg_t *)GPIOC_BASE)
#define GPIOD ((gpio_reg_t *)GPIOD_BASE)
#define GPIOE ((gpio_reg_t *)GPIOE_BASE)
#define GPIOH ((gpio_reg_t *)GPIOH_BASE)

void gpio_init(gpio_reg_t *GPIOx, uint8_t pin, GPIO_mode_t mode);
void gpio_write(gpio_reg_t *GPIOx, uint8_t pin, GPIO_state_t state);
void gpio_set_out_type(gpio_reg_t *GPIOx, uint8_t pin, GPIO_OutputType_t out_type);
void gpio_set_out_speed(gpio_reg_t *GPIOx, uint8_t pin, GPIO_ospeedr_t out_speed);
void gpio_set_pull(gpio_reg_t *GPIOx, uint8_t pin, GPIO_pull_up_down_t gpio_pull);
GPIO_state_t gpio_read(gpio_reg_t *GPIOx, uint8_t pin);
void gpio_set_alternate_function(gpio_reg_t *GPIOx, uint8_t pin, uint8_t alternate_fnc);
void gpio_toggle(gpio_reg_t *GPIOx, uint8_t pin);

#endif
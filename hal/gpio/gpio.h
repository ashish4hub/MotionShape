#ifndef GPIO_H

#define GPIO_H

#include "../core/stm32f401xx.h"
#include <stdint.h>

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

void gpio_init(gpio_reg_t *GPIOx, uint8_t pin, GPIO_mode_t mode);
void gpio_write(gpio_reg_t *GPIOx, uint8_t pin, GPIO_state_t state);
void gpio_set_out_type(gpio_reg_t *GPIOx, uint8_t pin, GPIO_OutputType_t out_type);
void gpio_set_out_speed(gpio_reg_t *GPIOx, uint8_t pin, GPIO_ospeedr_t out_speed);
void gpio_set_pull(gpio_reg_t *GPIOx, uint8_t pin, GPIO_pull_up_down_t gpio_pull);
GPIO_state_t gpio_read(gpio_reg_t *GPIOx, uint8_t pin);
void gpio_set_alternate_function(gpio_reg_t *GPIOx, uint8_t pin, uint8_t alternate_fnc);
void gpio_toggle(gpio_reg_t *GPIOx, uint8_t pin);

#endif
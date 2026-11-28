# HAL - Hardware Abstraction Layer
This directory contains HAL for STM32F401CCU6 ARM Cortex-M4 Architecture MCU Peripherals.

- MCU: STM32F401CCU6
- Core: ARM Cortex-M4
- System clock: 84MHz
- Flash: 256KB
- SRAM: 64KB

## Directory Structure
```
       hal/
       |
       |---> core/
       |       |---> cortex_m4.h
       |       |---> stm32f401xx.h
       |
       |---> nvic/
       |       |---> nvic.c
       |       |---> nvic.h
       |
       |---> gpio/
       |       |---> gpio.c
       |       |---> gpio.h
       |
       |---> timebase/
       |         |---> timebase.c
       |         |---> timebase.h
       |
       |---> readme.md
```
## Description
| File | Description |
|------|-------------|
| core | Contains core register definitons for ARM Cortex-M4 and STM32F401CCU6|
| nvic | Contains functions for NVIC handling |
| gpio | Conatins HAL/driver for GPIO peripheral|
| timebase | Conatins driver implementation for non-blocking system timebase in milliseconds and delay functionality |

## CORE & NVIC
### `core/`
This directory inside the `hal/` directory conatins:
- Cortex-M4 core register definitions.
- NVIC register structure and memory mapping.
- STM32F401 specific peripheral base addresses.

### `nvic/`
This directory inside the `hal/` directory contains functions for NVIC handling.

## Supported Drivers
### GPIO
`gpio/` contains driver for the GPIO peripheral of STM32F401 MCU.

Features:

- Provides an abstraction layer over the GPIO Peripheral.
- Easy and direct interaction with the hardware.
- Provides functionality for initializing GPIO PINs in required mode [Input/Output].
- Driving PINs High and Low.
- Set PINs for available `Alternate Functions`.
- Configure OUTPUT type and speed.
- Provides functionality for toggling GPIO PINs configured in OUTPUT mode.
- Reading GPIO PINs state [High/Low].

Public APIs:

`void gpio_init(gpio_reg_t *GPIOx, uint8_t pin, GPIO_mode_t mode);`

| Parameters | Type | Description |
|------------|------|-------------|
| `*GPIOA`   | gpio_reg_t | GPIO port name in which the target pin lies.|
| `pin`      | uint8_t | Pin number of the target pin (0 to 15) |
| `mode`     | GPIO_mode_t | Mode in which target pin has to be initialized [GPIO_MODE_INPUT/GPIO_MODE_OUTPUT]|

```c
/* Operation Mode */
typedef enum
{
    GPIO_MODE_INPUT = 0,
    GPIO_MODE_OUTPUT,
    GPIO_MODE_ALTERNATE,
    GPIO_MODE_ANALOG
}GPIO_mode_t;
```
---
`void gpio_write(gpio_reg_t *GPIOx, uint8_t pin, GPIO_state_t state);`

| Parameters | Type | Description |
|------------|------|-------------|
| `*GPIOA`   | gpio_reg_t | GPIO port name in which the target pin lies.|
| `pin`      | uint8_t | Pin number of the target pin (0 to 15) |
| `state`     | GPIO_state_t | Required state of target pin [GPIO_High/GPIO_LOW]|

```c
/* GPIO State */
typedef enum
{
    GPIO_LOW = 0,
    GPIO_HIGH
}GPIO_state_t;
```
---

`void gpio_set_out_type(gpio_reg_t *GPIOx, uint8_t pin, GPIO_OutputType_t out_type);`

| Parameters | Type | Description |
|------------|------|-------------|
| `*GPIOA`   | gpio_reg_t | GPIO port name in which the target pin lies.|
| `pin`      | uint8_t | Pin number of the target pin (0 to 15) |
| `out_type`     | GPIO_OutputType_t | Desired Output type |

```c
/* GPIO Output Type */
typedef enum
{
    GPIO_OTYPE_PUSH_PULL = 0,
    GPIO_OTYPE_OPEN_DRAIN
} GPIO_OutputType_t;
```
---

`void gpio_set_out_speed(gpio_reg_t *GPIOx, uint8_t pin, GPIO_ospeedr_t out_speed);`

| Parameters | Type | Description |
|------------|------|-------------|
| `*GPIOA`   | gpio_reg_t | GPIO port name in which the target pin lies.|
| `pin`      | uint8_t | Pin number of the target pin (0 to 15) |
| `out_speed`     | GPIO_ospeedr_t | Desired Output speed |

```c
/* GPIO Output Speed Register */
typedef enum
{
    GPIO_OUT_SPEED_LOW = 0,
    GPIO_OUT_SPEED_MEDIUM,
    GPIO_OUT_SPEED_HIGH,
    GPIO_OUT_SPEED_VERY_HIGH
}GPIO_ospeedr_t;
```
---

`void gpio_set_pull(gpio_reg_t *GPIOx, uint8_t pin, GPIO_pull_up_down_t gpio_pull);`
| Parameters | Type | Description |
|------------|------|-------------|
| `*GPIOA`   | gpio_reg_t | GPIO port name in which the target pin lies.|
| `pin`      | uint8_t | Pin number of the target pin (0 to 15) |
| `gpio_pull`     | GPIO_pull_up_down_t | Pull-up and Pull-down functionality |
```c
/* GPIO Pull-up Pull-down */
typedef enum
{
    GPIO_NO_PULL = 0,
    GPIO_PULL_UP,
    GPIO_PULL_DOWN,
}GPIO_pull_up_down_t;
```


`GPIO_state_t gpio_read(gpio_reg_t *GPIOx, uint8_t pin);`

| Parameters | Type | Description |
|------------|------|-------------|
| `*GPIOA`   | gpio_reg_t | GPIO port name in which the target pin lies.|
| `pin`      | uint8_t | Pin number of the target pin (0 to 15) |

Returns GPIO_HIGH(1) or GPIO_LOW(0)

---

`void gpio_set_alternate_function(gpio_reg_t *GPIOx, uint8_t pin, uint8_t alternate_fnc);`

| Parameters | Type | Description |
|------------|------|-------------|
| `*GPIOA`   | gpio_reg_t | GPIO port name in which the target pin lies.|
| `pin`      | uint8_t | Pin number of the target pin (0 to 15) |
| `alternate_fnc` | uint8_t | Alternate Function in number according Reference manual |

---

`void gpio_toggle(gpio_reg_t *GPIOx, uint8_t pin);`

| Parameters | Type | Description |
|------------|------|-------------|
| `*GPIOA`   | gpio_reg_t | GPIO port name in which the target pin lies.|
| `pin`      | uint8_t | Pin number of the target pin (0 to 15) |

---
Usage Example:

```c
#include "../hal/gpio/gpio.h"

int main(void)
{
    /* Initialize GPIOA PIN 5 in OUTPUT Mode*/
    gpio_init(GPIOA, 5, GPIO_MODE_OUTPUT);

/* Set output speed as HIGH */
    gpio_set_out_speed(GPIOA, 5, GPIO_OUT_SPEED_HIGH);

    /* Initialize GPIOB PIN 5 in INPUT Mode*/
    gpio_init(GPIOB, 5, GPIO_MODE_INPUT);

    while(1)
    {
        if(gpio_read(GPIOB, 5) == GPIO_HIGH)
        {
            gpio_write(GPIOA, 5, GPIO_HIGH);
        }
        else
        {
            gpio_write(GPIOA, 5, GPIO_LOW);
        }
    }
}
```
### TIMEBASE
`timebase/` driver provides a milliseconds system timebase using `TIM2` peripheral of STM32F401CCU6 MCU, it also provides functionality for creating non-blocking delays.

Features:

- Provides Milliseconds system timebase.
- Non-blocking `TIM2` interrupt based delay.

Public APIs:

`void timebase_init(void);`

Initializes `TIM2` peripheral with fixed hardware configuration for creating a interrupt-updated Milliseconds timebase. Internally the driver maintains a 32-bit counter variable and updates it on every `TIM2` interrupt fire.

`uint32_t timebase_get_ms(void);`

Returns current value stored in the counter variable.

`uint8_t nb_wait_ms(uint32_t *prv_time, uint32_t delay);`

This API provides the non-blocking delay functionality. It automatically updates the reference variable after the delay ends.

| Parameter | Type | Description |
|-----------|------|-------------|
| `*prv_time` | uint32_t * | Pointer to the time reference variable |
| `delay` | uint32_t | Required delay time in milliseconds |

---

Usage Example:

```c
#include <stdint.h>

/* Include timebase.h */
#include "../hal/timebase/timebase.h"

/* Included gpio for demostration */
#include "../hal/gpio/gpio.h"

int main (void)
{
    /* Initialize the driver */
    timebase_init();

    /* Demonstration */
    gpio_init(GPIOA, 5, GPIO_MODE_OUTPUT);

    /* Reference Variable */
    uint32_t wait = timebase_get_ms();   // Upadtes the current time in the reference variable

    while(1)
    {
        /* Creating non-blocking delay using `if` statement */
        if(nb_wait_ms(&wait, 1000))
        {
            gpio_toggle(GPIOA, 5);      // Toggle GPIOA Pin 5 every 1000ms
        }
    }
}
```

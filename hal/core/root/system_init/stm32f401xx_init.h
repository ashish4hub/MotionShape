#ifndef SYSTEM_STM32F4XX_H
#define SYSTEM_STM32F4XX_H

#include <stdint.h>

void system_init(void);

uint32_t system_get_sysclk(void);
uint32_t system_get_hclk(void);
uint32_t system_get_pclk1(void);

#endif
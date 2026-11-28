#ifndef NVIC_H
#define NVIC_H

#include "../core/stm32f401xx.h"

void nvic_enable_irq(IRQn_type IRQn);

#endif
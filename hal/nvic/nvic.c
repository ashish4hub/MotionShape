/* Cortex-M4 NVIC */

#include "../core/cortex_m4.h"
#include "nvic.h"

void nvic_enable_irq(IRQn_type IRQn)
{
    if(IRQn < 0)
    {
        return;
    }
    NVIC->ISER[IRQn / 32U] = (1U << (IRQn % 32U));
}
/* System TIME Base Driver */

/*
* Target MCU = STM32F401
* F_CPU = 84 MHz
*/

/*------------------------ Features -------------------*/
/*
* Uses TIM2 32-bit Timer
* Provides a Milli Seconds System Timebase
* Provides Non-blocking delay functionality
*/


#include "timebase.h"
#include "../core/cortex_m4.h"
#include "../core/stm32f401xx.h"
#include "../nvic/nvic.h"


/* System Tick Counter */
static volatile uint32_t system_tick_ms = 0;

/* Initialize TIM2 for Generating 1 MS Ticks */
void timebase_init(void)
{
    /* Set TIM2 in RCC_APB1RSTR */
    RCC->RCC_APB1RSTR |= (1U << 0);

    /* Clear TIM2 in RCC_APB1RSTR */
    RCC->RCC_APB1RSTR &= ~(1U << 0);

    /* Enable TIM2 in RCC_APB1ENR */
    RCC->RCC_APB1ENR |= (1U << 0);

    /* TIM2_CR1 Register */
    TIM2->CR1 &= ~(1U << 0);
    TIM2->CR1 &= ~(1U << 4);
    TIM2->CR1 &= ~(3U << 5);

    /* TIM2_PSC Register */
    TIM2->PSC = 8399U;                    // 8399 + 1 Division

    /* TIM2_ARR Register */
    TIM2->ARR = 9U;                    // Upadte counter after 10 counts

    /* TIM2_CNT Register */
    TIM2->CNT = 0U;                 // Start count from 0

    /* TIM2_EGR Register */
    TIM2->EGR = (1U << 0);         // Re-initialize the counter and generate an update event

    /* TIM2_SR Register */
    TIM2->SR = ~(1U << 0);           // Clear Update event flag

    /* TIM2_DIER Register */
    TIM2->DIER |= (1U << 0);         // Enable TIM2 Upadte Interrupt

    /* Enable TIM2 Interrupt in NVIC */
    nvic_enable_irq(TIM2_IRQn);

    /* Enable Counter */
    TIM2->CR1 |= (1 << 0U);
}

/* Interrupt Service */
void TIM2_IRQHandler(void)
{
    if(TIM2->SR & (1U << 0))
    {
        TIM2->SR = ~(1U << 0);

        system_tick_ms++;
    }
}

/* Return Current Ticks */
uint32_t timebase_get_ms(void)
{
    return system_tick_ms;
}

/* Create Non-blocking delays and update current time in reference variable */
uint8_t nb_wait_ms(uint32_t *prv_time, uint32_t delay)
{
    uint32_t now = timebase_get_ms();
    if (now - *prv_time >= delay)
    {
        *prv_time = now;
        return 1;
    }
    return 0;
}
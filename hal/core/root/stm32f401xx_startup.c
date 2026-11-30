/* Startup */
/*
* Target MCU: STM32 F401CCU6
* CPU: ARM Cortex-M4 Architecture
* F_CPU: 84 MHz
* Flash: 256Kb
* SRAM: 64Kb
*/

#include <stdint.h>

#include "system_init/stm32f401xx_init.h"

extern uint32_t _estack;                  // Initial
extern uint32_t _sidata;                 // Flash address where Initialized .data values are stored
extern uint32_t _sdata;                 // Starting RAM address of .data
extern uint32_t _edata;                // End RAM address of .data
extern uint32_t _sbss;                // Starting RAM address of .bss
extern uint32_t _ebss;               // End RAM address of .bss

int main(void);

/* Exception and Interrupt Handlers */
void Reset_Handler(void);
void Default_Handler(void);

void NMI_Handler(void)                                                  __attribute__((weak,alias("Default_Handler")));
void HardFault_Handler(void)                                            __attribute__((weak,alias("Default_Handler")));

void MemManage_Handler(void)                                            __attribute__((weak,alias("Default_Handler")));
void BusFault_Handler(void)                                             __attribute__((weak,alias("Default_Handler")));
void UsageFault_Handler(void)                                           __attribute__((weak,alias("Default_Handler")));


void SVC_Handler(void)                                                 __attribute__((weak,alias("Default_Handler")));
void DebugMonitor_Handler(void)                                        __attribute__((weak,alias("Default_Handler")));
void PendSV_Handler(void)                                              __attribute__((weak,alias("Default_Handler")));
void SysTick_Handler(void)                                             __attribute__((weak,alias("Default_Handler")));

void WWDG_IRQHandler(void)                                             __attribute__((weak,alias("Default_Handler")));

void PVD_IRQHandler(void)                                           __attribute__((weak,alias("Default_Handler")));
void TAMP_STAMP_IRQHandler(void)                                           __attribute__((weak,alias("Default_Handler")));
void RTC_WKUP_IRQHandler(void)                                           __attribute__((weak,alias("Default_Handler")));

void FLASH_IRQHandler(void)                                            __attribute__((weak,alias("Default_Handler")));

void RCC_IRQHandler(void)                                              __attribute__((weak,alias("Default_Handler")));

void EXTI0_IRQHandler(void)                                             __attribute__((weak,alias("Default_Handler")));
void EXTI1_IRQHandler(void)                                            __attribute__((weak,alias("Default_Handler")));
void EXTI2_IRQHandler(void)                                             __attribute__((weak,alias("Default_Handler")));
void EXTI3_IRQHandler(void)                                             __attribute__((weak,alias("Default_Handler")));
void EXTI4_IRQHandler(void)                                             __attribute__((weak,alias("Default_Handler")));

void DMA1_STREAM0_IRQHandler(void)                                      __attribute__((weak,alias("Default_Handler")));
void DMA1_STREAM1_IRQHandler(void)                                      __attribute__((weak,alias("Default_Handler")));
void DMA1_STREAM2_IRQHandler(void)                                      __attribute__((weak,alias("Default_Handler")));
void DMA1_STREAM3_IRQHandler(void)                                      __attribute__((weak,alias("Default_Handler")));
void DMA1_STREAM4_IRQHandler(void)                                      __attribute__((weak,alias("Default_Handler")));
void DMA1_STREAM5_IRQHandler(void)                                      __attribute__((weak,alias("Default_Handler")));
void DMA1_STREAM6_IRQHandler(void)                                      __attribute__((weak,alias("Default_Handler")));
void DMA1_STREAM7_IRQHandler(void)                                      __attribute__((weak,alias("Default_Handler")));

void ADC_IRQHandler(void)                                               __attribute__((weak,alias("Default_Handler")));

void EXTI9_5_IRQHandler(void)                                            __attribute__((weak,alias("Default_Handler")));

void TIM1_BRK_TIM9_IRQHandler(void)                                     __attribute__((weak,alias("Default_Handler")));
void TIM1_UP_TIM10_IRQHandler(void)                                     __attribute__((weak,alias("Default_Handler")));
void TIM1_TRG_COM_TIM11_IRQHandler(void)                                __attribute__((weak,alias("Default_Handler")));

void TIM1_CC_IRQHandler(void)                                           __attribute__((weak,alias("Default_Handler")));
void TIM2_IRQHandler(void)                                              __attribute__((weak,alias("Default_Handler")));
void TIM3_IRQHandler(void)                                             __attribute__((weak,alias("Default_Handler")));
void TIM4_IRQHandler(void)                                             __attribute__((weak,alias("Default_Handler")));
void TIM5_IRQHandler(void)                                             __attribute__((weak,alias("Default_Handler")));

void I2C1_EV_IRQHandler(void)                                          __attribute__((weak,alias("Default_Handler")));
void I2C1_ER_IRQHandler(void)                                          __attribute__((weak,alias("Default_Handler")));
void I2C2_EV_IRQHandler(void)                                          __attribute__((weak,alias("Default_Handler")));
void I2C2_ER_IRQHandler(void)                                          __attribute__((weak,alias("Default_Handler")));
void I2C3_EV_IRQHandler(void)                                          __attribute__((weak,alias("Default_Handler")));
void I2C3_ER_IRQHandler(void)                                          __attribute__((weak,alias("Default_Handler")));

void SPI1_IRQHandler(void)                                             __attribute__((weak,alias("Default_Handler")));
void SPI2_IRQHandler(void)                                             __attribute__((weak,alias("Default_Handler")));
void SPI3_IRQHandler(void)                                             __attribute__((weak,alias("Default_Handler")));
void SPI4_IRQHandler(void)                                             __attribute__((weak,alias("Default_Handler")));

void USART1_IRQHandler(void)                                           __attribute__((weak,alias("Default_Handler")));
void USART2_IRQHandler(void)                                           __attribute__((weak,alias("Default_Handler")));
void USART6_IRQHandler(void)                                           __attribute__((weak,alias("Default_Handler")));

void EXTI15_10_IRQHandler(void)                                        __attribute__((weak,alias("Default_Handler")));
void EXTI17_RTC_ALRM_IRQHandler(void)                                  __attribute__((weak,alias("Default_Handler")));
void EXTI18_OTG_FS_WKUP_IRQHandler(void)                               __attribute__((weak,alias("Default_Handler")));

void SDIO_IRQHandler(void)                                             __attribute__((weak,alias("Default_Handler")));

void DMA2_STREAM0_IRQHanlder(void)                                     __attribute__((weak,alias("Default_Handler")));
void DMA2_STREAM1_IRQHanlder(void)                                     __attribute__((weak,alias("Default_Handler")));
void DMA2_STREAM2_IRQHanlder(void)                                     __attribute__((weak,alias("Default_Handler")));
void DMA2_STREAM3_IRQHanlder(void)                                     __attribute__((weak,alias("Default_Handler")));
void DMA2_STREAM4_IRQHanlder(void)                                     __attribute__((weak,alias("Default_Handler")));
void DMA2_STREAM5_IRQHanlder(void)                                     __attribute__((weak,alias("Default_Handler")));
void DMA2_STREAM6_IRQHanlder(void)                                     __attribute__((weak,alias("Default_Handler")));
void DMA2_STREAM7_IRQHanlder(void)                                     __attribute__((weak,alias("Default_Handler")));

void OTG_FS_IRQHandler(void)                                           __attribute__((weak,alias("Default_Handler")));

void FPU_IRQHandler(void)                                              __attribute__((weak,alias("Default_Handler")));


const uintptr_t vector_table[] __attribute__((section(".isr_vector"), used, aligned(256))) =
{
    (uintptr_t)&_estack,
    (uintptr_t)Reset_Handler,
    (uintptr_t)NMI_Handler,
    (uintptr_t)HardFault_Handler,
    
    (uintptr_t)MemManage_Handler,
    (uintptr_t)BusFault_Handler,
    (uintptr_t)UsageFault_Handler,

    0,0,0,0,
    
    (uintptr_t)SVC_Handler,
    (uintptr_t)DebugMonitor_Handler,

    0,

    (uintptr_t)PendSV_Handler,
    (uintptr_t)SysTick_Handler,

    /*--------- External Interrupts ---------*/
    (uintptr_t)WWDG_IRQHandler,
    (uintptr_t)PVD_IRQHandler,
    (uintptr_t)TAMP_STAMP_IRQHandler,
    (uintptr_t)RTC_WKUP_IRQHandler,
    (uintptr_t)FLASH_IRQHandler,
    (uintptr_t)RCC_IRQHandler,
    (uintptr_t)EXTI0_IRQHandler,
    (uintptr_t)EXTI1_IRQHandler,
    (uintptr_t)EXTI2_IRQHandler,
    (uintptr_t)EXTI3_IRQHandler,
    (uintptr_t)EXTI4_IRQHandler,

    (uintptr_t)DMA1_STREAM0_IRQHandler,
    (uintptr_t)DMA1_STREAM1_IRQHandler,
    (uintptr_t)DMA1_STREAM2_IRQHandler,
    (uintptr_t)DMA1_STREAM3_IRQHandler,
    (uintptr_t)DMA1_STREAM4_IRQHandler,
    (uintptr_t)DMA1_STREAM5_IRQHandler,
    (uintptr_t)DMA1_STREAM6_IRQHandler,

    (uintptr_t)ADC_IRQHandler,

    0,0,0,0,

    (uintptr_t)EXTI9_5_IRQHandler,
    (uintptr_t)TIM1_BRK_TIM9_IRQHandler,
    (uintptr_t)TIM1_UP_TIM10_IRQHandler,
    (uintptr_t)TIM1_TRG_COM_TIM11_IRQHandler,
    (uintptr_t)TIM1_CC_IRQHandler,
    (uintptr_t)TIM2_IRQHandler,
    (uintptr_t)TIM3_IRQHandler,
    (uintptr_t)TIM4_IRQHandler,

    (uintptr_t)I2C1_EV_IRQHandler,
    (uintptr_t)I2C1_ER_IRQHandler,
    (uintptr_t)I2C2_EV_IRQHandler,
    (uintptr_t)I2C2_ER_IRQHandler,

    (uintptr_t)SPI1_IRQHandler,
    (uintptr_t)SPI2_IRQHandler,

    (uintptr_t)USART1_IRQHandler,
    (uintptr_t)USART2_IRQHandler,

    0,

    (uintptr_t)EXTI15_10_IRQHandler,
    (uintptr_t)EXTI17_RTC_ALRM_IRQHandler,
    (uintptr_t)EXTI18_OTG_FS_WKUP_IRQHandler,

    0,0,0,0,

    (uintptr_t)DMA1_STREAM7_IRQHandler,

    0,

    (uintptr_t)SDIO_IRQHandler,

    (uintptr_t)TIM5_IRQHandler,

    (uintptr_t)SPI3_IRQHandler,

    0,0,0,0,

    (uintptr_t)DMA2_STREAM0_IRQHanlder,
    (uintptr_t)DMA2_STREAM1_IRQHanlder,
    (uintptr_t)DMA2_STREAM2_IRQHanlder,
    (uintptr_t)DMA2_STREAM3_IRQHanlder,
    (uintptr_t)DMA2_STREAM4_IRQHanlder,

    0,0,0,0,0,0,

    (uintptr_t)OTG_FS_IRQHandler,

    (uintptr_t)DMA2_STREAM5_IRQHanlder,
    (uintptr_t)DMA2_STREAM6_IRQHanlder,
    (uintptr_t)DMA2_STREAM7_IRQHanlder,

    (uintptr_t)USART6_IRQHandler,

    (uintptr_t)I2C3_EV_IRQHandler,
    (uintptr_t)I2C3_ER_IRQHandler,

    0,0,0,0,0,0,0,

    (uintptr_t)FPU_IRQHandler,

    0,0,

    (uintptr_t)SPI4_IRQHandler

};

/* Deafult Handler */
void Default_Handler(void)
{
    while (1) {}
}

/* Reset Handler */
void Reset_Handler(void)
{

    uint32_t *Flash_src, *Ram_dst;

    /* Copy .data from FLASH to RAM */
    Flash_src = &_sidata;
    Ram_dst = &_sdata;

    while (Ram_dst < &_edata)
    {
        *Ram_dst++ = *Flash_src++;
    }

    /* Zero .bss */

    uint32_t *bss;
    bss = &_sbss;

    while (bss < &_ebss)
    {
        *bss++ = 0;
    }

    /* Initialize System clock, Flash and Voltage scaling */
    system_init();

    /* Jump to main after initializing the global variables and enter a infinite loop */
    main();

    while(1) {}
}
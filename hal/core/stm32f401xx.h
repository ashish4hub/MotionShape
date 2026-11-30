#ifndef STM32F401XX_H

#define STM32F401XX_H

#include <stdint.h>

/*======================================== Peripherals Base Addresses ======================================*/

/*------------ GPIO Base Address -------*/
#define GPIOA_BASE 0x40020000UL
#define GPIOB_BASE 0x40020400UL
#define GPIOC_BASE 0x40020800UL
#define GPIOD_BASE 0x40020C00UL
#define GPIOE_BASE 0x40021000UL
#define GPIOH_BASE 0x40021C00UL

/*---------- TIM Base Address ----------*/
#define TIM2_BASE 0x40000000UL

/*---------- RCC Base Register -------*/
#define RCC_BASE 0x40023800UL

/*--------- USART Base Address ---------*/
#define USART2_BASE 0x40004400UL

/*------- FLASH Base Address-----------*/
#define FLASH_BASE 0x40023C00UL

/*----------- PWR Base Address ----------*/
#define PWR_BASE 0x40007000UL

/*=================================== Peripheral Registers Structure ========================================*/

/* RCC Register */
typedef struct
{
    volatile uint32_t RCC_CR;
    volatile uint32_t RCC_PLLCFGR;
    volatile uint32_t RCC_CFGR;
    volatile uint32_t RCC_CIR;
    volatile uint32_t RCC_AHB1RSTR;
    volatile uint32_t RCC_AHB2RSTR;

    uint32_t reserved_0[2];

    volatile uint32_t RCC_APB1RSTR;
    volatile uint32_t RCC_APB2RSTR;

    uint32_t reserved_1[2];

    volatile uint32_t RCC_AHB1ENR;
    volatile uint32_t RCC_AHB2ENR;

    uint32_t reserved_2[2];

    volatile uint32_t RCC_APB1ENR;
    volatile uint32_t RCC_APB2ENR;

    uint32_t reserved_3[2];

    volatile uint32_t RCC_AHB1LPENR;
    volatile uint32_t RCC_AHB2LPENR;

    uint32_t reserved_4[2];

    volatile uint32_t RCC_APB1LPENR;
    volatile uint32_t RCC_APB2LPENR;

    uint32_t reserved_5[2];

    volatile uint32_t RCC_BDCR;
    volatile uint32_t RCC_CSR;

    uint32_t reserved_6[2];

    volatile uint32_t RCC_SSCGR;
    volatile uint32_t RCC_PLLI2SCFGR;

    uint32_t reserved_7[1];

    volatile uint32_t RCC_DCKCFGR;
}rcc_reg_t;

/* GPIO Register */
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

/* TIM Register */
typedef struct
{
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t SMCR;
    volatile uint32_t DIER;
    volatile uint32_t SR;
    volatile uint32_t EGR;
    volatile uint32_t CCMR1;
    volatile uint32_t CCMR2;
    volatile uint32_t CCER;
    volatile uint32_t CNT;
    volatile uint32_t PSC;
    volatile uint32_t ARR;
}tim2_reg_t;

/* USART Register */
typedef struct
{
    volatile uint32_t SR;
    volatile uint32_t DR;
    volatile uint32_t BRR;
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t CR3;
    volatile uint32_t GTPR;
}usart_reg_t;

/* FLASH Register */
typedef struct
{
    volatile uint32_t FLASH_ACR;
    volatile uint32_t FLASH_KEYR;
    volatile uint32_t FLASH_OPTKEYR;
    volatile uint32_t FLASH_SR;
    volatile uint32_t FLASH_CR;
    volatile uint32_t FLASH_OPTCR;
}flash_reg_t;

/* PWR Register */
typedef struct
{
    volatile uint32_t PWR_CR;
    volatile uint32_t PWR_CSR;
}pwr_reg_t;


/*=============================================== Register Memory Map ================================================*/

/* GPIO Register Memory Map */
#define GPIOA ((gpio_reg_t *)GPIOA_BASE)
#define GPIOB ((gpio_reg_t *)GPIOB_BASE)
#define GPIOC ((gpio_reg_t *)GPIOC_BASE)
#define GPIOD ((gpio_reg_t *)GPIOD_BASE)
#define GPIOE ((gpio_reg_t *)GPIOE_BASE)
#define GPIOH ((gpio_reg_t *)GPIOH_BASE)

/* TIM2 Register Memory Map */
#define TIM2 ((tim2_reg_t *)TIM2_BASE)

/* RCC Register Memory Map */
#define RCC ((rcc_reg_t *)RCC_BASE)

/* USART2 Register Memory Map */
#define USART2 ((usart_reg_t *)USART2_BASE)

/* FLASH Register Memory Map */
#define FLASH ((flash_reg_t *)FLASH_BASE)

/* PWR Register Memory Map */
#define PWR ((pwr_reg_t *)PWR_BASE)


/*================================================== IRQ Numbers ====================================================*/

typedef enum
{
    /* Cortex-M4 Processor Exceptions */
    NonMaskablInt_IRQn = -14,
    MemoryManagement_IRQn = -12,
    BusFault_IRQn = -11,
    UsageFault_IRQn = -10,
    SVCall_IRQn = -5,
    Debug_Monitor_IRQn = -4,
    PendSV_IRQn = -2,
    SysTick_IRQn = -1,

    /* STM32F401XC External Interrupts */
    WWDG_IRQn = 0,
    PVD_IRQn = 1,
    TAMP_STAMP_IRQn = 2,
    RTC_WKUP_IRQn = 3,
    FLASH_IRQn = 4,
    RCC_IRQn = 5,
    EXTI0_IRQn = 6,
    EXTI1_IRQn = 7,
    EXTI2_IRQn = 8,
    EXTI3_IRQn = 9,
    EXTI4_IRQn = 10,

    DMA1_Stream0_IRQn = 11,
    DMA1_Stream1_IRQn = 12,
    DMA1_Stream2_IRQn = 13,
    DMA1_Stream3_IRQn = 14,
    DMA1_Stream4_IRQn = 15,
    DMA1_Stream5_IRQn = 16,
    DMA1_Stream6_IRQn = 17,

    ADC_IRQn = 18,

    TIM1_BRK_TIM9_IRQn = 24,
    TIM1_UP_TIM10_IRQn = 25,
    TIM1_TRG_COM_TIM11_IRQn = 26,
    TIM1_CC_IRQn = 27,

    TIM2_IRQn = 28,
    TIM3_IRQn = 29,
    TIM4_IRQn = 30,

    I2C1_EV_IRQn = 31,
    I2C_ER_IRQn = 32,
    I2C2_EV_IRQn = 33,
    I2C2_ER_IRQn = 34,

    SPI1_IRQn = 35,
    SPI2_IRQn = 36,

    USART1_IRQn = 37,
    USART2_IRQn = 38,

    EXTI15_10_IRQn = 40,
    RTC_Alarm_IRQn = 41,
    OTG_FS_WKUP_IRQn = 42,

    DMA1_Stream7_IRQn = 47,

    SDIO_IRQn = 49,
    TIM5_IRQn = 50,
    SPI3_IRQn = 51,

    DMA2_Stream0_IRQn = 56,
    DMA2_Stream1_IRQn = 57,
    DMA2_Stream2_IRQn = 58,
    DMA2_Stream3_IRQn = 59,
    DMA2_Stream4_IRQn = 60,

    OTG_FS_IRQn = 67,

    DMA2_Stream5_IRQn = 68,
    DMA2_Stream6_IRQn = 69,
    DMA2_Stream7_IRQn = 70,

    USART6_IRQn = 71,

    I2C3_EV_IRQn = 72,
    I2C3_ER_IRQn = 73,

    FPU_IRQn = 81,
    SPI4_IRQn = 84

}IRQn_type;


#endif
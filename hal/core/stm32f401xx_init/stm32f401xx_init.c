/*============== System Intialization ===============*/

/*
* Target MCU: STM32F401CCU6
* Frequency: 84 MHz
* Core: ARM Cortex-M4
*/

/*
* Set-up HSI
* Enable PWR Pripheral Clock
* Selects SCALE2 Mode Volateg Scaling
* Configures FLASH and sets Latency to 2-Wait states
* Selects PLL as System clock
*/


#include "stm32f401xx_init.h"
#include "../stm32f401xx.h"

#define HSI 16000000UL

/* System Initialization */
void system_init(void)
{
    /* Turn On HSI */
    RCC->RCC_CR |= (1U << 0);

    while ((RCC->RCC_CR & (1U << 1)) == 0U)
    {
        /* Wait until HSI is ready */
    }

    /* Enable PWR Peripheral Clock */
    RCC->RCC_APB1ENR |= (1U << 28);

    /* Configure Volatge Scaling: SCALE 2 Mode */
    PWR->PWR_CR = (PWR->PWR_CR & ~(3U << 14)) | (2U << 14);

    while ((PWR->PWR_CSR & (1U << 14)) == 0U)
    {
        /* Wait until voltage scaling is ready */
    }

    FLASH->FLASH_ACR |= (1U << 10)
                     |  (1U << 9)
                     |  (1U << 8);

    /* Configure FALSH Latency 2 wait States */
    FLASH->FLASH_ACR = (FLASH->FLASH_ACR & ~(7U << 0)) | (2U << 0);

    /* PLL Off */
    RCC->RCC_CR &= ~(1U << 24);

    while ((RCC->RCC_CR & (1U << 25)) != 0)
    {
        /* Wait until PLL is ready */
    }
    

    RCC->RCC_PLLCFGR = (16U << 0)
                     | (336U << 6)
                     | (1U << 16)
                     | (0U << 22)
                     | (7U << 24);

    RCC->RCC_CR |= (1U << 24);

    while ((RCC->RCC_CR & (1U << 25)) == 0)
    {
        /* Wait until PLL is ready */
    }
    
    RCC->RCC_CFGR = (RCC->RCC_CFGR & ~(0xFU << 4)) | (0U << 4);
    RCC->RCC_CFGR = (RCC->RCC_CFGR & ~(0x7U << 10)) | (0x4U << 10);
    RCC->RCC_CFGR = (RCC->RCC_CFGR & ~(0x7U << 13)) | (0x0U << 13);
    RCC->RCC_CFGR = (RCC->RCC_CFGR & ~(3U << 0)) | (2U << 0);

    while ((RCC->RCC_CFGR & (3U << 2)) != (2U << 2))
    {
        /* Wait until PLL is selected as System Clock */
    }

}

/* System Clock */
uint32_t system_get_sysclk(void)
{
    uint32_t sysclck_value = 0;

    uint64_t temp_sysclk_value = 0;

    /* PLL Clock Source */
    uint32_t pllsrc = (RCC->RCC_PLLCFGR >> 22U) & 1U;

    /* PLLM Division Factor */
    uint32_t pllm = (RCC->RCC_PLLCFGR >> 0U) & 63U;

    /* Multiplication Factor for VCO: PLLN */
    uint32_t plln = (RCC->RCC_PLLCFGR >> 6) & 511U;

    /* PLL Clock Division Factor: PLLP */
    uint32_t pllp = (RCC->RCC_PLLCFGR >> 16) & 3U;

    /* System Clock Switch */
    uint32_t sysclk_source = (RCC->RCC_CFGR >> 2U) & 3U;

    /* HSI Selected as SYstem Clock */
    if(sysclk_source == 0U)
    {
        /* Return HSI value */
        return HSI;
    }

    /* HSE Seleted as system clock */
    else if(sysclk_source == 1U)
    {
        /* Return 0 */
        return 0;
    }

    /* PLL Selected as System Clock */
    else if(sysclk_source == 2U)
    {
        /* HSI System Clock Source */
        if(pllsrc == 0U)
        {
            /* Prevent division by 0 */
            if (pllm == 0U)
            {
                return 0;
            }
            temp_sysclk_value = ((uint64_t)HSI * plln) / pllm;
        }

        /* Current Architecture supports HSI only */
        else if(pllsrc != 0U)
        {
            return 0;
        }

        /* Calculations */
        if(pllp == 0U)
        {
            sysclck_value = (temp_sysclk_value / 2);
            return sysclck_value;
        }
        else if(pllp == 1U)
        {
            sysclck_value = (temp_sysclk_value / 4);
            return sysclck_value;
        }
        else if(pllp == 2U)
        {
            sysclck_value = (temp_sysclk_value / 6);
            return sysclck_value;
        }
        else if(pllp == 3U)
        {
            sysclck_value = (temp_sysclk_value / 8);
            return sysclck_value;
        }
    }
    else 
    {
        return 0;
    }
}

/* HCLK Clock */
uint32_t system_get_hclk(void)
{
    /* HPRE */
    uint32_t hpre = (RCC->RCC_CFGR >> 4U) & 15U;
    
    /* System Clock Frequency */
    uint32_t sysclk = system_get_sysclk();

    /* Decode AHB Prescaler */
    uint16_t ahb_div_factor = 0;

    if(hpre <= 7U)
    {
        ahb_div_factor = 1;
    }
    else if(hpre == 8U)
    {
        ahb_div_factor = 2;
    }
    else if(hpre == 9U)
    {
        ahb_div_factor = 4;
    }
    else if(hpre == 10U)
    {
        ahb_div_factor = 8;
    }
    else if(hpre == 11U)
    {
        ahb_div_factor = 16;
    }
    else if(hpre == 12U)
    {
        ahb_div_factor = 64;
    }
    else if(hpre == 13U)
    {
        ahb_div_factor = 128;
    }
    else if(hpre == 14U)
    {
        ahb_div_factor = 256;
    }
    else if (hpre == 15U)
    {
        ahb_div_factor = 512;
    }

    /* Calculate HCLK using SYSCLK and AHB Prescaler */
    uint32_t hclk = sysclk / ahb_div_factor;

    return hclk;
}

/* PCLK1 Clock */
uint32_t system_get_pclk1(void)
{
    /* PPRE1 */
    uint32_t ppre1 = (RCC->RCC_CFGR >> 10U) & 7U;

    /* HCLK for PCLK1 Calculation */
    uint32_t hclk = system_get_hclk();

    /* Decode APB1 Prescaler */
    uint32_t apb1_div_factor = 0;

    if(ppre1 <= 3)
    {
        apb1_div_factor = 1;
    }
    else if (ppre1 == 4U)
    {
        apb1_div_factor = 2;
    }
    else if(ppre1 == 5U)
    {
        apb1_div_factor = 4;
    }
    else if(ppre1 == 6U)
    {
        apb1_div_factor = 8;
    }
    else if(ppre1 == 7U)
    {
        apb1_div_factor = 16;
    }

    /* Calculate PCLK1 using HCLK and APB1 Prescaler */
    uint32_t pclk1 = hclk / apb1_div_factor;

    return pclk1;
}
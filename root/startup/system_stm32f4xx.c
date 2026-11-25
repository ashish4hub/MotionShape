#include <stdint.h>

#include "system_stm32f4xx.h"

/* RCC Base Address */
#define RCC_BASE 0x40023800UL

/* RCC Register Address */
#define RCC_CR (*(volatile uint32_t*)(RCC_BASE + 0x00U))
#define RCC_PLLCFGR (*(volatile uint32_t*)(RCC_BASE + 0x04U))
#define RCC_CFGR (*(volatile uint32_t*)(RCC_BASE + 0x08U))
#define RCC_AHB1ENR (*(volatile uint32_t*)(RCC_BASE + 0x30U))
#define RCC_APB1ENR (*(volatile uint32_t*)(RCC_BASE + 0x40U))

/* RCC_CR Register Bits */
#define RCC_CR_HSION_POS 0U
#define RCC_CR_HSIRDY_POS 1U

#define RCC_CR_PLLON_POS 24U
#define RCC_CR_PLLRDY_POS 25U

/* RCC_CR Bit Masks */
#define RCC_CR_HSION (1U << RCC_CR_HSION_POS)
#define RCC_CR_HSIRDY (1U << RCC_CR_HSIRDY_POS)
#define RCC_CR_PLLON (1U << RCC_CR_PLLON_POS)
#define RCC_CR_PLLRDY (1U << RCC_CR_PLLRDY_POS)

/* RCC_PLLCFGR Bits */
#define RCC_PLLCFGR_PLLM_POS 0U
#define RCC_PLLCFGR_PLLN_POS 6U
#define RCC_PLLCFGR_PLLP_POS 16U
#define RCC_PLLCFGR_PLLSRC_POS 22U
#define RCC_PLLCFGR_PLLQ_POS 24U

/* RCC_PLLCFGR Bit Mask */
#define RCC_PLLCFGR_PLLM (16U << RCC_PLLCFGR_PLLM_POS)
#define RCC_PLLCFGR_PLLN (336U << RCC_PLLCFGR_PLLN_POS)
#define RCC_PLLCFGR_PLLP (1U << RCC_PLLCFGR_PLLP_POS)
#define RCC_PLLCFGR_PLLSRC (0U << RCC_PLLCFGR_PLLSRC_POS)
#define RCC_PLLCFGR_PLLQ (7U << RCC_PLLCFGR_PLLQ_POS)

/* RCC_CFGR Bits */
#define RCC_CFGR_SW_POS 0U
#define RCC_CFGR_SWS_POS 2U
#define RCC_CFGR_HPRE_POS 4U
#define RCC_CFGR_PPRE1_POS 10U
#define RCC_CFGR_PPRE2_POS 13U

/* RCC_CFGR Bit Mask */
#define RCC_CFGR_SW (0x2U << RCC_CFGR_SW_POS)
#define RCC_CFGR_SW_MASK (0X3U << RCC_CFGR_SW_POS)

#define RCC_CFGR_HPRE (0x0U << RCC_CFGR_HPRE_POS)
#define RCC_CFGR_HPRE_MASK (0x7U << RCC_CFGR_HPRE_POS)

#define RCC_CFGR_PPRE1 (0x4U << RCC_CFGR_PPRE1_POS)
#define RCC_CFGR_PPRE1_MASK (0X7U << RCC_CFGR_PPRE1_POS)

#define RCC_CFGR_PPRE2 (0x0U << RCC_CFGR_PPRE2_POS)
#define RCC_CFGR_PPRE2_MASK (0X7U << RCC_CFGR_PPRE2_POS)

#define RCC_CFGR_SWS (0x2U << RCC_CFGR_SWS_POS)

/* RCC_APB1ENR Bits */
#define RCC_APB1ENR_PWREN_POS 28U

/* RCC_APB1ENR Bit Mask */
#define RCC_APB1ENR_PWREN (1U << RCC_APB1ENR_PWREN_POS)

/* Flash Base Address */
#define FLASH_BASE 0x40023C00UL

/* Flash Reister Address */
#define FLASH_ACR (*(volatile uint32_t*)(FLASH_BASE + 0x00U))

/* FLASH_ACR Bits */
#define FLASH_ACR_DCEN_POS 10U
#define FLASH_ACR_ICEN_POS 9U
#define FLASH_ACR_PRFTEN_POS 8U
#define FLASH_ACR_LATENCY_POS 0U

/* FLASH_ACR Bit Mask */
#define FLASH_ACR_DCEN (1U << FLASH_ACR_DCEN_POS)
#define FLASH_ACR_ICEN (1U << FLASH_ACR_ICEN_POS)
#define FLASH_ACR_PRFTEN (1U << FLASH_ACR_PRFTEN_POS)
#define FLASH_ACR_LATENCY_MASK (0xFU << FLASH_ACR_LATENCY_POS)
#define FLASH_ACR_LATENCY (2U << FLASH_ACR_LATENCY_POS)

/* PWR Base Address */
#define PWR_BASE 0X40007000UL

/* PWR_CR Register Address */
#define PWR_CR (*(volatile uint32_t*)(PWR_BASE + 0x00U))

/* PWR_CR Bits */
#define PWR_CR_VOS_POS 14U

/* PWR_CR Bit Mask */
#define PWR_CR_VOS (0x3U << PWR_CR_VOS_POS)
#define PWR_CR_VOS_SCALE2 (0x2U << PWR_CR_VOS_POS)

/* PWR_CSR Register Address */
#define PWR_CSR (*(volatile uint32_t*)(PWR_BASE + 0x04U))

/* PWR_CSR Bits */
#define PWR_CSR_VOSRDY_POS 14U

/* PWR_CSR Bit Mask */
#define PWR_CSR_VOSRDY (1U << PWR_CSR_VOSRDY_POS)

void system_init(void)
{
    /* Turn On HSI */
    RCC_CR |= RCC_CR_HSION;

    while ((RCC_CR & RCC_CR_HSIRDY) == 0U)
    {
        /* Wait until HSI is ready */
    }

    /* Enable PWR Peripheral Clock */
    RCC_APB1ENR |= RCC_APB1ENR_PWREN;

    /* Configure Volatge Scaling */
    PWR_CR = (PWR_CR & ~PWR_CR_VOS) | PWR_CR_VOS_SCALE2;

    while (!((PWR_CSR & PWR_CSR_VOSRDY) == 0x4000U))
    {
        /* Wait until voltage scaling is ready */
    }

    FLASH_ACR |= FLASH_ACR_DCEN | 
                 FLASH_ACR_ICEN |
                 FLASH_ACR_PRFTEN;

    FLASH_ACR = (FLASH_ACR & ~FLASH_ACR_LATENCY_MASK) | FLASH_ACR_LATENCY;

    RCC_CR &= ~RCC_CR_PLLON;

    while ((RCC_CR & RCC_CR_PLLRDY) != 0)
    {
        /* Wait until PLL is not ready */
    }
    

    RCC_PLLCFGR = RCC_PLLCFGR_PLLM |
                  RCC_PLLCFGR_PLLN |
                  RCC_PLLCFGR_PLLP |
                  RCC_PLLCFGR_PLLSRC |
                  RCC_PLLCFGR_PLLQ;

    RCC_CR |= RCC_CR_PLLON;

    while ((RCC_CR & RCC_CR_PLLRDY) == 0)
    {
        /* Wait until PLL is ready */
    }
    
    RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_HPRE_MASK) | RCC_CFGR_HPRE;
    RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_PPRE1_MASK) | RCC_CFGR_PPRE1;
    RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_PPRE2_MASK) | RCC_CFGR_PPRE2;
    RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_SW_MASK) | RCC_CFGR_SW;

    while ((RCC_CFGR & RCC_CFGR_SWS) != (0x2U << RCC_CFGR_SWS_POS))
    {
        /* Wait until PLL is selected as System Clock */
    }

}

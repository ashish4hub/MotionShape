/* ARM CORTEX-M4 REGISTER DEFINITIONS */
#ifndef CORE_CM4_H

#define CORE_CM4_H

#include <stdint.h>

/* NVIC Base Address */
#define NVIC_BASE 0xE000E100UL

/* NVIC Register Structure */
typedef struct
{
    volatile uint32_t ISER[8];                      // 0x00 - 0x01C
    uint32_t reserved_0[24];                       // 0x020 - 0x07C

    volatile uint32_t ICER[8];                    // 0x080 - 0x09C
    uint32_t reserved_1[24];                     // 0x0A0

    volatile uint32_t ISPR[8];                  // 0x100
    uint32_t reserved_2[24];                   // 0x120

    volatile uint32_t ICPR[8];               // 0x180
    uint32_t reserved_3[24];                // 0x1A0

    volatile uint32_t IABR[8];             // 0x200
    uint32_t reserved_4[56];              // 0x220

    volatile uint32_t IP[240];          // 0x300
}nvic_reg_t;

/* Register Structure Mapping with NVIC */
#define NVIC ((nvic_reg_t *)NVIC_BASE)

#endif

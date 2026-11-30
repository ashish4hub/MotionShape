/*=================================== LINKER SCRIPT ======================================*/
/*
* MCU = STM32F401CCU6
* Flash = 256KB
* SRAM = 64KB
*/

/*Entry Point*/
ENTRY(Reset_Handler)


/*---------------------------- Physical Memory Regions -------------------------*/
MEMORY 
{
    FLASH (rx) : ORIGIN = 0x8000000, LENGTH = 256K
    RAM (rwx) : ORIGIN = 0x20000000, LENGTH = 64k
}

/* Initial stck pointer: Top of SRAM */

_estack = ORIGIN(RAM) + LENGTH(RAM);

/* Minimum Heap and Stack reservation */

_Min_Heap_Size = 0x200;
_Min_Stack_Size = 0x400;


/*----------------------------------- Memory Layout ----------------------------------*/

SECTIONS
{
    /* Interrupt vector table */
    .isr_vector : ALIGN(256)
    {
        __isr_vector_start = .;

        KEEP(*(.isr_vector))

        __isr_vector_end = .;
    } > FLASH

    /* Program code and read only data */
    .text :
    {
        . = ALIGN(4);

        *(.text)
        *(.text*)

        *(.rodata)
        *(.rodata*)

        *(.glue_7)
        *(.glue_7t)
        *(.v4_bx)

        *(.init)
        *(.fini)

        . = ALIGN(4);
        _etext = .;
    } > FLASH

    /* ARM exception unwinding metadata */
    .ARM.extab :
    {
        *(.ARM.extab*)
    } > FLASH

    .ARM.exidx :
    {
        __exidx_start = .;
        *(.ARM.exidx*)
        __exidx_end = .;
    } > FLASH

    /* Runtime initialization array */
    .preinit_array :
    {
        PROVIDE_HIDDEN(__preinit_array_start = .);

        KEEP(*(.preinit_array))
        KEEP(*(.preinit_array.*))

        PROVIDE_HIDDEN(__preinit_array_end = .);
    } > FLASH

    .init_array :
    {
        PROVIDE_HIDDEN(__init_array_start = .);
        
        KEEP(*(SORT(.init_array.*)))
        KEEP(*(.init_array*))
        
        PROVIDE_HIDDEN(__init_array_end = .);
    } > FLASH

    .fini_array :
    {
        PROVIDE_HIDDEN(__fini_array_start = .);

        KEEP(*(SORT(.fini_array.*)))
        KEEP(*(.fini_array*))

        PROVIDE_HIDDEN(__fini_array_end = .);
    } >  FLASH

    /* Initialized variables
    Runtime address = RAM
    Load address = FLASH
    */

    .data :
    {
        . = ALIGN(4);

        _sdata = .;

        *(.data)
        *(.data*)

        . = ALIGN(4);
        _edata = .;
    } > RAM AT> FLASH

    /* Flash load address of .data */
    _sidata = LOADADDR(.data);

    /* Uninitialized data */
    .bss (NOLOAD) :
    {
        . = ALIGN(4);

        _sbss = .;

        *(.bss)
        *(.bss*)
        *(COMMON)

        . = ALIGN(4);
        _ebss = .;
    } > RAM

    /* Variables excluded from startup initialization */
    .noinit (NOLOAD) :
    {
        . = ALIGN(4);

        *(.noinit)
        *(.noinit.*)

        . = ALIGN(4);
    } > RAM

    /* -----------------------------------------------------------------
    * Minimum Heap and Stack boundaries
    --------------------------------------------------------------------*/
    . = ALIGN(8);

    _end = .;
    end = .;

    __HeapBase = _end;
    __StackTop = _estack;
    __StackLimit = _estack - _Min_Stack_Size;
    __HeapLimit = __StackLimit;

    /*----------------------------------------------------------------------
    * Link time validation
    ------------------------------------------------------------------------*/

    ASSERT(SIZEOF(.isr_vector) == 404, "Error: Interrupt vector table must have 101 entries")
    ASSERT(ADDR(.isr_vector) == ORIGIN(FLASH), "Error: Vector table not at Flash origin")
    ASSERT((ADDR(.isr_vector) & 0xFF) == 0, "Error: Vector table is not 256-byte aligned")
    ASSERT(SIZEOF(.data) % 4 == 0, "Error: .data is not word aligned")
    ASSERT(_end + _Min_Heap_Size <= __HeapLimit, "Error: Insufficient SRAM for heap and stack")
}
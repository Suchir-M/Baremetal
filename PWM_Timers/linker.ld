ENTRY(Reset_Handler)

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 512K
    RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 144K
}

/* The stack starts at the top of RAM and grows downward. */
_estack = ORIGIN(RAM) + LENGTH(RAM);

SECTIONS
{
    /* Place the vector table at the beginning of flash. */
    .isr_vector :
    {
        KEEP(*(.isr_vector))
    } > FLASH

    /* Program instructions and read-only constants. */
    .text :
    {
        *(.text*)
        *(.rodata*)
        . = ALIGN(4);
    } > FLASH

    .ARM.extab :
    {
        *(.ARM.extab*)
    } > FLASH

    .ARM.exidx :
    {
        *(.ARM.exidx*)
    } > FLASH

    /*
     * Initialized variables live in RAM.
     * Their initial values are stored in flash.
     */
    .data :
    {
        . = ALIGN(4);
        _sdata = .;

        *(.data*)

        . = ALIGN(4);
        _edata = .;
    } > RAM AT > FLASH

    _sidata = LOADADDR(.data);

    /* Variables that startup code must initialize to zero. */
    .bss (NOLOAD) :
    {
        . = ALIGN(4);
        _sbss = .;

        *(.bss*)
        *(COMMON)

        . = ALIGN(4);
        _ebss = .;
    } > RAM

    /* Leave at least 1 KiB available for the stack. */
    ASSERT(_ebss <= _estack - 1024, "Insufficient stack space")
}
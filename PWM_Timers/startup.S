.syntax unified
.cpu cortex-m0plus
.thumb

/* Addresses the processor reads when it starts. */
.section .isr_vector, "a", %progbits
.balign 256
.global vector_table

vector_table:
    .word _estack          /* Initial stack pointer */
    .word Reset_Handler    /* First function to execute */
    .word Default_Handler  /* NMI */
    .word Default_Handler  /* HardFault */

    .rept 7
    .word 0                /* Reserved */
    .endr

    .word Default_Handler  /* SVCall */
    .word 0
    .word 0
    .word Default_Handler  /* PendSV */
    .word Default_Handler  /* SysTick */

    .rept 32
    .word Default_Handler  /* External interrupts */
    .endr


.section .text.Reset_Handler, "ax", %progbits
.global Reset_Handler
.type Reset_Handler, %function
.thumb_func

Reset_Handler:
    /* Copy initialized variables from flash to RAM. */
    ldr r0, =_sidata
    ldr r1, =_sdata
    ldr r2, =_edata

copy_data:
    cmp r1, r2
    bcs clear_bss_start

    ldr r3, [r0]
    str r3, [r1]
    adds r0, #4
    adds r1, #4
    b copy_data

clear_bss_start:
    /* Set uninitialized global/static variables to zero. */
    ldr r1, =_sbss
    ldr r2, =_ebss
    movs r3, #0

clear_bss:
    cmp r1, r2
    bcs start_main

    str r3, [r1]
    adds r1, #4
    b clear_bss

start_main:
    bl main

stop:
    b stop

.size Reset_Handler, .-Reset_Handler


/* Stop here if an unexpected interrupt occurs. */
.section .text.Default_Handler, "ax", %progbits
.global Default_Handler
.type Default_Handler, %function
.thumb_func

Default_Handler:
    b .

.size Default_Handler, .-Default_Handler
.syntax unified
    .cpu cortex-m3
    .thumb

    .global PendSV_Handler
    .extern CurrentPt
    .extern NextPt

    .section .text
    .type PendSV_Handler, %function
PendSV_Handler:
    CPSID   I                   /* Disable interrupts */
    PUSH    {R4-R11}            /* Save R4-R11 */
    
    LDR     R0, =CurrentPt      /* Get pointer to CurrentPt pointer */
    LDR     R1, [R0]            /* R1 = CurrentPt */
    STR     SP, [R1]            /* Save SP into TCB */
    
    LDR     R1, =NextPt         
    LDR     R2, [R1]            /* R2 = NextPt */
    STR     R2, [R0]            /* CurrentPt = NextPt */
    
    LDR     SP, [R2]            /* SP = NextPt->sp */
    POP     {R4-R11}            /* Restore R4-R11 */
    CPSIE   I                   /* Enable interrupts */
    BX      LR                  /* Return and hardware pops remaining regs */

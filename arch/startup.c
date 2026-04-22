#include <stdint.h>

extern uint32_t _estack; // Defined in linker script
extern uint32_t _sdata, _edata, _la_data;
extern uint32_t _sbss, _ebss;

extern void main(void);
extern void SysTick_Handler(void);
extern void PendSV_Handler(void);

void Reset_Handler(void) {
    // Copy .data section to RAM
    uint32_t *src = &_la_data;
    uint32_t *dest = &_sdata;
    while(dest < &_edata) {
        *dest++ = *src++;
    }

    // Zero fill .bss section
    dest = &_sbss;
    while(dest < &_ebss) {
        *dest++ = 0;
    }

    // Branch to main
    main();
    while(1);
}

void Default_Handler(void) { while(1); }

// The Interrupt Vector Table
__attribute__((section(".isr_vector")))
void (* const g_pfnVectors[])(void) = {
    (void (*)(void))(&_estack), // Initial Stack Pointer
    Reset_Handler,              // Reset Handler
    Default_Handler,            // NMI
    Default_Handler,            // Hard Fault
    0, 0, 0, 0, 0, 0, 0,        // Reserved
    Default_Handler,            // SVC
    Default_Handler,            // Debug Mon
    0,                          // Reserved
    PendSV_Handler,             // PendSV
    SysTick_Handler             // SysTick
};

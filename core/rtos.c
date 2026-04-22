#include "rtos.h"

// Cortex-M Core Registers for SysTick and PendSV
#define NVIC_INT_CTRL_R     (*((volatile uint32_t *)0xE000ED04))
#define NVIC_PENDSVSET      0x10000000
#define SYSTICK_CTRL_R      (*((volatile uint32_t *)0xE000E010))
#define SYSTICK_RELOAD_R    (*((volatile uint32_t *)0xE000E014))
#define SYSTICK_CURRENT_R   (*((volatile uint32_t *)0xE000E018))
#define SYSPRI3_R           (*((volatile uint32_t *)0xE000ED20)) // PendSV/SysTick Priority

TCB_t TCBs[MAX_THREADS];
uint32_t Stacks[MAX_THREADS][STACK_SIZE];
TCB_t *CurrentPt;  
TCB_t *NextPt;     

uint8_t NumThreads = 0;

void OS_Init(void) {
    NumThreads = 0;
    // Set PendSV to lowest priority (0xFF) so it doesn't preempt other interrupts
    SYSPRI3_R = (SYSPRI3_R & 0x00FFFFFF) | 0xFF000000;
}

static void OS_InitStack(uint8_t i, void (*task)(void)) {
    TCBs[i].sp = &Stacks[i][STACK_SIZE - 16]; 
    Stacks[i][STACK_SIZE - 1] = 0x01000000;       // xPSR (Thumb bit set)
    Stacks[i][STACK_SIZE - 2] = (uint32_t)(task); // PC
    Stacks[i][STACK_SIZE - 3] = 0x14141414;       // LR
    // R12, R3, R2, R1, R0 initialized to 0 implicitly
}

uint8_t OS_AddThread(void (*task)(void), uint8_t priority) {
    if (NumThreads >= MAX_THREADS) return 0;
    TCBs[NumThreads].priority = priority;
    TCBs[NumThreads].state = 0; 
    OS_InitStack(NumThreads, task);
    NumThreads++;
    return 1;
}

void OS_Launch(void) {
    if(NumThreads == 0) return;
    
    // Configure SysTick Timer
    SYSTICK_RELOAD_R = (SYSTEM_CLOCK_HZ / SYSTICK_HZ) - 1;
    SYSTICK_CURRENT_R = 0;
    SYSTICK_CTRL_R = 0x07; // Enable, Core Clock, Interrupt Enable
    
    CurrentPt = &TCBs[0]; // Start with thread 0
    
    // Trigger initial PendSV to load first thread context
    NVIC_INT_CTRL_R = NVIC_PENDSVSET;
    
    // Enable interrupts
    __asm volatile ("CPSIE I");
    
    while(1); // Should never return
}

void OS_Sleep(uint32_t sleep_ticks) {
    __asm volatile ("CPSID I"); // Critical section
    CurrentPt->sleep_ticks = sleep_ticks;
    CurrentPt->state = 2; // Sleep state
    NVIC_INT_CTRL_R = NVIC_PENDSVSET; // Yield CPU immediately
    __asm volatile ("CPSIE I");
}

void SysTick_Handler(void) {
    uint8_t i;
    uint8_t highest_priority = 255;
    uint8_t best_thread = 0;

    for(i=0; i < NumThreads; i++){
        if(TCBs[i].state == 2){
            TCBs[i].sleep_ticks--;
            if(TCBs[i].sleep_ticks == 0) TCBs[i].state = 0; 
        }
    }

    for(i=0; i < NumThreads; i++){
        if(TCBs[i].state == 0 && TCBs[i].priority < highest_priority){
            highest_priority = TCBs[i].priority;
            best_thread = i;
        }
    }
    
    NextPt = &TCBs[best_thread];
    if(CurrentPt != NextPt) {
        NVIC_INT_CTRL_R = NVIC_PENDSVSET;
    }
}

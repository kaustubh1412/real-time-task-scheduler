#include "../core/rtos.h"

// Simulated tasks. In hardware, these would toggle GPIOs or read sensors.
volatile uint32_t Task1_Count = 0;
volatile uint32_t Task2_Count = 0;

void Task1(void) {
    while(1) {
        Task1_Count++;
        OS_Sleep(10); // Sleep for 10 ticks
    }
}

void Task2(void) {
    while(1) {
        Task2_Count++;
        // Continuous running task, will be preempted by SysTick
    }
}

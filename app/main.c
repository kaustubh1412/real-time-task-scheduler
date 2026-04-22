#include "../core/rtos.h"

extern void Task1(void);
extern void Task2(void);
extern void UART_Init(void);

void main(void) {
    // Initialize Hardware
    UART_Init();
    
    // Initialize OS Kernel
    OS_Init();
    
    // Add tasks to scheduler
    OS_AddThread(Task1, 1); // High priority
    OS_AddThread(Task2, 2); // Low priority
    
    // Hand control over to the RTOS
    OS_Launch();
    
    while(1); // Unreachable
}

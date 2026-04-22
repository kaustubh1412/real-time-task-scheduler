#ifndef RTOS_H
#define RTOS_H

#include <stdint.h>
#include "os_config.h"

// Thread Control Block (TCB)
typedef struct {
    uint32_t *sp;           // Stack pointer (MUST be the first element for Assembly access)
    uint8_t priority;       // Thread priority (0 is highest)
    uint8_t state;          // 0: Ready, 1: Blocked, 2: Sleeping
    uint32_t sleep_ticks;   // Ticks remaining if sleeping
} TCB_t;

// Kernel API
void OS_Init(void);
uint8_t OS_AddThread(void (*task)(void), uint8_t priority);
void OS_Launch(void);
void OS_Sleep(uint32_t sleep_ticks);

#endif // RTOS_H

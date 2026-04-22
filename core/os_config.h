#ifndef OS_CONFIG_H
#define OS_CONFIG_H

// System Configuration
#define SYSTEM_CLOCK_HZ  16000000U // Assuming 16MHz clock
#define SYSTICK_HZ       1000U     // 1ms tick rate

// Kernel Configuration
#define MAX_THREADS      4
#define STACK_SIZE       256       // 256 32-bit words per thread

#endif // OS_CONFIG_H

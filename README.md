# ARM Cortex-M Baremetal RTOS Microkernel

A custom, preemptive Real-Time Operating System (RTOS) microkernel built entirely from scratch in C and GNU ARM Assembly. 

This project demonstrates deep hardware-software co-design principles by implementing hardware-level context switching, priority-based thread scheduling, and deterministic execution on ARM Cortex-M microcontrollers without relying on external libraries or HALs.

## Core Features
* **Preemptive Priority Scheduler:** Deterministic task switching based on thread priority and sleep states.
* **Hardware Context Switching:** Utilizes the ARM `PendSV` exception with naked assembly handlers for zero-overhead context saving/restoring of CPU registers (R0-R11, SP, LR, PC, xPSR).
* **System Tick Management:** Uses the ARM `SysTick` timer to drive the scheduler at a configurable 1ms tick rate.
* **Baremetal Initialization:** Custom linker script (`.ld`) and startup code to initialize the `.data` and `.bss` segments and configure the Interrupt Vector Table.
* **Thread Safety:** Isolated thread control blocks (TCBs) and individual thread stacks.

## Architecture & Directory Structure
```text
arm-rtos-microkernel/
├── core/                   # Architecture-independent kernel logic
│   ├── rtos.c              # Scheduler, SysTick handler, TCB management
│   ├── rtos.h              # Kernel API
│   └── os_config.h         # System tick and memory configuration
├── arch/                   # ARM Cortex-M specific implementation
│   ├── context_switch.s    # Naked Assembly PendSV context switcher
│   ├── startup.c           # Vector table and memory initialization
│   └── linker.ld           # Memory map (ROM/RAM allocation)
├── app/                    # User space
│   └── main.c              # Application entry and thread spin-up
├── build/                  # Compiled binaries (.elf, .bin)
└── Makefile                # Cross-compilation directives

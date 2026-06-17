# Module 3.05: Interrupts & ISRs

## C# Bridge

In C#, events use delegates and the `event` keyword:

```csharp
button.Click += OnButtonClick;
```

In C, interrupts are **raw hardware events** — the CPU stops executing the current code and jumps directly to a function pointer in the vector table. There is no delegate, no event loop, no `Invoke`.

C# threading is preemptive (OS scheduler). Interrupts are also preemptive, but:
- No OS involved
- No locks (use critical sections: disable interrupts)
- ISRs must be extremely fast (microseconds)
- No heap allocation in ISRs

## Theory

### Interrupt Vector Table

An array of function pointers at a fixed address in flash:

```c
typedef void (*isr_func)(void);

__attribute__((section(".vectors")))
const isr_func vector_table[] = {
    (isr_func)&_estack,  // 0: Initial stack pointer
    _start,               // 1: Reset handler
    NMI_Handler,          // 2: Non-maskable interrupt
    HardFault_Handler,    // 3: Hard fault
    0, 0, 0,             // Reserved
    SVCall_Handler,       // 11: Supervisor call
    0, 0,
    PendSV_Handler,       // 14: PendSV
    SysTick_Handler,      // 15: SysTick
    // External interrupts follow
    TIMER_IRQHandler,     // 16: Timer
    UART_IRQHandler,      // 17: UART
};
```

### ISR Attributes

```c
// GCC/ARM:
__attribute__((interrupt)) void TIMER_IRQHandler(void) {
    // Clear interrupt flag
    // Handle event
}
```

### Critical Sections

When an ISR shares data with the main loop, access must be atomic:

```c
// Save and restore interrupt state
uint32_t save = __get_PRIMASK();
__disable_irq();
// Access shared data
shared_counter++;
__set_PRIMASK(save);
```

### Interrupt Nesting

Higher-priority interrupts can preempt lower-priority ones:

```
main loop        <- lowest priority
  |-- UART ISR   <- medium priority
  |   |-- TIMER ISR  <- highest priority (nested)
  |   |-- (return)
  |-- (return)
```

### Latency

Interrupt latency = time from hardware asserting the IRQ to the first instruction of the ISR. Factors:
- CPU cycles to complete current instruction
- Stacking (pushing registers)
- Determining vector address
- Higher-priority ISR running

## Exercises

1. **Simulate NVIC with two interrupt sources** — TIMER and UART.
2. **Implement TIMER ISR** — Increment a tick counter, set a flag.
3. **Implement UART ISR** — Read received byte into a ring buffer.
4. **Implement nesting simulation** — Allow TIMER to preempt UART.
5. **Measure worst-case latency** — Track max cycles between trigger and ISR start.

# Module 3.03: Volatile & Memory-Mapped I/O

## C# Bridge

C# `volatile` keyword has **different semantics** from C `volatile`:

| Feature | C `volatile` | C# `volatile` |
|---------|-------------|---------------|
| Prevents optimizing away reads | Yes | No |
| Prevents instruction reordering | No | Yes (acquire/release) |
| Hardware register access | Yes | No (use `Volatile.Read`) |
| Thread synchronization | No | Partial |

In C, `volatile` tells the compiler: "this value can change at any time, outside this thread of execution." This includes:
- Memory-mapped hardware registers
- Variables modified by interrupt service routines
- Variables modified by DMA
- Shared memory in signal handlers

## Theory

### Memory-Mapped I/O (MMIO)

Hardware peripherals expose control/status/data registers at specific memory addresses. The CPU reads and writes these addresses just like RAM, but side effects occur on the peripheral.

Example: UART at base address `0x40001000`:

| Offset | Register | Purpose |
|--------|----------|---------|
| 0x00   | DR       | Data register (TX/RX) |
| 0x04   | SR       | Status register |
| 0x08   | CR       | Control register |

### Struct Overlay

Map registers using a struct pointer at a fixed address:

```c
typedef volatile struct {
    uint32_t dr;  // 0x00
    uint32_t sr;  // 0x04
    uint32_t cr;  // 0x08
} uart_regs;

#define UART_BASE ((uart_regs *)0x40001000)

// Usage:
UART_BASE->dr = 'A';           // transmit byte
uint32_t status = UART_BASE->sr;  // read status
```

The `volatile` keyword on the struct is critical: without it, the compiler may optimize away repeated reads of status flags.

### Read-Modify-Write

To change a single bit in a register without affecting others:

```c
// Set bit 3 (enable TX)
UART_BASE->cr |= (1 << 3);

// Clear bit 3
UART_BASE->cr &= ~(1 << 3);

// Set multiple bits
UART_BASE->cr |= (1 << 3) | (1 << 4);

// Read a multi-bit field
uint32_t baud = (UART_BASE->cr >> 8) & 0xFF;
```

### Bitfields vs Manual Masking

C bitfields are **not portable** across compilers (bit ordering, padding):

```c
// Non-portable:
struct {
    uint32_t enable : 1;
    uint32_t mode   : 2;
    uint32_t baud   : 8;
} reg;
```

Always prefer manual masking and shifting for hardware access.

## Exercises

1. **Define UART register map** — Create a `volatile` struct with DR (data), SR (status), CR (control) registers.
2. **Implement `uart_init()`** — Set baud rate divisor and enable TX/RX using bit masks.
3. **Implement `uart_putchar()`** — Poll TX_READY bit, then write byte.
4. **Implement `uart_getchar()`** — Poll RX_READY bit, then read byte.
5. **Implement `uart_puts()`** — Send a null-terminated string.

# Module 3.04: Linker Scripts & Startup Code

## C# Bridge

A C# program starts in `Main()` (or `Top-level statements`). The CLR handles:
- Loading the executable
- Setting up the GC heap
- JIT compiling IL to machine code
- Calling `Main()`

In bare-metal C, **none of this exists**. You are responsible for:
1. Writing the vector table (including initial stack pointer)
2. Writing `_start` — the true entry point
3. Setting up `.data` (copy from flash to RAM)
4. Zeroing `.bss`
5. Calling `main()`

## Theory

### ELF Sections

| Section | Contents | Storage |
|---------|----------|---------|
| `.text` | Executable code | Flash (read-only) |
| `.rodata` | Constant data (`const`, string literals) | Flash |
| `.data` | Initialized global/static variables | Flash (initial value) + RAM (runtime) |
| `.bss` | Zero-initialized global/static variables | RAM only |
| `.stack` | Call stack | RAM |
| `.heap` | Dynamic allocation (optional) | RAM |

### Memory Layout

Typical ARM Cortex-M memory map:

```
0x08000000  +----------------+  <- Flash base
            |   .text        |
            |   .rodata      |
            |   .data (init) |
0x080FFFFF  +----------------+  <- Flash end

0x20000000  +----------------+  <- RAM base
            |   .data (rw)   |
            |   .bss         |
            |   .stack       |
0x2001FFFF  +----------------+  <- RAM end
```

### Linker Script (`link.ld`)

The linker script tells the linker:
- What memory is available (`MEMORY` command)
- How to arrange sections (`SECTIONS` command)
- Where symbols like `_start`, `_estack` are placed

### Startup Code

The minimal startup sequence:

1. Stack pointer is loaded from the first word of the vector table (by hardware on reset)
2. Reset handler (`_start`) is called
3. Copy `.data` initial values from flash to RAM
4. Zero `.bss`
5. Call `main()`

```c
extern uint32_t _sdata, _edata, _sidata;
extern uint32_t _sbss, _ebss;

void _start(void) {
    // Copy .data
    for (uint32_t *src = &_sidata, *dst = &_sdata; dst < &_edata;)
        *dst++ = *src++;
    // Zero .bss
    for (uint32_t *dst = &_sbss; dst < &_ebss;)
        *dst++ = 0;
    main();
    while (1);
}
```

## Exercises

1. **Complete the linker script** — Define `MEMORY` regions for flash and RAM. Place `.text`, `.rodata`, `.data`, `.bss`. Export `_sdata`, `_edata`, `_sidata`, `_sbss`, `_ebss` symbols.
2. **Implement `_start`** — Copy `.data` from flash to RAM. Zero `.bss`. Call `main()`.
3. **Create a vector table** — Place `_estack` and `_start` at the correct locations.
4. **Verify BSS is zero** — Use a global variable initialized to 0 and confirm its value.

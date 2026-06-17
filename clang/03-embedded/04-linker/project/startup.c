// TODO: Implement minimal startup

// These symbols are defined by the linker script
extern unsigned int _sdata;   // start of .data in RAM
extern unsigned int _edata;   // end of .data in RAM
extern unsigned int _sidata;  // start of .data in flash (initial values)
extern unsigned int _sbss;    // start of .bss
extern unsigned int _ebss;    // end of .bss

void main(void);

void _start(void)
{
    // TODO: Copy .data from flash (_sidata) to RAM (_sdata .. _edata)

    // TODO: Zero .bss (_sbss .. _ebss)

    // Call main
    main();

    // Infinite loop (should never return)
    while (1) { }
}

// TODO: Define the vector table
// __attribute__((section(".vectors")))
// const void *vectors[] = { &_estack, _start };

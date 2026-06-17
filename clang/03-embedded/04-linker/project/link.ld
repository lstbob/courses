/* TODO: Complete this linker script */

/* TODO: Define MEMORY regions
   flash : ORIGIN = 0x08000000, LENGTH = 1M
   ram   : ORIGIN = 0x20000000, LENGTH = 128K
*/

/* TODO: Define stack end symbol
   _estack = ORIGIN(ram) + LENGTH(ram);
*/

SECTIONS
{
    /* TODO: Place .text section in flash */
    /* .text : { ... } > flash */

    /* TODO: Place .rodata section in flash */

    /* TODO: Place .data section (load in flash, run in ram) */
    /* .data : AT(_sidata) { _sdata = .; ... _edata = .; } > ram */

    /* TODO: Place .bss section in ram */
    /* .bss : { _sbss = .; ... _ebss = .; } > ram */
}

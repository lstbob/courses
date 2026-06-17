MEMORY
{
    flash (rx)  : ORIGIN = 0x08000000, LENGTH = 1M
    ram   (rwx) : ORIGIN = 0x20000000, LENGTH = 128K
}

_estack = ORIGIN(ram) + LENGTH(ram);

SECTIONS
{
    .vectors : {
        LONG(_estack);
        LONG(_start | 1);
    } > flash

    .text : {
        *(.text)
        *(.text*)
    } > flash

    .rodata : {
        *(.rodata)
        *(.rodata*)
    } > flash

    _sidata = .;

    .data : AT(_sidata) {
        _sdata = .;
        *(.data)
        *(.data*)
        _edata = .;
    } > ram

    .bss : {
        _sbss = .;
        *(.bss)
        *(.bss*)
        *(COMMON)
        _ebss = .;
    } > ram
}

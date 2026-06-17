#include "uart.h"

// TODO: Define the uart_regs struct type here (or in header)

void uart_init(uint32_t base_addr, uint8_t baud_div)
{
    // TODO: Cast base_addr to uart_regs* pointer
    // Set baud rate divisor in CR register
    // Enable TX and RX
    (void)base_addr; (void)baud_div;
}

void uart_putchar(uint32_t base_addr, char c)
{
    // TODO: Cast to uart_regs* pointer
    // Poll until TX_READY bit is set
    // Write character to DR
    // Busy-wait for TX complete
    (void)base_addr; (void)c;
}

char uart_getchar(uint32_t base_addr)
{
    // TODO: Cast to uart_regs* pointer
    // Poll until RX_READY bit is set
    // Read and return character from DR
    (void)base_addr;
    return 0;
}

void uart_puts(uint32_t base_addr, const char *str)
{
    // TODO: Loop, calling uart_putchar for each char
    // until null terminator
    (void)base_addr; (void)str;
}

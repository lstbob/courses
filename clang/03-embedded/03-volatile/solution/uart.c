#include "uart.h"

void uart_init(uart_regs *uart, uint8_t baud_div)
{
    uint32_t cr = 0;
    cr |= UART_CR_TX_ENABLE;
    cr |= UART_CR_RX_ENABLE;
    cr |= ((uint32_t)baud_div << UART_CR_BAUD_SHIFT) & UART_CR_BAUD_MASK;
    uart->cr = cr;
}

void uart_putchar(uart_regs *uart, char c)
{
    while (!(uart->sr & UART_SR_TX_READY)) { }
    uart->dr = (uint8_t)c;
}

char uart_getchar(uart_regs *uart)
{
    while (!(uart->sr & UART_SR_RX_READY)) { }
    return (char)(uart->dr & 0xFF);
}

void uart_puts(uart_regs *uart, const char *str)
{
    while (*str)
        uart_putchar(uart, *str++);
}

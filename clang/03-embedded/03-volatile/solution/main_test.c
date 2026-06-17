#include <stdio.h>
#include <inttypes.h>
#include "uart.h"

int main(void)
{
    static uint32_t regs[3];
    uart_regs *uart = (uart_regs *)regs;

    uart_init(uart, 16);
    printf("CR after init: 0x%08" PRIX32 "\n", uart->cr);

    uart->sr |= UART_SR_TX_READY;
    uart_putchar(uart, 'H');
    uart_putchar(uart, 'i');
    printf("\nTX complete\n");

    uart->sr |= UART_SR_RX_READY;
    uart->dr = 'A';
    char c = uart_getchar(uart);
    printf("RX byte: %c\n", c);

    return 0;
}

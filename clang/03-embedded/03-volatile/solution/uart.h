#ifndef UART_H
#define UART_H

#include <stdint.h>

typedef volatile struct {
    uint32_t dr;
    uint32_t sr;
    uint32_t cr;
} uart_regs;

#define UART_SR_TX_READY  (1u << 5)
#define UART_SR_RX_READY  (1u << 6)

#define UART_CR_TX_ENABLE  (1u << 0)
#define UART_CR_RX_ENABLE  (1u << 1)
#define UART_CR_BAUD_SHIFT 8
#define UART_CR_BAUD_MASK  0xFF

void uart_init(uart_regs *uart, uint8_t baud_div);
void uart_putchar(uart_regs *uart, char c);
char uart_getchar(uart_regs *uart);
void uart_puts(uart_regs *uart, const char *str);

#endif

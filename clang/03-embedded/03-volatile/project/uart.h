#ifndef UART_H
#define UART_H

#include <stdint.h>

// TODO: Define UART register offsets
#define UART_DR_OFFSET  0x00
#define UART_SR_OFFSET  0x04
#define UART_CR_OFFSET  0x08

// TODO: Define bit masks
// SR: bit 5 = TX_READY, bit 6 = RX_READY
#define UART_SR_TX_READY  (1 << 5)
#define UART_SR_RX_READY  (1 << 6)

// CR: bit 0 = TX_ENABLE, bit 1 = RX_ENABLE, bits 8..15 = BAUD_DIV
#define UART_CR_TX_ENABLE  (1 << 0)
#define UART_CR_RX_ENABLE  (1 << 1)
#define UART_CR_BAUD_SHIFT 8
#define UART_CR_BAUD_MASK  0xFF

// TODO: Define UART base address as a volatile struct pointer
// typedef volatile struct { ... } uart_regs;
// #define UART_BASE ((uart_regs *)0x40001000)

// UART driver API
void uart_init(uint32_t base_addr, uint8_t baud_div);
void uart_putchar(uint32_t base_addr, char c);
char uart_getchar(uint32_t base_addr);
void uart_puts(uint32_t base_addr, const char *str);

#endif // UART_H

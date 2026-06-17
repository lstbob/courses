#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <setjmp.h>

// ============================================================
// Simulated interrupt controller
// ============================================================

#define NUM_INTERRUPTS 2
#define IRQ_TIMER 0
#define IRQ_UART  1

// Interrupt state
static int irq_pending[NUM_INTERRUPTS];
static int irq_enabled[NUM_INTERRUPTS];
static int interrupts_globally_enabled = 0;
static int current_priority = 0;
static int nesting_depth = 0;

// Priorities (lower number = higher priority)
static const int irq_priority[NUM_INTERRUPTS] = { 0, 1 };

// ISR function type
typedef void (*isr_func)(void);

static isr_func isr_table[NUM_INTERRUPTS];

// Latency tracking
static int max_latency[NUM_INTERRUPTS];
static int trigger_tick[NUM_INTERRUPTS];
static int tick = 0;

// Ring buffer for UART RX (see module 02)
#define RX_BUF_SIZE 16
static uint8_t rx_buf[RX_BUF_SIZE];
static size_t rx_head = 0, rx_tail = 0;

// ============================================================
// simulation helper — called by test harness
// ============================================================

void trigger_interrupt(int irq)
{
    // TODO: Mark interrupt as pending
    // Record trigger tick for latency measurement
    (void)irq;
}

void enable_interrupt(int irq)
{
    // TODO: Set irq_enabled[irq] = 1
    (void)irq;
}

void disable_interrupt(int irq)
{
    // TODO: Set irq_enabled[irq] = 0
    (void)irq;
}

// ============================================================
// The interrupt dispatcher (simulated CPU)
// ============================================================

void process_interrupts(void)
{
    // TODO: While there are pending enabled interrupts:
    //   Find highest priority pending interrupt
    //   Clear its pending flag
    //   Set current_priority
    //   Call the ISR
    //   Restore previous priority
}

// ============================================================
// Register ISR
// ============================================================

void register_isr(int irq, isr_func handler)
{
    if (irq < NUM_INTERRUPTS)
        isr_table[irq] = handler;
}

// ============================================================
// Timer ISR
// ============================================================

static volatile uint32_t system_tick = 0;
static volatile int timer_overflow = 0;

void timer_isr(void)
{
    // TODO: Increment system_tick
    // Set timer_overflow flag occasionally for testing
    // Simulate nesting delay
}

// ============================================================
// UART ISR
// ============================================================

static volatile uint8_t last_rx_byte = 0;
static volatile int uart_rx_ready = 0;

void uart_isr(void)
{
    // TODO: Read byte into rx_buf ring buffer
    // Set uart_rx_ready flag
    // If ring buffer full, set overflow flag
}

// ============================================================
// Test harness
// ============================================================

int main(void)
{
    register_isr(IRQ_TIMER, timer_isr);
    register_isr(IRQ_UART, uart_isr);

    enable_interrupt(IRQ_TIMER);
    enable_interrupt(IRQ_UART);

    // Simulate interrupts
    trigger_interrupt(IRQ_UART);
    process_interrupts();

    trigger_interrupt(IRQ_TIMER);
    trigger_interrupt(IRQ_UART);
    process_interrupts();

    // Print results
    printf("System tick: %lu\n", (unsigned long)system_tick);

    for (int i = 0; i < NUM_INTERRUPTS; i++)
        printf("IRQ %d max latency: %d\n", i, max_latency[i]);

    return 0;
}

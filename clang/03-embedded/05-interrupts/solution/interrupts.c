#include <stdint.h>
#include <stddef.h>
#include <stdio.h>

#define NUM_INTERRUPTS 2
#define IRQ_TIMER 0
#define IRQ_UART  1

static int irq_pending[NUM_INTERRUPTS];
static int irq_enabled[NUM_INTERRUPTS];
static int current_priority = 99;
static int nesting_depth = 0;

static const int irq_priority[NUM_INTERRUPTS] = { 0, 1 };

typedef void (*isr_func)(void);
static isr_func isr_table[NUM_INTERRUPTS];

static int max_latency[NUM_INTERRUPTS];
static int trigger_tick[NUM_INTERRUPTS];
static int tick = 0;

#define RX_BUF_SIZE 16
static uint8_t rx_buf[RX_BUF_SIZE];
static size_t rx_head = 0, rx_tail = 0;

void trigger_interrupt(int irq)
{
    irq_pending[irq] = 1;
    trigger_tick[irq] = tick;
}

void enable_interrupt(int irq)
{
    irq_enabled[irq] = 1;
}

void disable_interrupt(int irq)
{
    irq_enabled[irq] = 0;
}

void process_interrupts(void)
{
    while (1) {
        int highest = -1;
        int highest_prio = 99;

        for (int i = 0; i < NUM_INTERRUPTS; i++) {
            if (irq_pending[i] && irq_enabled[i]) {
                if (irq_priority[i] < highest_prio) {
                    highest_prio = irq_priority[i];
                    highest = i;
                }
            }
        }

        if (highest < 0)
            break;

        if (highest_prio >= current_priority)
            break;

        int latency = tick - trigger_tick[highest];
        if (latency > max_latency[highest])
            max_latency[highest] = latency;

        irq_pending[highest] = 0;
        int prev_prio = current_priority;
        current_priority = highest_prio;
        nesting_depth++;

        if (isr_table[highest])
            isr_table[highest]();

        nesting_depth--;
        current_priority = prev_prio;
    }
}

void register_isr(int irq, isr_func handler)
{
    if (irq < NUM_INTERRUPTS)
        isr_table[irq] = handler;
}

// Timer ISR
static volatile uint32_t system_tick = 0;
static volatile int timer_overflow = 0;

void timer_isr(void)
{
    system_tick++;
    tick++;

    if ((system_tick % 5) == 0)
        timer_overflow = 1;

    if (nesting_depth < 3)
        trigger_interrupt(IRQ_UART);
}

// UART ISR
static volatile uint8_t last_rx_byte = 0;
static volatile int uart_rx_ready = 0;
static volatile int uart_overflow = 0;

void uart_isr(void)
{
    uint8_t simulated_byte = (uint8_t)(tick + 'A');

    size_t next = (rx_tail + 1) % RX_BUF_SIZE;
    if (next != rx_head) {
        rx_buf[rx_tail] = simulated_byte;
        rx_tail = next;
    } else {
        uart_overflow = 1;
    }

    last_rx_byte = simulated_byte;
    uart_rx_ready = 1;
}

int main(void)
{
    register_isr(IRQ_TIMER, timer_isr);
    register_isr(IRQ_UART, uart_isr);
    enable_interrupt(IRQ_TIMER);
    enable_interrupt(IRQ_UART);

    trigger_interrupt(IRQ_UART);
    process_interrupts();

    trigger_interrupt(IRQ_TIMER);
    trigger_interrupt(IRQ_UART);
    process_interrupts();

    printf("System tick: %lu\n", (unsigned long)system_tick);
    for (int i = 0; i < NUM_INTERRUPTS; i++)
        printf("IRQ %d max latency: %d\n", i, max_latency[i]);

    return 0;
}

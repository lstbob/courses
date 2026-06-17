#include "ringbuf.h"

void ringbuf_init(ringbuf_t *rb)
{
    // TODO: set head = tail = 0
}

int ringbuf_push(ringbuf_t *rb, uint8_t byte)
{
    // TODO: check if full
    // calculate next tail: (tail + 1) % RINGBUF_SIZE
    // store byte, advance tail
    // return 0 on success, -1 if full
    (void)rb; (void)byte;
    return -1;
}

int ringbuf_pop(ringbuf_t *rb, uint8_t *byte)
{
    // TODO: check if empty
    // read byte at head
    // advance head
    // return 0 on success, -1 if empty
    (void)rb; (void)byte;
    return -1;
}

size_t ringbuf_count(const ringbuf_t *rb)
{
    // TODO: return number of elements in buffer
    (void)rb;
    return 0;
}

int ringbuf_full(const ringbuf_t *rb)
{
    // TODO: return 1 if (tail + 1) % SIZE == head
    (void)rb;
    return 0;
}

int ringbuf_empty(const ringbuf_t *rb)
{
    // TODO: return 1 if head == tail
    (void)rb;
    return 0;
}

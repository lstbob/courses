#include "ringbuf.h"

void ringbuf_init(ringbuf_t *rb)
{
    rb->head = 0;
    rb->tail = 0;
}

int ringbuf_push(ringbuf_t *rb, uint8_t byte)
{
    size_t next = (rb->tail + 1) % RINGBUF_SIZE;
    if (next == rb->head)
        return -1;
    rb->data[rb->tail] = byte;
    rb->tail = next;
    return 0;
}

int ringbuf_pop(ringbuf_t *rb, uint8_t *byte)
{
    if (rb->head == rb->tail)
        return -1;
    *byte = rb->data[rb->head];
    rb->head = (rb->head + 1) % RINGBUF_SIZE;
    return 0;
}

size_t ringbuf_count(const ringbuf_t *rb)
{
    if (rb->tail >= rb->head)
        return rb->tail - rb->head;
    return RINGBUF_SIZE - (rb->head - rb->tail);
}

int ringbuf_full(const ringbuf_t *rb)
{
    return ((rb->tail + 1) % RINGBUF_SIZE) == rb->head;
}

int ringbuf_empty(const ringbuf_t *rb)
{
    return rb->head == rb->tail;
}

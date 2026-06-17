#ifndef RINGBUF_H
#define RINGBUF_H

#include <stdint.h>
#include <stddef.h>

#define RINGBUF_SIZE 64

typedef struct {
    uint8_t data[RINGBUF_SIZE];
    size_t head;
    size_t tail;
} ringbuf_t;

void ringbuf_init(ringbuf_t *rb);
int ringbuf_push(ringbuf_t *rb, uint8_t byte);
int ringbuf_pop(ringbuf_t *rb, uint8_t *byte);
size_t ringbuf_count(const ringbuf_t *rb);
int ringbuf_full(const ringbuf_t *rb);
int ringbuf_empty(const ringbuf_t *rb);

#endif

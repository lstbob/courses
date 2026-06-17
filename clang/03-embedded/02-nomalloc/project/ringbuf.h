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

// Initialize ring buffer
void ringbuf_init(ringbuf_t *rb);

// Push byte. Returns 0 on success, -1 if full.
int ringbuf_push(ringbuf_t *rb, uint8_t byte);

// Pop byte. Returns 0 on success, -1 if empty.
int ringbuf_pop(ringbuf_t *rb, uint8_t *byte);

// Returns number of elements in buffer
size_t ringbuf_count(const ringbuf_t *rb);

// Returns 1 if full, 0 otherwise
int ringbuf_full(const ringbuf_t *rb);

// Returns 1 if empty, 0 otherwise
int ringbuf_empty(const ringbuf_t *rb);

#endif // RINGBUF_H

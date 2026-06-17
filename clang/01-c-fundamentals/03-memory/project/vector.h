#ifndef VECTOR_H
#define VECTOR_H

#include <stddef.h>

typedef struct {
    int *data;
    size_t size;
    size_t capacity;
} int_vector;

// TODO: Initialize vector with zero capacity
void int_vector_init(int_vector *v);

// TODO: Push value to end of vector, resizing if needed
//       Return 0 on success, -1 on allocation failure
int int_vector_push(int_vector *v, int value);

// TODO: Get value at index (no bounds check for performance)
int int_vector_get(const int_vector *v, size_t index);

// TODO: Set value at index
void int_vector_set(int_vector *v, size_t index, int value);

// TODO: Reserve capacity for at least n elements
//       Return 0 on success, -1 on allocation failure
int int_vector_reserve(int_vector *v, size_t capacity);

// TODO: Free all memory and reset vector
void int_vector_destroy(int_vector *v);

#endif

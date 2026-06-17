#include "vector.h"
#include <stdlib.h>
#include <stdio.h>

// TODO: Set data to NULL, size and capacity to 0
void int_vector_init(int_vector *v)
{
    // TODO
}

// TODO: If size == capacity, realloc to (capacity*2) or 1
//       Place value at v->data[v->size], increment size
//       Return 0 on success, -1 on failure
int int_vector_push(int_vector *v, int value)
{
    // TODO
    return -1;
}

int int_vector_get(const int_vector *v, size_t index)
{
    return v->data[index];
}

void int_vector_set(int_vector *v, size_t index, int value)
{
    v->data[index] = value;
}

// TODO: If capacity < n, realloc to n elements
int int_vector_reserve(int_vector *v, size_t capacity)
{
    // TODO
    return -1;
}

// TODO: Free data, set to NULL, reset size/capacity
void int_vector_destroy(int_vector *v)
{
    // TODO
}

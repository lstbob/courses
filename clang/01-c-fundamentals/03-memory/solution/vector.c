#include "vector.h"
#include <stdlib.h>
#include <stdio.h>

void int_vector_init(int_vector *v)
{
    v->data = NULL;
    v->size = 0;
    v->capacity = 0;
}

int int_vector_push(int_vector *v, int value)
{
    if (v->size == v->capacity) {
        size_t new_cap = v->capacity == 0 ? 1 : v->capacity * 2;
        int *tmp = realloc(v->data, new_cap * sizeof(int));
        if (tmp == NULL) return -1;
        v->data = tmp;
        v->capacity = new_cap;
    }
    v->data[v->size++] = value;
    return 0;
}

int int_vector_get(const int_vector *v, size_t index)
{
    return v->data[index];
}

void int_vector_set(int_vector *v, size_t index, int value)
{
    v->data[index] = value;
}

int int_vector_reserve(int_vector *v, size_t capacity)
{
    if (capacity > v->capacity) {
        int *tmp = realloc(v->data, capacity * sizeof(int));
        if (tmp == NULL) return -1;
        v->data = tmp;
        v->capacity = capacity;
    }
    return 0;
}

void int_vector_destroy(int_vector *v)
{
    free(v->data);
    v->data = NULL;
    v->size = 0;
    v->capacity = 0;
}

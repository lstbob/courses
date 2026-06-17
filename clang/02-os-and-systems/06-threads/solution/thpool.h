#ifndef THPOOL_H
#define THPOOL_H

#include <pthread.h>
#include <stddef.h>

typedef struct thpool_task {
    void (*func)(void *arg);
    void *arg;
} thpool_task;

typedef struct thpool thpool_t;

thpool_t *thpool_create(size_t num_threads);

void thpool_submit(thpool_t *pool, void (*func)(void *), void *arg);

void thpool_destroy(thpool_t *pool);

#endif

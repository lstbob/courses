#include "thpool.h"
#include <stdlib.h>
#include <stdio.h>

#define QUEUE_CAPACITY 1024

struct thpool {
    pthread_t *threads;
    size_t num_threads;

    thpool_task queue[QUEUE_CAPACITY];
    size_t head;
    size_t tail;
    size_t count;

    pthread_mutex_t mutex;
    pthread_cond_t cond;
    volatile int shutdown;
};

static void *worker(void *arg) {
    thpool_t *pool = arg;
    for (;;) {
        pthread_mutex_lock(&pool->mutex);
        while (pool->count == 0 && !pool->shutdown) {
            pthread_cond_wait(&pool->cond, &pool->mutex);
        }
        if (pool->shutdown && pool->count == 0) {
            pthread_mutex_unlock(&pool->mutex);
            return NULL;
        }
        thpool_task task = pool->queue[pool->head];
        pool->head = (pool->head + 1) % QUEUE_CAPACITY;
        pool->count--;
        pthread_mutex_unlock(&pool->mutex);

        task.func(task.arg);
    }
    return NULL;
}

thpool_t *thpool_create(size_t num_threads) {
    thpool_t *pool = malloc(sizeof(*pool));
    if (!pool) return NULL;

    pool->num_threads = num_threads;
    pool->head = 0;
    pool->tail = 0;
    pool->count = 0;
    pool->shutdown = 0;

    pthread_mutex_init(&pool->mutex, NULL);
    pthread_cond_init(&pool->cond, NULL);

    pool->threads = malloc(num_threads * sizeof(pthread_t));
    if (!pool->threads) {
        free(pool);
        return NULL;
    }

    for (size_t i = 0; i < num_threads; i++) {
        pthread_create(&pool->threads[i], NULL, worker, pool);
    }

    return pool;
}

void thpool_submit(thpool_t *pool, void (*func)(void *), void *arg) {
    pthread_mutex_lock(&pool->mutex);
    if (pool->count < QUEUE_CAPACITY) {
        pool->queue[pool->tail] = (thpool_task){func, arg};
        pool->tail = (pool->tail + 1) % QUEUE_CAPACITY;
        pool->count++;
    }
    pthread_cond_signal(&pool->cond);
    pthread_mutex_unlock(&pool->mutex);
}

void thpool_destroy(thpool_t *pool) {
    pthread_mutex_lock(&pool->mutex);
    pool->shutdown = 1;
    pthread_cond_broadcast(&pool->cond);
    pthread_mutex_unlock(&pool->mutex);

    for (size_t i = 0; i < pool->num_threads; i++) {
        pthread_join(pool->threads[i], NULL);
    }

    pthread_mutex_destroy(&pool->mutex);
    pthread_cond_destroy(&pool->cond);
    free(pool->threads);
    free(pool);
}

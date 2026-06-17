#include "thpool.h"
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

static void task_func(void *arg) {
    int id = *(int *)arg;
    printf("Task %d running on thread %lu\n", id, (unsigned long)pthread_self());
    sleep(1);
}

int main(void) {
    thpool_t *pool = thpool_create(4);
    if (!pool) {
        fprintf(stderr, "Failed to create pool\n");
        return 1;
    }

    int ids[10];
    for (int i = 0; i < 10; i++) {
        ids[i] = i;
        thpool_submit(pool, task_func, &ids[i]);
    }

    thpool_destroy(pool);
    printf("All tasks completed.\n");
    return 0;
}

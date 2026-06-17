#include "thpool.h"
#include <stdlib.h>
#include <stdio.h>

// TODO: Define the thpool struct with:
//       - array of pthread_t threads
//       - task queue (array + head + tail + count)
//       - mutex and condition variable
//       - shutdown flag

thpool_t *thpool_create(size_t num_threads) {
    // TODO: Allocate pool struct
    // TODO: Allocate thread array
    // TODO: Initialize mutex and condition variable
    // TODO: Create num_threads worker threads
    // TODO: Each worker loops: lock, wait for task, pop task, unlock, execute
    return NULL;
}

void thpool_submit(thpool_t *pool, void (*func)(void *), void *arg) {
    // TODO: Lock mutex
    // TODO: Add task to queue
    // TODO: Signal one worker
    // TODO: Unlock mutex
}

void thpool_destroy(thpool_t *pool) {
    // TODO: Set shutdown flag
    // TODO: Broadcast to wake all workers
    // TODO: Join all threads
    // TODO: Free all resources
}

#ifndef MEMPOOL_H
#define MEMPOOL_H

#include <stdint.h>
#include <stddef.h>

#define POOL_BLOCK_SIZE 32
#define POOL_COUNT      16

typedef union free_block {
    union free_block *next;
    uint8_t data[POOL_BLOCK_SIZE];
} free_block_t;

typedef struct {
    free_block_t blocks[POOL_COUNT];
    free_block_t *free_list;
} mempool_t;

// Initialize memory pool with fixed-size blocks
void mempool_init(mempool_t *pool);

// Allocate one block. Returns NULL if pool exhausted.
void *mempool_alloc(mempool_t *pool);

// Free a previously allocated block.
void mempool_free(mempool_t *pool, void *ptr);

// Returns number of free blocks remaining
size_t mempool_available(const mempool_t *pool);

#endif // MEMPOOL_H

#include "mempool.h"

void mempool_init(mempool_t *pool)
{
    for (size_t i = 0; i < POOL_COUNT - 1; i++)
        pool->blocks[i].next = &pool->blocks[i + 1];
    pool->blocks[POOL_COUNT - 1].next = NULL;
    pool->free_list = &pool->blocks[0];
}

void *mempool_alloc(mempool_t *pool)
{
    if (!pool->free_list)
        return NULL;
    free_block_t *block = pool->free_list;
    pool->free_list = block->next;
    return block->data;
}

void mempool_free(mempool_t *pool, void *ptr)
{
    if (!ptr) return;
    free_block_t *block = (free_block_t *)ptr;
    block->next = pool->free_list;
    pool->free_list = block;
}

size_t mempool_available(const mempool_t *pool)
{
    size_t count = 0;
    for (free_block_t *fb = pool->free_list; fb; fb = fb->next)
        count++;
    return count;
}

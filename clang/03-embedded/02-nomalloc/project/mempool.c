#include "mempool.h"

void mempool_init(mempool_t *pool)
{
    // TODO: link all blocks into free_list
    // for i in 0..POOL_COUNT-1:
    //   pool->blocks[i].next = &pool->blocks[i+1]
    // pool->blocks[POOL_COUNT-1].next = NULL
    // pool->free_list = &pool->blocks[0]
}

void *mempool_alloc(mempool_t *pool)
{
    // TODO: if free_list is NULL, return NULL
    // pop first free block, advance free_list
    // return pointer to block
    (void)pool;
    return NULL;
}

void mempool_free(mempool_t *pool, void *ptr)
{
    // TODO: push block back to free_list
    // cast ptr to free_block_t*, set next = free_list
    // free_list = block
    (void)pool; (void)ptr;
}

size_t mempool_available(const mempool_t *pool)
{
    // TODO: count free blocks by iterating free_list
    (void)pool;
    return 0;
}

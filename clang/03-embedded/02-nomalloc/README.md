# Module 3.02: No malloc — Static & Pool Allocation

## C# Bridge

In C#, `new` allocates on the managed heap. GC collects garbage. You can't control **when** or **where** memory is allocated.

In embedded C, there is **no heap**. Every allocation is:
- **Static** — allocated at link time, fixed address
- **Automatic** — on the stack (function-local)
- **Pool-based** — served from a pre-allocated fixed-size pool

C# `stackalloc` and `Span<T>` provide stack-allocated buffers, which is the closest analogy. But `stackalloc` cannot persist beyond the function scope.

## Theory

### Static Ring Buffer

A ring buffer (circular buffer) uses a fixed-size array with head (read) and tail (write) pointers:

```c
#define RINGBUF_SIZE 64
static uint8_t buf[RINGBUF_SIZE];
static size_t head = 0;  // next byte to read
static size_t tail = 0;  // next byte to write
```

**Empty:** `head == tail`
**Full:** `(tail + 1) % size == head`

This wastes one slot to distinguish full from empty. An alternative is to track a count.

### Memory Pool Allocator

A memory pool pre-allocates a fixed number of blocks of the same size. Free blocks are linked into a **free list**:

```c
#define POOL_BLOCK_SIZE 32
#define POOL_COUNT      16

static uint8_t pool_mem[POOL_BLOCK_SIZE * POOL_COUNT];

union free_block {
    union free_block *next;
    uint8_t data[POOL_BLOCK_SIZE];
};

static union free_block *free_list = NULL;
```

The "union trick": when a block is free, the first bytes store a pointer to the next free block. When allocated, the whole block is data. No extra memory overhead.

**Allocation:** O(1) — pop from free list.
**Free:** O(1) — push to free list.
**Fragmentation:** Zero — all blocks are the same size.

### Alignment

C11 provides:
- `_Alignas(n)` — force alignment to `n` bytes
- `_Alignof(type)` — query alignment requirement
- `max_align_t` — the most restrictive alignment in the system

```c
#include <stdalign.h>

alignas(16) uint8_t buf[64];  // aligned to 16-byte boundary
size_t a = alignof(uint32_t); // typically 4
```

## Exercises

1. **Implement ring buffer push/pop** — Write `ringbuf_push()` and `ringbuf_pop()` with empty/full detection.
2. **Implement pool_init/pool_alloc/pool_free** — Initialize pool of 16 blocks of 32 bytes. Allocate and free in O(1).
3. **Handle pool exhaustion** — Return NULL when pool is empty.
4. **Stress test** — Allocate all blocks, verify pointers are aligned, free all, verify reuse.

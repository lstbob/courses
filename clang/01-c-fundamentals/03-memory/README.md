# Module 1.03: Heap & Manual Memory

## C# Bridge

In C#, `new List<int>()` allocates on the heap. The GC reclaims it when no references exist. You never `free`. You never leak (unless you hold references). There's `IDisposable` for unmanaged resources, but plain memory is always GC-managed.

C has no GC. Every `malloc` you call must be paired with a `free`. Forget to `free`? That's a memory leak. Call `free` twice? That's a double-free crash. Use memory after freeing? That's a use-after-free bug — undefined behavior.

`List<int>` in C# is a dynamic array backed by the GC heap. In C, you write `int_vector` yourself: `malloc`, `realloc`, `free`, and manual size/capacity tracking.

## Theory

### Stack vs Heap

| Property | Stack | Heap |
|----------|-------|------|
| Allocation | Automatic | Manual (`malloc`) |
| Speed | Fast (single instruction) | Slow (syscall + bookkeeping) |
| Size | ~8 MB typical | Gigabytes (RAM limit) |
| Lifetime | Scope-bound | Until `free()` |
| Fragmentation | None | Possible |

```c
void example(void) {
    int stack_var = 42;       // stack — auto-cleaned
    int *heap_var = malloc(sizeof(int));  // heap — must free
    *heap_var = 42;
    free(heap_var);           // manual cleanup
    // stack_var auto-cleaned here
}
```

### Dynamic Memory Functions

| Function | Description |
|----------|-------------|
| `void *malloc(size_t size)` | Allocates `size` bytes, contents undefined |
| `void *calloc(size_t nmemb, size_t size)` | Allocates zero-initialized memory |
| `void *realloc(void *ptr, size_t size)` | Resizes allocation (may move) |
| `void free(void *ptr)` | Deallocates |

`malloc` returns `void *` — the generic pointer. If allocation fails, it returns `NULL`. Always check:

```c
int *arr = malloc(100 * sizeof(int));
if (arr == NULL) {
    fprintf(stderr, "Out of memory!\n");
    exit(1);
}
```

### `sizeof` Operator

`sizeof` is a compile-time operator (except for VLA's). It returns `size_t`.

```c
sizeof(int)        // 4 (on most platforms)
sizeof(char)       // 1 (always)
sizeof(int *)      // 8 on 64-bit, 4 on 32-bit
```

Common mistake: `sizeof(ptr)` when you meant `sizeof(array)`:

```c
int arr[10];
int *p = arr;
sizeof(arr);  // 40 (10 * 4)
sizeof(p);    // 8 (pointer size, not array size!)
```

### The `int_vector` Pattern

A dynamic array needs three fields:
- `data` — pointer to heap memory
- `size` — number of elements currently stored
- `capacity` — number of elements allocated space

When `size == capacity` on push, double capacity via `realloc`.

### Using Valgrind

Valgrind detects memory leaks and errors:

```bash
gcc -g -Wall -Wextra vector.c -o vector
valgrind --leak-check=full ./vector
```

Output shows unfreed allocations, invalid reads/writes, and use-after-free.

### Common Bugs

1. **Memory leak**: allocated but never freed.
2. **Use-after-free**: accessing memory after `free()`.
3. **Double-free**: calling `free()` twice on the same pointer.
4. **Buffer overflow**: writing past allocated space — corrupts heap metadata.
5. **OOM not checked**: `malloc` returns NULL when out of memory.

## Exercises

### Exercise 1: Implement int_vector

Implement `init`, `push`, `get`, `set`, `resize`, and `destroy` for a dynamic int array. The vector starts with capacity 0 (NULL data). Each push doubles capacity as needed.

### Exercise 2: Test with Valgrind

Write a main that pushes 1000 ints, reads them back, then destroys the vector. Run under Valgrind. Confirm "definitely lost: 0 bytes".

### Exercise 3: Compare with C# `List<int>`

In C#, `List<int>` grows automatically. You don't think about capacity doubling. You don't think about `free`. Compare the mental model: in C#, memory is infinite and free; in C, you count every byte.

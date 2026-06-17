# 2.05 — Shared Memory & mmap

## C# Bridge

In C#, you use `MemoryMappedFile.CreateNew("name", size)` to create shared memory, then `CreateViewAccessor()` to read/write.

In C:
1. `shm_open("name", O_CREAT | O_RDWR, 0644)` — creates a shared memory object (visible as `/dev/shm/name`).
2. `ftruncate(fd, size)` — sets the size of the shared memory.
3. `mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0)` — maps it into the address space.
4. Access via pointer.

No `using` statement for disposal — you must call `munmap()` and `shm_unlink()`.

## Theory

### `mmap()` — Memory-Mapped Files

`mmap()` maps a file (or device) into the process's virtual address space.

```c
void *addr = mmap(NULL, length, prot, flags, fd, offset);
```

| Parameter | Description |
|-----------|-------------|
| `addr` | Hint for where to map (pass `NULL` for kernel choice) |
| `length` | Number of bytes to map (must be page-aligned in practice) |
| `prot` | Protection: `PROT_READ`, `PROT_WRITE`, `PROT_EXEC`, `PROT_NONE` |
| `flags` | `MAP_SHARED` (writes visible to other processes) or `MAP_PRIVATE` (copy-on-write) |
| `fd` | File descriptor of the file or `-1` for anonymous |
| `offset` | Offset into file (must be page-aligned) |

Returns `MAP_FAILED` (cast `(void*)-1`) on error.

### `MAP_SHARED` vs `MAP_PRIVATE`

| Flag | Behavior | Use Case |
|------|----------|----------|
| `MAP_SHARED` | Writes go to the file (or shared memory) | IPC, file I/O |
| `MAP_PRIVATE` | Copy-on-write — writes don't reach file | Loading executables, `fork()` |

### `shm_open()` — POSIX Shared Memory

```c
int fd = shm_open("/myshm", O_CREAT | O_RDWR, 0644);
ftruncate(fd, 4096);
void *map = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
close(fd);  // fd no longer needed after mmap
```

- Name must start with `/`.
- Object lives in `/dev/shm/` (tmpfs).
- Survives until `shm_unlink()` or reboot.

### File-Backed vs Anonymous `mmap`

```c
// File-backed: maps a regular file
int fd = open("file", O_RDWR);
void *map = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);

// Anonymous: no file backing
void *map = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_SHARED, -1, 0);
```

Anonymous with `MAP_SHARED` can be used for IPC between related processes (after `fork`).

### Page Alignment

Memory mapping works at page granularity (typically 4096 bytes).

```c
long pagesize = sysconf(_SC_PAGE_SIZE);
```

The `offset` parameter to `mmap()` must be page-aligned. The `length` is rounded up to page boundary by the kernel.

### Synchronization

With `MAP_SHARED`, multiple processes see the same memory. Synchronize with:
- `atomic_flag` (C11 atomics) for simple flags.
- POSIX semaphores (`sem_t`, `sem_wait`, `sem_post`).
- Mutexes in shared memory (requires `pthread_mutexattr_setpshared`).

## Key Functions

| Function | Header | Description |
|----------|--------|-------------|
| `mmap()` | `sys/mman.h` | Map file/dev to memory |
| `munmap()` | `sys/mman.h` | Unmap memory |
| `shm_open()` | `sys/mman.h` | Open/create shared memory |
| `shm_unlink()` | `sys/mman.h` | Remove shared memory |
| `ftruncate()` | `unistd.h` | Set file size |
| `sysconf()` | `unistd.h` | Get system config |

## Project: Producer-Consumer

**Files**: `project/producer.c`, `project/consumer.c`

Two separate programs communicating through a shared memory segment.

**producer.c**:
1. Create shared memory with `shm_open`.
2. Set size with `ftruncate`.
3. `mmap` with `PROT_READ | PROT_WRITE`, `MAP_SHARED`.
4. Write a message to shared memory.
5. Set a `volatile sig_atomic_t` flag in shared memory to signal "ready".
6. Wait for Enter before cleaning up.

**consumer.c**:
1. Open existing shared memory with `shm_open` (no `O_CREAT`).
2. `mmap` it.
3. Spin until the "ready" flag is set.
4. Read and print the message.
5. Clean up.

Run producer first (in one terminal), then consumer (in another).

### Exercises

1. Use `MAP_ANONYMOUS | MAP_SHARED` with `fork()` instead of `shm_open`.
2. Add a simple spinlock using `atomic_flag` from `stdatomic.h`.
3. Implement a shared counter that multiple consumers read.
4. Use `sem_wait`/`sem_post` in shared memory for proper synchronization.

## Solution

See `solution/producer.c`, `solution/consumer.c`.

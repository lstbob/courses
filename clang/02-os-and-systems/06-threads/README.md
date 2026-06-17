# 2.06 — POSIX Threads

## C# Bridge

In C#, you write:
```csharp
Task.Run(() => DoWork());
// or
new Thread(() => DoWork()).Start();
lock (lockObj) { /* critical section */ }
Monitor.Wait(lockObj);
Monitor.Pulse(lockObj);
```

In C with pthreads:
```c
pthread_t tid;
pthread_create(&tid, NULL, worker_func, arg);

pthread_mutex_lock(&mutex);
// critical section
pthread_mutex_unlock(&mutex);

pthread_cond_wait(&cond, &mutex);   // like Monitor.Wait
pthread_cond_signal(&cond);          // like Monitor.Pulse
pthread_cond_broadcast(&cond);       // like Monitor.PulseAll
```

No `Task`, no `ThreadPool`, no `lock` keyword — you manage OS threads and synchronization manually. Link with `-lpthread`.

## Theory

### Thread Creation and Joining

```c
pthread_t tid;
int ret = pthread_create(&tid, NULL, func, arg);
// func must be: void *func(void *arg);
// Thread starts running immediately.

ret = pthread_join(tid, &retval);
// Like Task.Wait() or Thread.Join() — blocks until thread exits.
```

Return value from `pthread_join`'s second argument is the `void*` returned by the thread function.

### Detaching Threads

```c
pthread_detach(tid);
// Thread cleans up automatically when it exits.
// Like setting Thread.IsBackground = true.
```

### Mutexes — `pthread_mutex_t`

```c
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

pthread_mutex_lock(&mutex);
// critical section
pthread_mutex_unlock(&mutex);
```

| Function | C# Equivalent |
|----------|---------------|
| `pthread_mutex_lock()` | `Monitor.Enter()` / `lock` |
| `pthread_mutex_trylock()` | `Monitor.TryEnter()` |
| `pthread_mutex_unlock()` | `Monitor.Exit()` |

Static initialization with `PTHREAD_MUTEX_INITIALIZER` is for mutexes with default attributes. For dynamic init: `pthread_mutex_init(&m, &attr)`.

### Condition Variables — `pthread_cond_t`

```c
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Consumer:
pthread_mutex_lock(&mutex);
while (work_queue_empty()) {
    pthread_cond_wait(&cond, &mutex);  // atomically unlocks mutex, waits, re-locks
}
// process work item
pthread_mutex_unlock(&mutex);

// Producer:
pthread_mutex_lock(&mutex);
add_to_queue(item);
pthread_cond_signal(&cond);  // wake one waiter
// or pthread_cond_broadcast(&cond);  // wake all waiters
pthread_mutex_unlock(&mutex);
```

**Spurious wakeups**: `pthread_cond_wait()` can return even if no one signaled. Always check the condition in a `while` loop.

### Thread-Local Storage

```c
__thread int my_tls_var;
// Each thread has its own copy.
```

C# equivalent: `[ThreadStatic]` or `ThreadLocal<T>`.

### `pthread_self()`

Returns the thread ID of the calling thread (for debugging/identification).

## Key Functions

| Function | Header | Description |
|----------|--------|-------------|
| `pthread_create()` | `pthread.h` | Create thread |
| `pthread_join()` | `pthread.h` | Wait for thread |
| `pthread_detach()` | `pthread.h` | Auto-cleanup on exit |
| `pthread_mutex_lock()` | `pthread.h` | Lock mutex |
| `pthread_mutex_unlock()` | `pthread.h` | Unlock mutex |
| `pthread_cond_wait()` | `pthread.h` | Wait on condition |
| `pthread_cond_signal()` | `pthread.h` | Wake one waiter |
| `pthread_cond_broadcast()` | `pthread.h` | Wake all waiters |
| `pthread_self()` | `pthread.h` | Get thread ID |

## Project: Thread Pool

**Files**: `project/thpool.h`, `project/thpool.c`, `project/main.c`

Implement a simple thread pool:

- `thpool_create(num_threads)` — creates threads, initializes queue.
- `thpool_submit(thpool, func, arg)` — adds work to queue, signals a worker.
- `thpool_destroy(thpool)` — waits for all work to finish, joins threads, frees memory.

**main.c**: creates a pool of 4 threads, submits 10 tasks that print their ID and sleep 1s.

### Exercises

1. Add `thpool_submit_wait()` that blocks until the task completes (use a condition variable per task or a single done-cond).
2. Demonstrate a deadlock: two mutexes, two threads, lock in opposite order. Fix with lock ordering.
3. Use `__thread` for per-thread task counts.
4. Use `pthread_timedjoin_np()` to wait with timeout.

## Solution

See `solution/thpool.h`, `solution/thpool.c`, `solution/main.c`.

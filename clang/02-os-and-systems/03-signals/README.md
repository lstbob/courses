# 2.03 — Signals

## C# Bridge

In C#, `Console.CancelKeyPress` lets you handle Ctrl+C gracefully. The underlying OS signal (`SIGINT`) is abstracted away by the runtime.

In C, signals are raw. You install a handler, and the kernel calls it (asynchronously!) when the signal is delivered. There are severe restrictions on what you can do inside a signal handler.

## Theory

### Signal Overview

Signals are asynchronous notifications sent to a process by the kernel (or another process).

| Signal | Default Action | Typical Cause |
|--------|---------------|---------------|
| `SIGINT` | Terminate | Ctrl+C from terminal |
| `SIGTERM` | Terminate | `kill <pid>` |
| `SIGKILL` | Terminate* | `kill -9 <pid>` — can't be caught/ignored |
| `SIGSTOP` | Stop* | Ctrl+Z — can't be caught/ignored |
| `SIGCHLD` | Ignore | Child process terminated |
| `SIGPIPE` | Terminate | Write to broken pipe |
| `SIGSEGV` | Terminate (core) | Invalid memory access |

### `sigaction()` — The Right Way

Never use `signal()`. Use `sigaction()` for portable, predictable behavior.

```c
struct sigaction sa = {0};
sa.sa_handler = my_handler;
sa.sa_flags = SA_RESTART;  // auto-restart interrupted syscalls
sigaction(SIGINT, &sa, NULL);
```

The `sigaction` struct:
- `sa_handler` — function pointer `void (*)(int)`.
- `sa_sigaction` — extended handler (with `siginfo_t`).
- `sa_mask` — signals to block during handler execution.
- `sa_flags` — `SA_RESTART`, `SA_SIGINFO`, etc.

### `volatile sig_atomic_t`

Variables shared between a signal handler and the main program must be:
1. `volatile` — prevents compiler optimization (the compiler can't know the variable changes in a handler).
2. `sig_atomic_t` — guaranteed to be read/written atomically.

```c
static volatile sig_atomic_t keep_running = 1;

void handler(int sig) {
    keep_running = 0;
}
```

### Async-Signal-Safe Functions

Only a tiny set of functions are safe to call from a signal handler. These are declared **async-signal-safe** in POSIX.

Safe: `write()`, `read()`, `_exit()`, `sigprocmask()`, `kill()`, `waitpid()`.

Not safe: `printf()`, `malloc()`, `free()`, `pthread_*()`, most stdio functions.

The `write()` to stderr trick:
```c
void handler(int sig) {
    const char msg[] = "Caught signal!\n";
    write(STDERR_FILENO, msg, sizeof(msg) - 1);
}
```

### `sigprocmask()` — Blocking Signals

```c
sigset_t set;
sigemptyset(&set);
sigaddset(&set, SIGINT);
sigprocmask(SIG_BLOCK, &set, NULL);  // Block SIGINT
// ... critical section ...
sigprocmask(SIG_UNBLOCK, &set, NULL);  // Unblock
```

### `sigsuspend()` — Atomic Wait

Atomically sets the signal mask and waits for a signal. Useful for implementing pause until signal:
```c
sigset_t mask;
sigemptyset(&mask);
sigsuspend(&mask);  // Wait for any signal
```

## Key Functions

| Function | Header | Description |
|----------|--------|-------------|
| `sigaction()` | `signal.h` | Install signal handler |
| `sigprocmask()` | `signal.h` | Block/unblock signals |
| `sigsuspend()` | `signal.h` | Wait for signal |
| `kill()` | `signal.h` | Send signal to process |
| `raise()` | `signal.h` | Send signal to self |

## Project: Graceful Shutdown + SIGCHLD

**File**: `project/signals.c`

Write a program that:
1. Installs a `SIGINT` handler that sets a `volatile sig_atomic_t` flag.
2. Installs a `SIGCHLD` handler that reaps children (with `waitpid` + `WNOHANG`).
3. Main loop: fork a child that runs `sleep(3)` and exits. Parent loops doing "work" (printing "." every 500ms).
4. When `SIGINT` is received, parent prints "Shutting down..." and exits.
5. Use `sigaction` with `SA_RESTART` and `SA_SIGINFO` (for SIGCHLD to not restart — you want EINTR? Actually use `SA_RESTART` on SIGINT, but SIGCHLD doesn't need restart).

### Exercises

1. Block `SIGINT` during a critical section using `sigprocmask`.
2. Use `sigsuspend()` to sleep until a signal arrives instead of busy-waiting.
3. Write a handler that counts how many times `SIGINT` was received, only exits on the 3rd one.
4. Demonstrate that `printf()` inside a handler can cause deadlock (malloc lock). Fix with `write()`.

## Solution

See `solution/signals.c`.

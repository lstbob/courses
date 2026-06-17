# 2.01 — Unix Process Model

## C# Bridge

In C#, you start a process with `Process.Start("ls", "-l")`. The CLR + Windows/Linux runtime handle `fork`/`exec` internally. You never see the split.

In C on Unix, you do it yourself:

- `fork()` — duplicates your process. Returns `0` in the child, child's PID in the parent.
- `execvp()` — replaces the current process image with a new program.
- `waitpid()` — the parent waits for the child to finish and collects its exit status.

C# has no `fork()` equivalent. The closest analogy is `Thread` + `Thread.Start`, but `fork()` copies *everything* (memory, fds, registers). With copy-on-write, the copy is cheap—physical memory is shared until one process writes.

## Theory

### Process Lifecycle

1. **Create**: `fork()` — PID 0 in child, child PID (>0) in parent.
2. **Run**: Child gets scheduled by the kernel.
3. **Transition**: `exec()` — child becomes a new program. `exit()` — child terminates.
4. **Wait**: Parent calls `waitpid()` to reap the child's exit status.
5. **Zombie**: If parent doesn't `wait`, child's entry stays in process table.
6. **Orphan**: If parent dies before child, child is adopted by `init` (PID 1).

### `fork()` — Copy-on-Write

- `fork()` returns twice: `0` in child, child PID in parent, `-1` on error.
- Both processes share the same memory pages (read-only). When either writes, the kernel copies the page — **copy-on-write**.
- This makes `fork()` fast. No actual memory copy at fork time.

### `exec()` Family

| Function | Signature | Notes |
|----------|-----------|-------|
| `execl` | `execl(path, arg0, ..., NULL)` | List args, path |
| `execv` | `execv(path, argv[])` | Vector args, path |
| `execlp` | `execlp(file, arg0, ..., NULL)` | List args, searches `$PATH` |
| `execvp` | `execvp(file, argv[])` | Vector args, searches `$PATH` |
| `execve` | `execve(path, argv[], envp[])` | Full control of environment |

`exec()` never returns on success. On failure, it returns `-1` and you should call `_exit()`.

### `waitpid()` — Reaping Children

```c
int status;
pid_t child = waitpid(pid, &status, options);
```

- `pid` — which child to wait for (`-1` = any).
- `status` — encoded exit status. Use macros:
  - `WIFEXITED(status)` — true if normal exit.
  - `WEXITSTATUS(status)` — exit code (0–255).
  - `WIFSIGNALED(status)` — true if killed by signal.
  - `WTERMSIG(status)` — signal number.
- `options` — `WNOHANG` to not block (poll), `WUNTRACED` for stopped children.

### Zombies & Orphans

- **Zombie**: child has `exit()`ed, parent hasn't `wait()`ed. Process table entry persists. `ps` shows `<defunct>`. Zombies can't be killed (they're already dead).
- **Orphan**: parent dies before child. Kernel sets `ppid` to 1 (`init`). `init` reaps them.

## Key Functions

| Function | Header | Description |
|----------|--------|-------------|
| `fork()` | `unistd.h` | Create child process |
| `execvp()` | `unistd.h` | Replace process image |
| `waitpid()` | `sys/wait.h` | Wait for child |
| `_exit()` | `unistd.h` | Exit without cleanup |
| `perror()` | `stdio.h` | Print error message |
| `getpid()` | `unistd.h` | Get current PID |
| `getppid()` | `unistd.h` | Get parent PID |

## Project: `fork()` + `exec()` + `waitpid()`

**File**: `project/processes.c`

Write a program that:
1. Parses a command from the command line (e.g., `./processes ls -l`).
2. `fork()`s a child.
3. Child calls `execvp()` to run the command.
4. Parent calls `waitpid()` to wait for the child.
5. Parent prints the exit status and whether the child exited normally or was signaled.
6. Handle errors: fork failure, exec failure, waitpid `EINTR`.

### Exercises

1. Add `WNOHANG` polling: parent polls child every 100ms, prints "waiting..." each loop.
2. Create a zombie: fork, child exits, parent sleeps 30s without waiting. Run `ps` during sleep.
3. Create an orphan: fork, parent exits immediately, child sleeps 10s. Run `ps` and note the child's PPID.
4. Handle `EINTR` from `waitpid()` by retrying.
5. Use `execlp` instead of `execvp` — what changes?

## Solution

See `solution/processes.c`.

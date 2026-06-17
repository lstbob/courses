# 2.04 — Pipes & FIFOs

## C# Bridge

In C#, anonymous pipes use `AnonymousPipeServerStream` and `AnonymousPipeClientStream`:
```csharp
var server = new AnonymousPipeServerStream(PipeDirection.Out);
var client = new AnonymousPipeServerStream(PipeDirection.In);
```

In C, `pipe(int fd[2])` returns two file descriptors in one call:
- `fd[0]` — read end
- `fd[1]` — write end

You `fork()`, then close the unused end in each process. No wrapper classes — raw fd manipulation.

Named pipes: C# `NamedPipeServerStream` vs Unix `mkfifo()` + `open()`.

## Theory

### `pipe()` — Creating a Pipe

```c
int fd[2];
if (pipe(fd) == -1) { perror("pipe"); exit(1); }
```

After `fork()`, both parent and child have copies of both fds. Close unused ends:

```
Before closing:
  Parent: fd[0] (read), fd[1] (write)
  Child:  fd[0] (read), fd[1] (write)

After closing (parent writes, child reads):
  Parent: close(fd[0]), write to fd[1]
  Child:  close(fd[1]), read from fd[0]
```

### Pipe Semantics

- **Byte stream**: no message boundaries. `read()` may return partial data.
- `read()` on empty pipe blocks (unless `O_NONBLOCK`).
- `write()` to full pipe blocks (pipe buffer typically 64KB on Linux).
- `read()` returns 0 when all write ends are closed (EOF).
- `write()` to a pipe with no reader generates `SIGPIPE` (or returns `EPIPE` if SIGPIPE is blocked).

### `PIPE_BUF` — Atomic Writes

Writes up to `PIPE_BUF` bytes (at least 512, usually 4096) are guaranteed atomic — they won't interleave with other writes. Larger writes may be interleaved.

### Named Pipes (FIFOs)

```c
mkfifo("myfifo", 0644);
int fd = open("myfifo", O_RDONLY);  // blocks until writer opens
int fd = open("myfifo", O_WRONLY);  // blocks until reader opens
```

FIFOs are entries in the filesystem (visible with `ls -l` as `p` type). Data goes through kernel buffer, not disk.

### `O_NONBLOCK` on Pipes

```c
int flags = fcntl(fd[0], F_GETFL);
fcntl(fd[0], F_SETFL, flags | O_NONBLOCK);
```

With `O_NONBLOCK`:
- `read()` returns `-1` with `errno == EAGAIN` if pipe is empty.
- `write()` returns `-1` with `errno == EAGAIN` if pipe is full.

## Key Functions

| Function | Header | Description |
|----------|--------|-------------|
| `pipe()` | `unistd.h` | Create pipe, fill fd[2] |
| `mkfifo()` | `sys/stat.h` | Create named pipe |
| `fcntl()` | `fcntl.h` | Get/set fd flags |

## Project: Ping-Pong

**File**: `project/pipes.c`

Parent and child communicate via two pipes (bidirectional).

1. Create two pipes (`pipe_parent_to_child`, `pipe_child_to_parent`).
2. Fork.
3. Parent closes unused ends, sends "ping", waits for "pong", prints it.
4. Child closes unused ends, reads "ping", writes "pong".
5. Handle `SIGPIPE` by checking `write()` return value.
6. Close all pipe ends after communication.

### Exercises

1. Write to a pipe with no reader — observe `SIGPIPE` and `EPIPE`.
2. Fill the pipe buffer: write until `write()` blocks. Check pipe capacity with `fcntl(F_GETPIPE_SZ)`.
3. Use `mkfifo()` to create a named pipe. Write a writer and reader that communicate through it.
4. Set `O_NONBLOCK` on the read end and poll with `usleep`.

## Solution

See `solution/pipes.c`.

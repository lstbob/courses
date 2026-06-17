# 2.02 — File Descriptors

## C# Bridge

In C#, you write to the console with `Console.WriteLine("hello")`. You can redirect with `Console.SetOut(new StreamWriter("file.txt"))`.

In C, every open file is a small integer — a **file descriptor** (fd). The kernel maintains a per-process fd table. Standard fds:

| fd | Name | C constant | C# equivalent |
|----|------|-------------|---------------|
| 0 | stdin | `STDIN_FILENO` | `Console.In` |
| 1 | stdout | `STDOUT_FILENO` | `Console.Out` |
| 2 | stderr | `STDERR_FILENO` | `Console.Error` |

No `StreamWriter` abstraction — you call `write(fd, buf, count)` directly.

## Theory

### File Descriptor Table

Each process has an array of `struct file*` pointers. When you `open()` a file, the kernel places a new entry in the *lowest available* fd slot.

```
Process fd table:
  [0] → stdin  (usually terminal)
  [1] → stdout (usually terminal)
  [2] → stderr (usually terminal)
  [3] → /etc/passwd  (after open)
```

### `open()` Flags

```c
int fd = open("file.txt", O_CREAT | O_WRONLY | O_TRUNC, 0644);
```

| Flag | Meaning |
|------|---------|
| `O_RDONLY` | Read only |
| `O_WRONLY` | Write only |
| `O_RDWR` | Read + write |
| `O_CREAT` | Create file if it doesn't exist |
| `O_TRUNC` | Truncate to 0 length |
| `O_APPEND` | Append writes to end |
| `O_EXCL` | Fail if file exists (with O_CREAT) |

The third argument is the mode (permissions) when creating. `0644` = owner r/w, group/other r.

### `dup2()` — Redirecting FDs

```c
dup2(oldfd, newfd);
```

Closes `newfd` (if open), then makes `newfd` a copy of `oldfd`. Both now point to the same kernel file table entry.

Use case: redirect stdout to a file:
```c
int fd = open("out.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
dup2(fd, STDOUT_FILENO);
close(fd);
// Now all printf() output goes to out.txt
```

### `read()` and `write()` — Raw I/O

```c
ssize_t n = read(fd, buf, sizeof(buf));
ssize_t n = write(fd, buf, count);
```

Both return:
- Number of bytes transferred (may be less than requested — **short count**).
- `0` on EOF (read only).
- `-1` on error (`errno` set).
- `-1` with `errno == EINTR` if interrupted by a signal — retry.

### `O_APPEND` vs `O_TRUNC`

- `O_APPEND`: every `write()` goes to the current end of file. Atomic for writes ≤ `PIPE_BUF`.
- `O_TRUNC`: file size set to 0 on open.

## Key Functions

| Function | Header | Description |
|----------|--------|-------------|
| `open()` | `fcntl.h` | Open file, return fd |
| `close()` | `unistd.h` | Close fd |
| `read()` | `unistd.h` | Read from fd |
| `write()` | `unistd.h` | Write to fd |
| `dup2()` | `unistd.h` | Duplicate fd |
| `lseek()` | `unistd.h` | Seek to position |

## Project: `tee` in C

**File**: `project/tee.c`

Implement the `tee` command: read from stdin, write to both stdout and a file.

```sh
$ ./tee output.txt
hello world    (typed by user)
hello world    (printed to stdout)
               (also written to output.txt)
```

1. Open the output file with `O_WRONLY | O_CREAT | O_TRUNC`.
2. Read from stdin in a loop (buffer size 4096).
3. Write each chunk to both stdout and the file.
4. Handle short reads/writes and `EINTR`.
5. Close the file when done.

### Exercises

1. Add a `-a` flag for append mode (`O_APPEND`).
2. Modify to `dup2()` the file fd onto stdout, then only write to stdout (which now goes to both terminal? No — actually write only to stdout, which is now the file. Use `tee` semantics).
3. Use `dup2` to implement `>` redirection: write a program that runs `ls` and redirects output to a file.
4. Handle `EINTR` in both `read()` and `write()` by retrying.

## Solution

See `solution/tee.c`.

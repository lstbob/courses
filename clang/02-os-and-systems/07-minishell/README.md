# 2.07 — Final: Mini Shell

## C# Bridge

In C#, you run commands with `Process.Start("ls", "-l")`. Redirection with `ProcessStartInfo.RedirectStandardOutput`. Pipes with `|` are handled by PowerShell's pipeline.

In C, you build all of this from scratch:
- `fork()` + `execvp()` to run commands
- `pipe()` + `dup2()` for `|` redirection
- `dup2()` for `>` and `<` redirection
- `sigaction()` to handle `SIGINT` without killing the shell
- `chdir()` for the `cd` built-in

## Theory

### Shell Architecture

```
while (1) {
    print_prompt();
    read_line();     // fgets
    parse_line();    // tokenize into command + args + pipes + redirects
    execute();       // fork, pipe, dup2, exec, wait
}
```

### Parsing

Break the input line into tokens separated by spaces. Then scan for `|`, `>`, `<` to separate commands and redirects.

**Simple approach**: split by space, then iterate:
- If token is `|`: start a new command segment.
- If token is `>`: next token is output file.
- If token is `<`: next token is input file.

### Pipe Chains

For `cmd1 | cmd2 | cmd3`:

```
pipe1: fd[0]  fd[1]     pipe2: fd[0]  fd[1]
  cmd1_stdout → pipe1[1]    pipe1[0] → cmd2_stdin
  cmd2_stdout → pipe2[1]    pipe2[0] → cmd3_stdin
```

Algorithm:
1. Parse into N commands.
2. For each command `i`:
   - Create a pipe (if not last command).
   - Fork.
   - Child: `dup2` pipe write end to stdout (if not last), `dup2` previous pipe read end to stdin (if not first), close all pipe fds, exec.
   - Parent: close pipe write end, save read end for next iteration.
3. Wait for all children.

### Redirection

For `cmd > file`:
```c
int fd = open(file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
dup2(fd, STDOUT_FILENO);
close(fd);
```

For `cmd < file`:
```c
int fd = open(file, O_RDONLY);
dup2(fd, STDIN_FILENO);
close(fd);
```

### `SIGINT` Handling

The shell must not die when the user presses Ctrl+C. The child process should receive `SIGINT`, but the shell should continue.

Strategy:
- Install a `SIGINT` handler in the shell that does nothing (or sets a flag).
- Before `exec`, ensure the child resets `SIGINT` to default (`SIG_DFL`).
- The shell's handler just returns, so the `read()` in the main loop gets `EINTR` — retry.

### Built-in Commands

- `cd`: call `chdir(path)`, not `fork/exec`. `chdir` changes the shell's own working directory.
- `exit`: break the shell loop.
- `help`: print available commands.

## Key Functions

| Function | Header | Use |
|----------|--------|-----|
| `chdir()` | `unistd.h` | Change directory |
| `strtok()` | `string.h` | Tokenize string |
| `getcwd()` | `unistd.h` | Get working directory |

## Project: Mini Shell

**File**: `project/minishell.c`

Implement a shell that:
1. Prints a prompt (`$ `).
2. Reads a line from stdin.
3. Parses commands separated by `|`.
4. Detects `>` and `<` for file redirection.
5. Executes commands with `fork`/`exec`.
6. Handles `cd` built-in.
7. Handles `SIGINT` gracefully (shell stays alive).
8. `exit` quits the shell.

### Exercises

1. Add `>>` append redirection.
2. Add `2>` stderr redirection.
3. Add `&&` and `||` (conditional execution based on exit status).
4. Add backgrounding with `&` (don't `wait` if `&` at end).
5. Implement command history with `readline` library.

## Solution

See `solution/minishell.c`.

# Module 1.06: Preprocessor & Build Systems

## C# Bridge

C# has preprocessor directives: `#define DEBUG`, `#if DEBUG`, `#endif`. But they're limited — you can't define macros with parameters or arguments. C# uses `[Conditional("DEBUG")]` for conditional methods.

In C, the preprocessor is text substitution. `#define` literally replaces one string with another. There are no namespaces, no scoping, no type checking. The preprocessor runs before the compiler.

C# has `.csproj` files for build configuration. C has `Makefile` — a set of rules that tell `make` how to build targets from dependencies. The makefile is a build system that's been used since the 1970s.

## Theory

### `#define` Macros

```c
#define PI 3.14159
#define MAX(a, b) ((a) > (b) ? (a) : (b))
```

Macros are text substitution. `PI` is not a variable — the preprocessor replaces `PI` with `3.14159` before the compiler runs. No type safety, no scope.

### Macro Pitfalls

```c
#define SQUARE(x) x * x
SQUARE(1 + 2)   // expands to: 1 + 2 * 1 + 2 = 5 (not 9!)

#define SQUARE(x) ((x) * (x))  // Correct: parentheses everywhere
```

**Double evaluation** problem:
```c
#define MAX(a, b) ((a) > (b) ? (a) : (b))
int x = 5;
int m = MAX(x++, 3);  // expands to ((x++) > (3) ? (x++) : (3))
                       // x gets incremented TWICE!
```

### Multi-Statement Macros

Always wrap multi-statement macros in `do { } while(0)`:

```c
#define LOG_ERROR(msg) do { \
    fprintf(stderr, "ERROR: %s\n", msg); \
    exit(1); \
} while(0)
```

This ensures the macro works correctly in all control flow contexts:
```c
if (condition)
    LOG_ERROR("fail");  // if without do-while: only first statement in if!
```

### Conditional Compilation

```c
#define DEBUG 1

#ifdef DEBUG
    printf("Debug: x = %d\n", x);
#endif

#if DEBUG >= 2
    printf("Verbose debug info\n");
#endif

#ifndef HEADER_H  // include guard
#define HEADER_H
// header content
#endif
```

Compile with `-D` flags:
```bash
gcc -DDEBUG=1 -DLOG_LEVEL=2 program.c -o program
```

### Predefined Macros

```c
__FILE__    // current file name (string)
__LINE__    // current line number (int)
__func__    // current function name (string, C99)
__DATE__    // compilation date (string)
__TIME__    // compilation time (string)
__STDC__    // defined as 1 if standard C
```

### Variadic Macros

```c
#define LOG(fmt, ...) fprintf(stderr, "[%s:%d] " fmt "\n", __FILE__, __LINE__, ##__VA_ARGS__)

LOG("x = %d", x);      // expands to fprintf(stderr, "[file.c:42] x = %d\n", x)
LOG("hello");           // ##__VA_ARGS__ removes trailing comma when no args
```

### Macros vs `inline` Functions

Prefer `static inline` functions over macros when possible:

```c
static inline int max(int a, int b) {
    return a > b ? a : b;
}
```

Type-safe, no double evaluation, debuggable. Use macros only when you need `__FILE__`/`__LINE__` or truly generic code.

### Makefile Basics

```makefile
CC = gcc
CFLAGS = -Wall -Wextra -std=c17 -g

program: main.o logger.o
	$(CC) $(CFLAGS) -o program main.o logger.o

main.o: main.c logger.h
	$(CC) $(CFLAGS) -c main.c

logger.o: logger.c logger.h
	$(CC) $(CFLAGS) -c logger.c

.PHONY: clean
clean:
	rm -f *.o program
```

- `target: dependencies; recipe` — if dependencies are newer than target, run recipe
- `$@` = target name, `$<` = first dependency, `$^` = all dependencies
- Automatic variables: see GNU Make manual
- `.PHONY` targets have no file — always run recipe

## Exercises

### Exercise 1: Configurable Logger

Create `LOG_ERROR`, `LOG_WARN`, `LOG_INFO`, `LOG_DEBUG` macros controlled by `LOG_LEVEL` (0=ERROR, 1=WARN, 2=INFO, 3=DEBUG). Each macro prints `[LEVEL] file:line message`.

### Exercise 2: Use `__FILE__` and `__LINE__`

Include source location in every log message: `[INFO] main.c:42: Starting server`

### Exercise 3: Compile with Different Levels

```bash
gcc -DLOG_LEVEL=0 -Wall -Wextra -o program main.c logger.c
gcc -DLOG_LEVEL=3 -Wall -Wextra -o program_debug main.c logger.c
```

### Exercise 4: Write a Makefile

Create a Makefile with `debug` and `release` targets:
- `debug`: `-g -DLOG_LEVEL=3`
- `release`: `-O2 -DLOG_LEVEL=1`

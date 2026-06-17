# Module 1.01: Toolchain & Hello C

## C# Bridge

You know `dotnet build` → `dotnet run`. One command, and the runtime handles JIT compilation, garbage collection, and assembly loading. C has none of that. There is no runtime. There is no JIT. There is no CLR.

When you run `gcc hello.c -o hello`, four distinct tools execute sequentially:

1. **Preprocessor** — text substitution (`#include`, `#define`)
2. **Compiler** — translates C → assembly
3. **Assembler** — translates assembly → machine code (`.o` file)
4. **Linker** — combines `.o` files + libraries → executable

In C#, your code lives inside a `class`. `Main()` is a static method of a class. In C, `main()` is a standalone function — it's the only function the operating system knows about.

`#include <stdio.h>` is NOT like `using System;`. `#include` literally pastes the contents of `stdio.h` into your source file before compilation. `using` in C# just brings a namespace into scope. The C preprocessor has no concept of namespaces.

## Theory

### The Compilation Pipeline

```
hello.c  →  [PREPROCESSOR]  →  hello.i  →  [COMPILER]  →  hello.s  →  [ASSEMBLER]  →  hello.o  →  [LINKER]  →  hello
```

Each stage produces a human-readable or machine-readable intermediate file. You can stop at any stage:

```bash
gcc -E hello.c          # stop after preprocessor
gcc -S hello.c          # stop after compiler (output .s assembly)
gcc -c hello.c          # stop after assembler (output .o object file)
gcc hello.o -o hello    # link only
```

### Common GCC Flags

| Flag | Purpose |
|------|---------|
| `-Wall` | Enable most common warnings |
| `-Wextra` | Enable extra warnings |
| `-Werror` | Treat warnings as errors |
| `-std=c17` | Use C17 standard |
| `-O2` | Optimize for speed (not debugging) |
| `-g` | Include debug symbols (for GDB) |
| `-o <name>` | Name the output file |
| `-DNAME=value` | Define a preprocessor macro |

### `main()` Signatures

Two standard signatures:

```c
int main(void)
int main(int argc, char *argv[])
```

- `argc` = argument count (includes program name)
- `argv` = argument vector (array of strings)
- Return value: `0` = success, non-zero = error code

The OS reads the return value. In bash: `echo $?` shows the last program's exit code.

### `#include` — Literal Text Inclusion

`#include <stdio.h>` tells the preprocessor: "find the file `stdio.h` and paste its entire contents here." The angle brackets `< >` search system include paths. Quotes `" "` search the current directory first.

### `printf()` — Formatted Output

```c
printf("Hello, %s! You are %d years old.\n", name, age);
```

Format specifiers: `%d` (int), `%x` (hex), `%s` (string), `%p` (pointer), `%zu` (size_t). Unlike C# `$""` interpolation, you must match types manually. The compiler will warn you with `-Wall -Wextra`.

## GDB Basics

Compile with `-g` for debug symbols:

```bash
gcc -g -Wall -Wextra hello.c -o hello
gdb ./hello
```

Common GDB commands:
- `break main` — set breakpoint at `main()`
- `run` — start the program
- `next` — step over
- `step` — step into
- `print x` — print value of `x`
- `print &x` — print address of `x`
- `quit` — exit GDB

## Exercises

### Exercise 1: Compile and Run

Create `hello.c` that prints "Hello, C!" and returns 0. Compile with:
```bash
gcc -Wall -Wextra -std=c17 -o hello hello.c
./hello
echo $?
```

### Exercise 2: Command-Line Arguments

Modify `hello.c` to accept command-line arguments. Print `"Hello, <name>!"` for each argument. If no arguments given, print "Hello, world!".

### Exercise 3: Debug with GDB

Compile with `-g`, start GDB, set a breakpoint at `main`, step through with `next`, print the value of `argc` and `argv[0]`. Use `quit` to exit.

# Module 1.08: Multi-File Projects

## C# Bridge

In C#, a project is defined by a `.csproj` file. Files are compiled by convention — everything in the directory is included. Namespaces organize code, and the compiler tracks references. An interface in one file is automatically available in another.

In C, there's no project file. You tell the compiler exactly which `.c` files to compile and which headers to include. Each `.c` file is a **translation unit** — compiled independently. Headers (`.h`) are how declarations are shared, but they're literally `#include`d — text-inserted into the translation unit.

C# `interface` vs C header: a C header is a convention, not a compiler-enforced contract. Nothing ensures your implementation in `.c` matches your declarations in `.h`. Inconsistencies surface at link time, not compile time.

## Theory

### Translation Units

A translation unit (TU) = one `.c` file after the preprocessor has processed all `#include` directives. Each TU is compiled independently to produce an object file (`.o`):

```bash
gcc -c file1.c -o file1.o  # compile TU #1
gcc -c file2.c -o file2.o  # compile TU #2
gcc file1.o file2.o -o program  # link into executable
```

The linker resolves symbols (functions, global variables) across TUs. If a function is declared but not defined, the linker errors: `undefined reference to 'foo'`.

### Header Files — What Goes Where

| Content | Where |
|---------|-------|
| Function declarations (prototypes) | `.h` |
| Struct definitions | `.h` |
| Macros and constants | `.h` |
| `extern` variable declarations | `.h` |
| Function implementations | `.c` |
| Global variable definitions | `.c` |
| `static` functions | `.c` |

### Include Guards

```c
#ifndef HEXDUMP_H
#define HEXDUMP_H

// declarations here

#endif
```

This prevents the same header from being included multiple times in one TU. Without it, you'd get duplicate definition errors.

### `static` Linkage

```c
static int internal_counter = 0;   // only visible in this .c file
static void helper(void) { ... }  // only callable in this .c file
```

`static` restricts visibility to the current translation unit. Use it for internal helpers and module-private globals. This is C's equivalent of `private`.

### `extern` and Global Variables

```c
// file.h
extern int global_counter;  // declaration: exists somewhere

// file.c
int global_counter = 0;     // definition: storage allocated
```

Avoid globals. If you must use them, put the definition in exactly one `.c` file and use `extern` in the header. Better yet, use functions with `static` locals or pass context via struct pointers.

### The Linker and Symbol Resolution

Each TU produces an object file with exported symbols. The linker matches references to definitions:

```bash
# If hexdump.c calls print_line() defined in hexdump.c:
# hexdump.o has an UNDEFINED reference to print_line
# hexdump.o has a DEFINED symbol print_line
# Linker matches them: OK
```

If `hexdump.c` calls a function declared but not defined in any TU: `undefined reference` error.

### Building with Make

Pattern rules handle multiple `.c` files:

```makefile
CC = gcc
CFLAGS = -Wall -Wextra -std=c17 -I.

OBJS = main.o hexdump.o

program: $(OBJS)
	$(CC) -o $@ $^

%.o: %.c hexdump.h
	$(CC) $(CFLAGS) -c -o $@ $<
```

Automatic variables:
- `$@` — target name
- `$<` — first prerequisite
- `$^` — all prerequisites

### Static Libraries

A static library is an archive of object files:

```bash
ar rcs libhexdump.a hexdump.o
gcc main.o -L. -lhexdump -o program
```

- `ar rcs` creates/updates the archive
- `-L.` adds current directory to library search path
- `-lhexdump` links `libhexdump.a`
- The `lib` prefix and `.a` suffix are conventions

Compare to C#: static library ≈ a `.dll` that's linked at build time, not load time (no DllImport, no P/Invoke — just regular function calls).

## Exercises

### Exercise 1: Split the Hex Dumper

Extract the hex dump logic into:
- `hexdump.h` — declare `void hexdump(const char *filename);`
- `hexdump.c` — implement `hexdump()` using the code from Module 1.07
- `main.c` — parse arguments and call `hexdump()`

### Exercise 2: Write a Makefile

Write a Makefile that compiles all three files and links them. Include `debug` and `release` targets, plus `clean`.

### Exercise 3: Static Library

Modify the Makefile to:
1. Build `hexdump.o` and archive it as `libhexdump.a`
2. Link `main.o` with `-L. -lhexdump`

### Exercise 4: Verify

Compile, run on a test file, and confirm the output matches Module 1.07.

# C for C# Engineers — Learn-by-Doing Course Series

A progressive, project-based C curriculum designed for experienced C# developers who want to learn C through hands-on practice. Each course builds on the previous, moving from language fundamentals through systems programming, embedded development, and security.

## Prerequisites

- 7+ years of C# (you know programming — we skip the basics)
- Unix/Linux environment (all projects use POSIX APIs)
- GCC, GDB, Valgrind, Make installed

## Course Structure

### [Course 1: C Fundamentals](01-c-fundamentals/)
*8 modules — bridge from C# to C*

| Module | Project | What You'll Learn |
|--------|---------|-------------------|
| 1.01 | Hello C + GDB | Compilation pipeline, GCC flags, debugger basics |
| 1.02 | Pointer arithmetic string manip | `&`/`*`, pointer math, array decay, NULL |
| 1.03 | Dynamic int_vector | `malloc`/`realloc`/`free`, Valgrind, no GC |
| 1.04 | Safe string lib + format string lab | Buffer overflow, `strlcpy`, `snprintf` |
| 1.05 | Binary packet parser | Struct padding, packed attrs, endianness |
| 1.06 | Configurable logger | Preprocessor macros, `#ifdef`, Makefile |
| 1.07 | Hex dump tool | `FILE*`, `fread`/`fwrite`, binary vs text |
| 1.08 | Multi-file hex dumper | Headers, translation units, static libs |

### [Course 2: OS & Systems Programming](02-os-and-systems/)
*7 modules — Unix from C*

| Module | Project | What You'll Learn |
|--------|---------|-------------------|
| 2.01 | Process launcher | `fork`/`exec`/`waitpid`, zombies, orphans |
| 2.02 | `tee` implementation | File descriptors, `dup2`, redirection |
| 2.03 | Signal handlers | `sigaction`, `sig_atomic_t`, async-signal-safe |
| 2.04 | Ping-pong pipes | `pipe()`, FIFOs, `SIGPIPE` |
| 2.05 | Shared memory producer/consumer | `shm_open`/`mmap`, interprocess communication |
| 2.06 | Thread pool | `pthread`, mutex, condition variables |
| 2.07 | Mini shell | Fork+exec+pipe+redirect, built-in commands |

### [Course 3: Embedded C](03-embedded/)
*6 modules — bare-metal, no heap, constrained targets*

| Module | Project | What You'll Learn |
|--------|---------|-------------------|
| 3.01 | CRC-32 implementation | Fixed-width types, bitwise ops, lookup tables |
| 3.02 | Ring buffer + memory pool | Static allocation, no malloc, free lists |
| 3.03 | UART driver (MMIO) | `volatile`, struct register overlay, RMW |
| 3.04 | Startup code + linker script | `_start`, `.data`/`.bss`, section placement |
| 3.05 | Interrupt controller simulation | Vector table, ISRs, nesting, critical sections |
| 3.06 | I2C temperature sensor driver | Sensor protocol, CRC, binary frame output |

### [Course 4: Networking & Security](04-networking-security/)
*8 modules — sockets, protocols, exploitation, hardening*

| Module | Project | What You'll Learn |
|--------|---------|-------------------|
| 4.01 | TCP echo server | `socket`/`bind`/`listen`/`accept`, byte ordering |
| 4.02 | Minimal HTTP server | HTTP/1.1 parsing, response formatting |
| 4.03 | Chat server (fork/select/epoll) | C10K, multiplexing, event-driven architecture |
| 4.04 | Stack smash exploit | Buffer overflow, return address overwrite, GDB |
| 4.05 | Format string exploit | `%n` write primitive, GOT overwrite |
| 4.06 | Heap bug lab | Use-after-free, double-free, ASan |
| 4.07 | Compiler hardening | Stack canaries, PIE, FORTIFY, RELRO |
| 4.08 | Secure file server | Epoll + path traversal prevention + hardening |

## How to Use Each Module

Every module follows the same structure:

```
module-name/
├── README.md      # Theory + C# analogies + exercises
├── project/       # Starter code (fill in // TODO: sections)
└── solution/      # Complete reference implementation
```

**Workflow:**
1. Read the README for theory and C# comparisons
2. Open the `project/` folder and edit the starter code
3. Compile with `gcc -Wall -Wextra -std=c17 -g -o myprog project/file.c`
4. Run tests / verify output
5. Compare with `solution/` when stuck or to check your work

## Key Differences from C# at a Glance

| C# | C |
|----|---|
| Managed heap + GC | Manual `malloc`/`free` |
| Type-safe references | Raw pointers (`*`, `&`) |
| Bounds-checked arrays | Bounds? What bounds? |
| `string` with length prefix | `char*` null-terminated |
| `List<T>`, `Dictionary<K,V>` | Build your own |
| `ThreadPool`, `Task` | `pthread` + manual thread mgmt |
| `TcpListener`, `HttpListener` | Raw socket syscalls |
| `lock` statement | `pthread_mutex_lock/unlock` |
| Exceptions | Return codes + `errno` |
| LINQ, delegates, events | Function pointers, manual callbacks |
| Properties, indexers | Getters/setters as functions |
| `using` / `IDisposable` | Manual `free` / `fclose` |

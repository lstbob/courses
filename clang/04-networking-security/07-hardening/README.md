# Module 4.07: Hardening

## Theory

### Stack Canaries (`-fstack-protector`)

A stack canary is a random value placed on the stack between local variables and the saved frame pointer/return address. Before returning, the function checks that the canary is unchanged. If it was overwritten, `__stack_chk_fail` is called, aborting the program.

- `-fstack-protector` — protect functions with local char arrays >= 8 bytes
- `-fstack-protector-strong` — protect functions with any local array or address-taken local
- `-fstack-protector-all` — protect all functions

### ASLR (Address Space Layout Randomization)

ASLR randomizes the base addresses of the stack, heap, libraries, and (with PIE) the executable itself. This makes it harder for attackers to predict addresses for return-to-libc or ROP attacks.

### PIE (Position-Independent Executable)

Normally, executables are loaded at a fixed address (e.g., 0x400000). With PIE (`-fpie -pie`), the executable is relocatable and benefits from ASLR.

### NX / W^X

The NX (No-Execute) bit marks memory pages as non-executable. The stack and heap should never need to execute code. With NX, shellcode on the stack or heap cannot run. Enabled by default in modern GCC.

### FORTIFY_SOURCE (`-D_FORTIFY_SOURCE=2`)

Replaces dangerous functions with bounds-checked versions at compile time when buffer sizes are known:
- `strcpy` → `__strcpy_chk`
- `sprintf` → `__sprintf_chk`
- `gets` → compile error

### RELRO (Relocation Read-Only)

Makes the GOT read-only after dynamic linking:
- **Partial RELRO** (`-Wl,-z,relro`): GOT is read-only after load, but `.got.plt` is still writable
- **Full RELRO** (`-Wl,-z,relro,-z,now`): All relocations performed at load time, GOT is fully read-only

### Sanitizers

- ASan (`-fsanitize=address`): Detects buffer overflows, UAF, double-free at runtime
- UBSan (`-fsanitize=undefined`): Detects undefined behavior (integer overflow, null pointer, shift overflow)
- LSan (`-fsanitize=leak`): Detects memory leaks

### Verifying Protections

```bash
# checksec (pwntools)
checksec --file=program

# readelf
readelf -l program | grep GNU_STACK  # NX: RWE = executable, RW = non-exec
readelf -d program | grep BIND_NOW   # Full RELRO
readelf -h program | grep Type       # DYN = PIE, EXEC = non-PIE

# check for FORTIFY
objdump -t program | grep __strcpy_chk
```

### C# Bridge

| Protection | C# Equivalent |
|---|---|
| Stack canary | Managed stack is always safe |
| ASLR | Default on for managed code |
| PIE | Always (NGEN images are ASLR'd) |
| NX | Always enforced by CLR |
| FORTIFY_SOURCE | Bounds checks baked into runtime |
| RELRO | N/A (JIT compiles at runtime) |
| ASan | Not needed (CLR + bounds checks) |

C# developers never think about these protections. The CLR handles them automatically at the expense of performance. In C, you must opt in to each one.

## Exercises

1. **Apply stack canary:** Compile with `-fstack-protector-strong`. Verify `__stack_chk_fail` appears in the symbol table.
2. **PIE:** Compile with `-fpie -pie`. Verify with `readelf -h` that the type is `DYN`.
3. **FORTIFY_SOURCE:** Compile with `-D_FORTIFY_SOURCE=2`. Replace `gets` with `fgets` and verify bounds checking.
4. **Full RELRO:** Link with `-Wl,-z,relro,-z,now`. Verify with `readelf -d | grep BIND_NOW`.
5. **ASan:** Compile with `-fsanitize=address`. Run and trigger a buffer overflow to see ASan output.
6. **checksec:** Run `checksec --file=program` to verify all protections.

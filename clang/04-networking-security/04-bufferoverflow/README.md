# Module 4.04: Buffer Overflow Lab

## Theory

### Stack Layout

When a function is called, the stack frame looks like this (x86-64):

```
High addresses
+------------------+
| function args     |
+------------------+
| return address    |  <- overwrite this to hijack EIP/RIP
+------------------+
| saved RBP         |
+------------------+
| local variables   |  <- buf[] grows toward higher addresses
+------------------+
Low addresses
```

When you declare `char buf[64]`, you get 64 bytes on the stack. `gets(buf)` reads from stdin into buf with NO bounds checking. If you type more than 64 bytes, you overflow into saved RBP, then the return address, then beyond.

### Exploitation

The attacker:
1. Finds the offset from `buf` to the return address (using GDB)
2. Fills buf with padding + a valid return address (e.g., address of `win()` function)
3. The function returns to `win()` instead of its caller

### NOP Sled

When ASLR randomizes the stack, you don't know the exact address of your shellcode. A NOP sled (`\x90\x90\x90...`) increases the target area. Jump anywhere in the sled and execution slides to the shellcode.

### Mitigations

| Mitigation | Defense | Compiler Flag |
|---|---|---|
| Stack canary | Random value before return address; check on return | `-fstack-protector` |
| ASLR | Randomizes stack/heap base addresses | OS-level (KASLR) |
| NX (non-executable stack) | Makes stack memory non-executable | `-z noexecstack` (default) |
| PIE | Randomizes code base address | `-fpie -pie` |

### C# Bridge

C# arrays are bounds-checked at runtime. An `IndexOutOfRangeException` terminates the program before memory corruption. C# `unsafe` code disables these checks — making it as dangerous as C. `stackalloc` on the stack follows the same layout rules as C arrays.

| C# | C |
|---|---|
| `int[] arr = new int[10]; arr[20]` → exception | `int arr[10]; arr[20]` → undefined behavior |
| `unsafe { fixed (int* p = arr) p[20] = 5; }` | `arr[20] = 5` (same thing) |
| `stackalloc` | alloca/VLA |
| Cannot overwrite return address easily | trivial with `gets()` |

## Exercises

1. **Find the offset:** Compile `vuln.c` with `-fno-stack-protector -no-pie`. Use GDB to find the offset from `buf` to the return address.
2. **Find win() address:** Use `objdump -d vuln | grep win` to find the address.
3. **Craft exploit:** Create an exploit payload that overflows the buffer and calls `win()`.
4. **Fix it:** Rewrite vuln.c to use `fgets()` instead of `gets()`.
5. **Test protections:** Compile with `-fstack-protector` and verify the canary catches the overflow.

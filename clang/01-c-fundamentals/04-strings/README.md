# Module 1.04: Strings & Buffer Safety

## C# Bridge

In C#, `string` is a first-class type. It knows its length. `"hello".Length` is O(1). You can concatenate with `+`. `StringBuilder` avoids allocations. The runtime prevents buffer overflows — `IndexOutOfRangeException` is a clean crash.

C strings are `char *` — a pointer to a null-terminated character sequence. There is no length field. `strlen(s)` counts characters until it hits `'\0'` — that's O(n). The string is whatever sequence of bytes lies before the first zero byte. If there's no zero byte, `strlen` keeps reading until it crashes.

There is no `StringBuilder`. You manage buffers manually. Every `strcpy`, `strcat`, `sprintf` is a potential buffer overflow. C# has safe abstractions; C has unadorned memory.

## Theory

### Null-Terminated Strings

```c
char s1[] = "hello";
// Memory: {'h', 'e', 'l', 'l', 'o', '\0'}
//          0x00 0x01 0x02 0x03 0x04  0x05
```

The array is 6 bytes long (5 chars + null terminator). `'\0'` is a zero byte — distinct from `NULL` (pointer zero) and `'0'` (ASCII 48).

### String Functions in `<string.h>`

| Function | Safe? | Notes |
|----------|-------|-------|
| `strlen(s)` | Yes | Returns number of chars before `\0` |
| `strcpy(d,s)` | **NO** | No bounds check |
| `strcat(d,s)` | **NO** | No bounds check |
| `strcmp(a,b)` | Yes | Returns 0 if equal |
| `strncpy(d,s,n)` | Partial | Doesn't null-terminate if `s >= n`! |
| `strncat(d,s,n)` | Good | Always null-terminates |
| `snprintf(d,n,...)` | Good | Always null-terminates |

### Unsafe Functions — Why They're Dangerous

```c
char buf[10];
strcpy(buf, "This string is way too long for the buffer");
// Writes past buf[9] — stack corruption. No exception. Just chaos.
```

`strcpy` copies until it hits `'\0'` in the source. It doesn't care about the destination size. Classic buffer overflow.

### Safe Alternatives

**`strncpy`** copies at most `n` characters. But if the source is ≥ `n`, it does NOT null-terminate:

```c
char buf[10];
strncpy(buf, "hello world", 10);  // buf is NOT null-terminated!
printf("%s", buf);                  // prints "hello worl" + garbage!
```

**`snprintf`** always null-terminates:

```c
char buf[10];
snprintf(buf, sizeof(buf), "%s", "hello world");  // buf = "hello wor" + '\0'
```

**`strlcpy` / `strlcat`** (BSD, not standard C but widely available):

```c
strlcpy(dst, src, dst_size);  // always null-terminates
strlcat(dst, src, dst_size);  // appends safely
```

Both return the length they tried to create, so you can detect truncation: if `ret >= dst_size`, the output was truncated.

### Format String Vulnerability

```c
printf(user_input);   // DANGEROUS!
```

If `user_input` contains `%x`, `%n`, or `%s`, the attacker can read from (or write to!) the stack. `%n` writes the number of bytes printed so far to an address popped from the stack.

Always use:
```c
printf("%s", user_input);   // safe
```

### Address Sanitizer (ASan)

Compile with `-fsanitize=address` to catch buffer overflows and use-after-free at runtime:

```bash
gcc -g -fsanitize=address -Wall -Wextra program.c -o program
```

ASan instruments every memory access. On overflow, it reports the exact line and stack trace instead of silently corrupting memory.

## Exercises

### Exercise 1: Implement `strlcpy`

Implement `size_t strlcpy(char *dst, const char *src, size_t dstsize)` that:
- Copies up to `dstsize - 1` characters
- Always null-terminates
- Returns the length of `src` (for truncation detection)

### Exercise 2: Implement `strlcat`

Implement `size_t strlcat(char *dst, const char *src, size_t dstsize)` that:
- Appends `src` to `dst` safely
- Always null-terminates
- Returns the total length it tried to create

### Exercise 3: Exploit and Fix the Logger

The `logger.c` contains `sprintf(buf, user_input)`. Run it with `%s%s%s%s%s` as input to trigger a crash. Then fix it to use `snprintf(buf, sizeof(buf), "%s", user_input)`.

### Exercise 4: Run with ASan

Compile both vulnerable and fixed versions with `-fsanitize=address`. Observe how ASan catches the overflow vs the fixed version running cleanly.

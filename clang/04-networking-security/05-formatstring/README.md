# Module 4.05: Format String Attack

## Theory

### How `printf` Works

`printf` is a variadic function. In C, variadic functions push arguments onto the stack from right to left. `printf` uses the format string to determine how many arguments to pop and what to do with them.

```c
printf("Hello %s, you have %d messages\n", name, count);
```

The format string `"Hello %s, you have %d messages\n"` tells `printf` to:
1. Print "Hello "
2. Pop a `char*` from the stack, dereference it, print the string (%s)
3. Print ", you have "
4. Pop an `int` from the stack, print it (%d)
5. Print " messages\n"

### The Vulnerability

```c
printf(user_input);  // BAD
printf("%s", user_input);  // GOOD
```

If `user_input` contains format specifiers like `%x`, `%s`, or `%n`, `printf` will pop values from the stack as if they were passed as arguments.

### Format Specifiers

| Specifier | What it does |
|---|---|
| `%x` | Pop and print an int as hex |
| `%d` | Pop and print an int as decimal |
| `%s` | Pop a pointer, print the string it points to |
| `%n` | Pop a pointer, WRITE the number of chars printed so far to that address |
| `%hhn` | Pop a pointer, write only one byte |
| `%1234x` | Pad to 1234 characters (useful for controlling %n output count) |
| `%n$...` | Direct parameter access: access the n-th argument directly |

### Read Primitive

```c
printf("%x %x %x %x %x %x");  // Leak 6 ints from the stack
printf("%s");                  // Leak a string from wherever on the stack
```

### Write Primitive

`%n` writes the number of characters printed so far to an address popped from the stack. Combined with direct parameter access:

```c
printf("%1234x%6$n");  // Write 1234 to the address at position 6 on the stack
```

This lets you overwrite GOT entries to hijack function calls.

### C# Bridge

C# interpolated strings are type-safe:
```csharp
Console.WriteLine($"Hello {name}");  // Safe — compiler generates format string
Console.WriteLine(userInput);        // Safe — just prints the string
```

There is no `%n` equivalent in C#. C# `string.Format` doesn't allow arbitrary memory writes. The C# compiler prevents misuse of `Console.Write()` by checking the format string at compile time when used with `$""`.

## Exercises

1. **Leak stack data:** Run `vuln_fmt` with `%x.%x.%x.%x.%x.%x` and observe leaked stack values.
2. **Crash it:** Try `%s%s%s%s%s` — the %s dereferences invalid pointers and crashes.
3. **Direct parameter access:** Use `%6$p` to print a specific value from a known position.
4. **GOT overwrite:** Write an exploit that overwrites a GOT entry (e.g., `exit`) with the address of `win()`.
5. **Fix it:** Change `printf(user_input)` to `printf("%s", user_input)`.

# Module 1.02: Pointers & Memory Model

## C# Bridge

In C#, `ref` and `out` let you pass references safely. The runtime tracks every reference. You cannot forge a reference from an integer. You cannot accidentally read uninitialized memory.

C pointers are **raw memory addresses**. A pointer `int *p` is a variable whose value is a memory address. You can print it (`%p`), cast it from an integer, add to it, or subtract from it. No bounds checking, no null safety beyond your own discipline.

`Span<T>` in C# gives you safe pointer-like access. C gives you the actual pointer — and the footgun.

## Theory

### Memory as an Array of Bytes

Your program's memory is one giant byte-addressed array. Every byte has an address. A pointer holds one of those addresses.

```
Address:    0x1000  0x1001  0x1002  0x1003  0x1004  0x1005
Value:      [ 0x41   0x42   0x43   0x44   0x00   0x00   ... ]
```

### Address-of (`&`) and Dereference (`*`)

```c
int x = 42;
int *p = &x;   // p = address of x
printf("%d\n", *p);  // prints 42 — dereference
*p = 100;      // x is now 100
```

- `&x` = "address of x"
- `*p` = "the value at address p"

Think of `&` as "where does this live?" and `*` as "what lives at this address?"

### NULL Pointer

```c
int *p = NULL;
```

`NULL` is `((void*)0)`. In C# `null` for reference types throws `NullReferenceException`. In C, dereferencing `NULL` is **undefined behavior** — your program may crash silently, corrupt data, or work by accident. Always check:

```c
if (p != NULL) { *p = 42; }
```

### Pointer Arithmetic

When you add 1 to a pointer, it advances by `sizeof(*p)` bytes:

```c
int arr[4] = {10, 20, 30, 40};
int *p = arr;        // p points to arr[0]
p++;                 // now points to arr[1] (moved by 4 bytes)
printf("%d\n", *p);  // 20
```

`p + n` moves `n * sizeof(*p)` bytes forward. This is NOT like C# unsafe code where you must pin objects. There's no garbage collector moving things around — the address is stable.

### Array Decay

```c
int arr[5] = {1, 2, 3, 4, 5};
int *p = arr;   // arr "decays" to &arr[0]
```

`arr` is an array, but in most contexts it decays to a pointer to its first element. `arr[3]` is syntactic sugar for `*(arr + 3)`. Unlike C#, arrays do not know their own length. You must track it separately or use a sentinel value (like `\0` in strings).

### `void *` — The Generic Pointer

`void *` can point to any type, similar to `object` in C#. But you cannot dereference a `void *` — you must cast it first. `malloc()` returns `void *`.

```c
void *p = malloc(100);
int *ip = (int *)p;  // must cast before dereferencing
```

### Pointer to Pointer (`int **`)

Use `int **` when you need a function to modify a pointer parameter (like `ref` in C#):

```c
void allocate(int **pp, int n) {
    *pp = malloc(n * sizeof(int));  // modifies caller's pointer
}
```

### Common Pitfalls

1. **Uninitialized pointers**: `int *p; *p = 42;` — writing to a random address.
2. **Dangling pointers**: accessing memory after it's freed.
3. **Buffer overruns**: writing past the end of an array — no `IndexOutOfRangeException`.
4. **NULL dereference**: undefined behavior, not a clean `NullReferenceException`.

## Exercises

### Exercise 1: Reverse a String with Pointer Arithmetic

Implement `str_reverse(char *s)` that reverses the string in-place using ONLY pointer arithmetic (no `[]` brackets). Use two pointers: one at the start, one at the end. Swap characters as they move toward each other.

### Exercise 2: Split a String with Delimiter

Implement `str_split(char *s, char delim)` that splits a string by a delimiter and returns an array of tokens (as `char **`). Use `malloc` for the token array and for each token. Count delimiters first to know the array size.

### Exercise 3: Compare with C#

How is C# `string.Reverse()` different? In C#, strings are immutable; reversing creates a new string. In C, you can mutate the original. How does `string.Split()` handle memory differently from your C version?

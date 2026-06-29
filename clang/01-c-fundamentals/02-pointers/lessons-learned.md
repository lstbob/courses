# Lessons Learned: Pointers & Memory Model

Archive of Q&A from working through Module 1.02. Each section captures a question
and its answer, with concrete examples and C# contrasts where useful.

---

## 1. Command-Line Arguments

### Q: Why is `argv[0]` equal to `./hello`?

By convention, `argv[0]` is always the program name as it was invoked on the
command line. When you type `./hello`, the shell passes the string `"./hello"`
as `argv[0]`. That is why `argc` is always at least 1 — `argv[0]` always exists.

Arguments you type *after* the program name start at `argv[1]` and run through
`argv[argc - 1]`.

### Q: `argv` is declared as `char *argv[]` (an array of `char`). How does
`printf("%s", argv[n])` print the whole string instead of a single character?

`argv` is **not** an array of `char` — it is an array of **pointers** to `char`
(`char *`). Each `argv[i]` is a `char *` (a pointer) that points to the first
character of a null-terminated string. So `argv[0]` points to the start of
`"./hello\0"`, and `printf` with `%s` reads from that pointer until it hits the
`\0` terminator.

### Q: So the pointer is a character? Isn't it supposed to be an address like
`0x...`?

The pointer's **value** is indeed an address like `0x7ff...`. But `printf` with
`%s` does not print the pointer value — it **follows** that address and prints
the characters stored there until `\0`. To see the actual address, use `%p`:

```c
printf("address: %p\n", argv[0]);   /* prints 0x7ff... */
printf("string:  %s\n", argv[0]);   /* prints ./hello  */
```

---

## 2. The `&` Operator

### Q: What does `&` do in C?

Two uses:

- **Address-of (prefix):** `&x` yields the memory address of `x`.
  Example: `int *p = &x;` stores `x`'s address in the pointer `p`.
- **Bitwise AND (infix):** `a & b` ANDs the bits of two integers.
  Example: `5 & 3` -> `1`.

(`&&` is the logical AND used in conditions.)

### Q: If I write `int *p = &x;` where `int x = 1;`, does `p` store the pointer
(address) to where `x` lives on the stack/heap?

Yes — `p` stores the address of `x`. But for `int x = 1;` declared inside a
function, `x` lives on the **stack**, not the heap. The heap is only for memory
you explicitly allocate with `malloc`/`calloc`. (`p` itself is also a stack
variable holding that address.)

---

## 3. `malloc` vs `calloc`

### Q: What are the differences?

- **`malloc(size)`** — allocates `size` bytes, **uninitialized** (contains
  garbage values from whatever previously occupied that memory).
- **`calloc(n, size)`** — allocates `n * size` bytes and **zero-initializes**
  them. It also guards against `n * size` overflow.

Example: `malloc(10 * sizeof(int))` vs `calloc(10, sizeof(int))` — same total
size, but only `calloc` guarantees all zeros.

---

## 4. Array Size

### Q: Is `int arr[5]` 20 bytes because each int is 4 bytes (32 bits), so
5 x 4 = 20?

Yes. On most modern desktop/server platforms `sizeof(int) == 4` (32 bits), so
`int arr[5]` occupies `5 * 4 = 20` bytes. The catch: `sizeof(int)` is
*implementation-defined* — the C standard only guarantees it is *at least* 2
bytes. In practice you will see 4 on virtually every platform you touch (x86,
x64, ARM). That is why idiomatic C uses `sizeof(int)` rather than hardcoding
`4` — it adapts if you ever target something exotic. `sizeof(arr)` gives
`5 * sizeof(int) = 20`.

---

## 5. Dereferencing

### Q: What is meant by "dereferencing"?

Dereferencing = "follow this address, and read/write the value that lives
there."

- `*p` (read): go to the address stored in `p`, fetch the value at that
  location.
- `*p = 42` (write): go to the address stored in `p`, store `42` there.

Think of a pointer as a slip of paper with a house address on it. Reading the
slip = looking at the pointer's value (the address itself, e.g. `0x7fff...`).
*Dereferencing* = walking to that house and looking inside (or leaving
something there). In C# terms, it is what the runtime does implicitly when you
use a reference; in C you do it explicitly with `*`.

---

## 6. `size_t`

### Q: What is `size_t`?

`size_t` is an **unsigned** integer type (from `<stddef.h>`, pulled in via
`<stdlib.h>`) meant specifically for *sizes and counts*. Two key facts:

- It is the type `sizeof` returns, and the type `malloc` accepts.
- It is guaranteed wide enough to represent the size of the largest object the
  platform can address — so on a 64-bit system it is 64-bit. It can never be
  negative (unsigned), which makes sense for sizes.

Use it for array lengths, buffer sizes, and loop counters over arrays — never
`int` (which can overflow on large data and can go negative). In `str_split`,
`*count` is `size_t` precisely because a token count is a non-negative size.

### Q: How does `size_t` automatically map to the size of the other passed
argument?

It does **not**. `size_t` does zero automatic detection. It is just a *type
choice* for the length parameter, the way you would choose `int` vs `long`.

```c
void print_all(int *a, size_t n);   /* n's TYPE is size_t */
print_all(arr, 5);                  /* YOU, the caller, pass 5 manually */
```

`n` is an ordinary parameter. Its value (`5`) comes from the caller passing it
explicitly. `size_t` is only the conventional *type* for that value because
sizes are non-negative and can be large — it is the "right-shaped container" for
a length, not a magic length-finder. The entire problem array decay creates is
that the length is *lost*, so there is no auto-mapping: somebody must hand it
over. `size_t` just says "store that handover in a properly-sized unsigned
integer."

---

## 7. Array Decay (Deep Dive)

### Q: Why can't I just write `print_all(int[] a)`? Why pass a pointer?

Two things combine:

**(a) The compiler rewrites `int a[]` in a parameter list to `int *a`.** They
are literally the same declaration. You can even write `int a[5]` or
`int a[999]` — the number is *ignored* by the compiler for the first dimension.
It is purely cosmetic. The standard says a parameter of "array of T" type is
adjusted to "pointer to T."

**(b) Arrays cannot be passed by value in C.** There is no automatic copy of
the 20 bytes. What gets passed is the *decayed* pointer to element 0. So the
function receives 8 bytes (a pointer), not 20 bytes (the array). It has no idea
how long the array was — hence you must pass the length as a separate argument:

```c
void print_all(int *a, size_t n);   /* or int a[] — same thing */
```

C# arrays are objects on the heap with a `.Length` field; the reference carries
the length. C arrays are just raw contiguous bytes with no metadata, and decay
strips the only place the length lived (the type `int[5]`).

### Q: What do you mean by "even if you write the brackets you get a pointer"?
So I can pass `int[] a` and then pass `int[5] b = {1,2,3,4,5}` to a function
like `printint(int[] a)` and it still passes the reference to `b`?

Yes, exactly. The compiler rewrites `int a[]` in a parameter list to `int *a`.
So:

```c
void printint(int a[]) {            /* really: int *a */
    sizeof(a);                       /* 8 — it's a pointer, NOT 20 */
}
int b[5] = {1, 2, 3, 4, 5};         /* C uses braces, not [1,2,3,4,5] */
printint(b);                         /* b decays to &b[0]; function gets 8 bytes */
```

The function receives one pointer (the address of `b`'s first element), not the
20-byte array. It has no way to know the length was 5. (Array initializer
syntax in C is `{1,2,3,4,5}`, not `[1,2,3,4,5]` — that bracket-list form is not
valid C.)

### Q: Does decay only happen when passing, and not locally with `sizeof(arr)`?

Decay happens in **most** expression contexts. It does **NOT** happen in exactly
three:

| Context | Stays a real array? | Example |
|---|---|---|
| `sizeof(arr)` | yes | gives `20` |
| `&arr` | yes | gives `int (*)[5]`, pointer to whole array |
| `char s[] = "hi";` (init) | yes | copies bytes into the array |

Everywhere else — assigning to a pointer, passing to a function, using in
arithmetic, indexing — the name `arr` decays to `&arr[0]`.

```c
int arr[5];
size_t n = sizeof(arr);   /* 20 — NO decay (sizeof is an exception) */
int *p = arr;             /* decay happens here — p is just a pointer */
size_t m = sizeof(p);     /* 8 — p is a pointer, not an array */
```

The rule is about the *operator*, not the scope. `sizeof` is special;
everything else decays.

### Q: Why those specific 3 cases keep the length? And how does `&arr` "know"
it's 20 bytes if it is just an address?

The unifying principle: **array length in C is a compile-time concept attached
to the *type*, never runtime metadata.** The compiler tracks that `arr` has
type `int[5]`. The general decay rule converts an array *value expression* to a
pointer (throwing away the `5` from the type). The three exceptions are all
places where the standard says "do not do that value conversion — use the type
directly."

- **`sizeof(arr)`** — `sizeof` is a *type-level* inquiry, an "unevaluated
  operand." It asks "how many bytes does this type occupy?" If decay fired here,
  every `sizeof(array)` would yield 8 (pointer size), which is useless. So
  `sizeof` is exempted to operate on the real type `int[5]` -> 20.
- **`&arr`** — address-of yields a pointer to the *whole array*, type
  `int (*)[5]`, NOT `int *`. If decay happened first, you would be taking the
  address of a temporary pointer (`int **`), which is wrong. The exemption
  preserves the array type.
- **`char s[] = "hi";`** — this is a *definition*, not a value use, so decay (a
  value-level rule) does not engage.

The address **value** of `&arr`, `&arr[0]`, and `arr` (after decay) is
identical — same bits. What differs is the **type**:

| Expression | Value | Type |
|---|---|---|
| `arr` (decayed) | `0x7fff...` | `int *` |
| `&arr[0]` | `0x7fff...` | `int *` |
| `&arr` | `0x7fff...` | `int (*)[5]` |

`int (*)[5]` says "points to an array of 5 ints," so the compiler knows
`sizeof(*(&arr))` == `sizeof(int[5])` == 20. The "20" lives in the *type* at
compile time, not in the address at runtime. At runtime there are just 20 bytes
of memory; nothing records "I am 20 long."

### Q: What does "copies bytes into the array" mean for `char s[] = "hi";`?

A string literal `"hi"` is itself an array — a `char[3]` (`'h'`, `'i'`, `'\0'`)
stored in **read-only memory** (the `.rodata` section of your binary). When you
write:

```c
char s[] = "hi";
```

you are **defining a brand-new local array `s`** and asking the compiler to
size it from its initializer. The result: `s` is `char[3]`, and the *bytes*
`'h'`, `'i'`, `'\0'` are **copied from the read-only literal into `s`'s own
storage on the stack.** You now hold a writable, independent duplicate:

```
.rodata (read-only):   [ h | i | \0 ]   <- the literal
stack (writable):  s:  [ h | i | \0 ]   <- your copy
```

`s[0] = 'H';` is fine — you are modifying your own stack bytes.

Contrast with the decayed-pointer form:

```c
char *t = "hi";      /* t points directly at the read-only literal — NO copy */
t[0] = 'H';          /* undefined behavior: writing to read-only memory */
```

So "copies bytes into the array" means: the literal's characters are
**duplicated into the new array's own memory**, giving you a writable copy you
own. This is an *initialization* (defining a new variable), not an assignment or
value-producing expression, which is why the array-decay rule — which governs
value conversion — does not fire here.

---

## 8. Pointer Size

### Q: Why is a pointer 64 bits (8 bytes)?

A pointer's size reflects the **width of the machine's address space**, not what
it points to. On a 64-bit CPU, memory addresses are 64 bits wide, so a pointer
must be 64 bits (8 bytes) to hold a full address. On a 32-bit platform,
addresses are 32 bits, so pointers are 4 bytes.

The pointer's size is independent of its target type:

```c
sizeof(int *)        == 8   /* on 64-bit */
sizeof(char *)       == 8
sizeof(struct Foo *) == 8
```

They are all 8 bytes because they all do the same job: store one address. The
`int`/`char`/`struct` part is just a *promise about what lives there* (how many
bytes to read on dereference, how to do arithmetic) — it does not change the
pointer's own storage size. `int *` and `char *` differ in *type*, not in
*size*.

---

## 9. `void *` — The Generic Pointer (Deep Dive)

`void *` is a pointer that carries an address but *deliberately discards the
type* of what is there. It is "I have an address, but I am not telling you what
lives there."

**Why you cannot dereference it:** to read `*p`, the compiler needs to know how
many bytes to fetch and what alignment they have. `void` has no size
(`sizeof(void)` is invalid in standard C) and no alignment, so `*p` is
meaningless and will not compile. You must cast to a concrete type first so the
compiler knows the byte-width and how to interpret the bits.

**Pointer arithmetic on `void *` is a trap:** `p++` on a `void *` is *not*
standard C (it is a GCC/Clang extension that moves 1 byte). If you mean
"advance by one int", cast first: `int *ip = p; ip++;`.

**Why `malloc` returns `void *`:** `malloc` just hands you `n` raw bytes — it
has no idea whether you will store ints, structs, or chars. Returning `void *`
makes it type-agnostic. In C (unlike C++), you can assign `void *` to any
`T *` **without** a cast, so `char *tokens = malloc(20);` is legal and
idiomatic. The explicit `(char *)` cast is stylistic.

**The C# contrast (important):** the README compares `void *` to C# `object`,
but they are fundamentally different:

- `object` is a *real type* — boxed values carry runtime type info
  (`GetType()`, `is` checks). A bad cast throws `InvalidCastException`.
- `void *` carries **zero** runtime type info. A wrong cast
  (`float *fp = (float *)some_int_pointer`) compiles silently and reinterprets
  the bits — no exception, just garbage data or a misaligned access crash.

So `void *` is closer to C# `unsafe void*` than to `object`. There is no safety
net; the cast is a promise *you* make to the compiler.

---

## 10. Common Pitfalls (Deep Dive)

### (1) Uninitialized pointers — `int *p; *p = 42;`

`p` is a local variable holding a *random* address (whatever garbage was on the
stack). Writing `*p = 42` scribbles `42` at that unknown address. Outcome is
undefined: it might seem to work, might corrupt another variable, might
segfault. In C#, a reference field defaults to `null` and the runtime catches
the dereference; C gives you nothing. **Fix:** always initialize —
`int *p = NULL;` or `int *p = &x;`.

### (2) Dangling pointers — using memory after `free`

```c
int *p = malloc(sizeof(int));
free(p);
*p = 42;      /* p still holds the old address — use-after-free */
```

After `free`, the bytes may be handed back out by a future `malloc`. Writing
through `p` now stomps on whatever new occupant lives there — a classic source
of impossible-to-reproduce corruption. C# has no analogue (the GC will not
collect while a reference exists). **Fix:** `free(p); p = NULL;` so any later
accidental use at least crashes cleanly on a NULL deref instead of silently
corrupting.

### Q: If I call `free(p)`, isn't it supposed to free that address? Why does
`*p` still hold the address?

`free` frees the *pointed-to* memory; it does **NOT** touch the pointer
variable `p`.

```
Stack                          Heap
------                         ----
p:  [ 0x5000 ]  ----->  0x5000: [ ..freed memory.. ]
```

- `p` is a local variable **on the stack**. Its job is to hold an address
  (here `0x5000`).
- `malloc` gave you bytes **on the heap** starting at `0x5000`.
- `free(p)` tells the allocator: "I am done with the heap block at `0x5000`;
  you can reuse it." That is all. It operates on the *target* of `p`, not on
  `p` itself.
- `p` still contains `0x5000` afterward — `free` never writes to `p`. The
  pointer's bits are unchanged.

So after `free(p)`:

- The **address** `p` holds is the same (`0x5000`).
- The **status** of the memory *at* that address changed from "yours, allocated"
  to "not yours, freed."

That is why `*p = 42` after `free` is a use-after-free: you are writing through
a valid-looking address to memory you no longer own. The allocator may have
already handed `0x5000` to a different `malloc` call; your write corrupts the
new occupant.

One clarification: `malloc` returns **heap** memory, not stack. `p` (the pointer
variable) lives on the stack; the address `p` *holds* points into the heap.
After `free`, `p` still holds that heap address — it is now a **dangling
pointer**. The standard idiom:

```c
free(p);
p = NULL;   /* now any accidental *p crashes cleanly on a NULL deref */
```

`free(NULL)` is also a legal no-op, so this pattern is always safe to call
twice.

### (3) Buffer overruns — writing past the array end

```c
int arr[5];
arr[10] = 7;   /* no IndexOutOfRangeException — just writes 20 bytes past the end */
```

C does no bounds checking. You can overwrite adjacent stack variables, the
return address, or heap metadata. This is the root cause of most security
vulnerabilities (buffer overflow exploits). The only protection is a crash *if*
you are lucky enough to hit an unmapped page. **Fix:** always pass lengths
around and check them, or use functions with bounded variants (`strncpy`,
`snprintf`).

### (4) NULL dereference — `*p` when `p == NULL`

In C#, this is a clean `NullReferenceException` you can catch. In C,
dereferencing NULL is **undefined behavior** — on most OSes it segfaults
(because page 0 is unmapped), but the language makes *no guarantee*. It could
"work" on a platform where address 0 is readable. **Fix:** the guard
`if (p != NULL) { *p = 42; }`. The solution code follows this discipline —
`str_reverse` checks `if (s == NULL) return;` and `str_split` checks
`if (s == NULL || count == NULL) return NULL;`.

---

## Unifying Theme

C's memory model trades safety for control. Array decay, `void *`, and the
pitfalls all stem from the same fact — **the compiler trusts you completely and
tracks nothing at runtime.** The discipline (sentinels, length-passing,
NULL-init, free-then-NULL, bounds checks) is the tax you pay for that control.

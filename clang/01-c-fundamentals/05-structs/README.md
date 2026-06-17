# Module 1.05: Structs & Binary Layout

## C# Bridge

C# `struct` is a value type that can have methods, properties, interfaces, `readonly` modifiers, and `this`. C's `struct` is just a memory layout — a way to name a group of fields that occupy contiguous memory.

`[StructLayout(LayoutKind.Sequential, Pack=1)]` in C# controls struct layout for interop. In C, you control layout by default — every field is at a predictable offset from the struct base. But the compiler may insert **padding** between fields for alignment. You must use compiler extensions (`__attribute__((packed))`) to remove it for wire formats.

C# has `BitVector32`, `Enum` with `[Flags]`. C has bitfields — fields that occupy a specific number of bits within a machine word.

## Theory

### Struct Basics

```c
struct Point {
    int x;
    int y;
};

struct Point p;
p.x = 10;
p.y = 20;
```

`typedef` creates an alias so you don't need `struct` everywhere:

```c
typedef struct {
    int x;
    int y;
} Point;

Point p = {10, 20};
```

### Padding and Alignment

The compiler aligns fields to their natural alignment boundary:
- `char`: 1 byte
- `short`: 2 bytes
- `int`: 4 bytes
- `long`/`pointer`: 8 bytes

```c
struct Example {
    char c;      // offset 0
    int i;       // offset 4 (3 bytes padding before!)
    short s;     // offset 8
};
// sizeof(struct Example) == 12 (not 7!)
```

The struct is padded to ensure proper alignment for each field. Rearranging fields can save space:

```c
struct Better {
    int i;       // offset 0
    short s;     // offset 4
    char c;      // offset 6
};
// sizeof(struct Better) == 8 (saved 4 bytes!)
```

### `offsetof` Macro

`offsetof(struct, field)` returns the byte offset of a field within a struct:

```c
#include <stddef.h>
offsetof(struct Example, i);  // 4
```

### Packed Structs

For wire formats (network packets, file headers), padding is wrong — you need exact byte layout:

```c
struct __attribute__((packed)) PacketHeader {
    uint16_t length;     // 2 bytes
    uint32_t sequence;   // 4 bytes
    uint8_t  flags;      // 1 byte
    // Without packed: total = 8 (2 + 2 padding + 4 + 1 + 1 padding)
    // With packed: total = 7
};
```

`__attribute__((packed))` tells GCC to remove all padding. This is a GCC extension, not standard C. Disaligned access is slower and may crash on some architectures (ARM, for example).

### Bitfields

For packing multiple small values into one word:

```c
struct __attribute__((packed)) Flags {
    unsigned int ready : 1;
    unsigned int error : 1;
    unsigned int mode  : 2;  // 0-3
    unsigned int id    : 4;  // 0-15
};
// Total: 8 bits = 1 byte
```

Bitfields are implementation-defined in C — order, alignment, and padding vary by compiler. For portable wire formats, use manual bit shifting.

### Endianness

Network protocols use big-endian (network byte order). x86 uses little-endian. Convert with:

```c
#include <arpa/inet.h>
uint32_t htonl(uint32_t hostlong);   // host → network (32-bit)
uint16_t htons(uint16_t hostshort);  // host → network (16-bit)
uint32_t ntohl(uint32_t netlong);    // network → host
uint16_t ntohs(uint16_t netshort);   // network → host
```

### Struct Overlay (Type Punning)

Casting a byte buffer to a struct pointer is common in low-level code:

```c
char raw[14];
struct EthHeader *hdr = (struct EthHeader *)raw;
// Access hdr->dest, hdr->src, hdr->type directly
```

This works only if: (1) the struct is packed, (2) the buffer is properly aligned, (3) strict aliasing rules are handled (use `-fno-strict-aliasing` or memcpy).

## Exercises

### Exercise 1: Define an Ethernet Header

```c
struct EthHeader {
    uint8_t  dest[6];     // destination MAC
    uint8_t  src[6];      // source MAC
    uint16_t type;        // EtherType (0x0800 = IPv4, 0x86DD = IPv6)
} __attribute__((packed));
```

### Exercise 2: Parse Raw Bytes

Given a byte buffer containing a raw Ethernet frame, cast it to your struct, then print the destination MAC and EtherType (converting to host byte order).

### Exercise 3: Handle Endianness

Fill in a packet struct with values, serialize it to bytes, then deserialize and verify fields are correctly converted from network to host byte order.

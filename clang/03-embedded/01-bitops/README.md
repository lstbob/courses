# Module 3.01: Fixed-Width Types & Bit Manipulation

## C# Bridge

In C#, `int` is **always** 32-bit and `long` is always 64-bit. The C# specification guarantees these sizes. In C, `int` is platform-dependent:

| Platform | `int` size | `long` size | `pointer` size |
|----------|-----------|-------------|----------------|
| 8-bit AVR | 16-bit     | 32-bit      | 16-bit         |
| 32-bit ARM | 32-bit    | 32-bit      | 32-bit         |
| 64-bit x86 | 32-bit    | 64-bit      | 64-bit         |

C# `BitConverter` has no direct C equivalent. You must manually assemble/disassemble bytes.

## Theory

### Fixed-Width Types (`<stdint.h>`)

C99 introduced exact-width integer types:

```c
#include <stdint.h>

uint8_t  a;  // exactly 8 bits, unsigned
int16_t  b;  // exactly 16 bits, signed
uint32_t c;  // exactly 32 bits, unsigned
uint64_t d;  // exactly 64 bits, unsigned
```

These typedefs resolve to the correct underlying type for each platform. Always use them for:
- Hardware registers
- Serialized data formats (network protocols, file formats)
- Portable CRC/checksum code
- Any code that assumes a specific width

### Format Specifiers (`<inttypes.h>`)

Since `uint32_t` may be `unsigned int` or `unsigned long`, you cannot portably use `%u` or `%lu`. Use format macros:

```c
#include <inttypes.h>

uint32_t val = 42;
printf("Value = %" PRIu32 "\n", val);   // decimal
printf("Hex   = 0x%08" PRIX32 "\n", val); // uppercase hex
printf("Hex   = 0x%08" PRIx32 "\n", val); // lowercase hex

int64_t neg = -100;
printf("Signed: %" PRId64 "\n", neg);
```

### Bitwise Operators

| Operator | Name         | C# equivalent |
|----------|--------------|----------------|
| `&`      | AND          | `&`            |
| `\|`     | OR           | `\|`           |
| `^`      | XOR          | `^`            |
| `~`      | NOT (complement) | `~`         |
| `<<`     | Left shift   | `<<`           |
| `>>`     | Right shift  | `>>`           |

In C, right-shift of a signed type is **implementation-defined** (arithmetic vs logical). Right-shift of unsigned is always logical (zero-fill).

### CRC-32

CRC-32 uses polynomial division in GF(2). The IEEE 802.3 polynomial is `0xEDB88320` (reflected). A table-driven implementation pre-computes 256 remainder values for each possible byte:

```
For each byte:
  crc = (crc >> 8) ^ table[(crc ^ byte) & 0xFF]
```

### Endianness

Little-endian: least significant byte first (x86, most ARM).
Big-endian: most significant byte first (network byte order).

```c
// Manual byte swap (for illustration)
uint32_t swap32(uint32_t val) {
    return (val << 24) | ((val & 0xFF00) << 8) |
           ((val >> 8) & 0xFF00) | (val >> 24);
}

// Or use compiler built-in:
uint32_t swapped = __builtin_bswap32(val);
```

## Exercises

1. **Implement CRC-32 table generation** — Write `crc32_init()` that builds the 256-entry lookup table for polynomial `0xEDB88320`.
2. **Implement CRC-32 calculation** — Write `crc32_update()` that processes a buffer byte-by-byte using the table.
3. **Test with known values** — Verify that `"123456789"` produces CRC-32 `0xCBF43926`.
4. **Add naive (bit-by-bit) version** — Implement `crc32_naive()` for comparison.
5. **Add byte swapping** — Write `swap32()` and test it.
6. **`_Generic` selection** — Write a type-generic `print_hex()` macro that dispatches on integer type.

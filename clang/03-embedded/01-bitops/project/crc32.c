#include <stdint.h>
#include <stddef.h>
#include <stdio.h>

#define CRC32_POLY 0xEDB88320

// TODO: Declare the lookup table (static, 256 entries)

// TODO: Implement crc32_init()
// Generate the CRC-32 lookup table from the polynomial.
// For each byte value 0..255, compute its CRC-32 remainder.
void crc32_init(void)
{
    // TODO: For i in 0..255
    //   crc = i
    //   for bit in 0..7:
    //     if crc & 1: crc = (crc >> 1) ^ CRC32_POLY
    //     else:        crc >>= 1
    //   table[i] = crc
}

// TODO: Implement crc32_update()
// Compute CRC-32 over 'len' bytes of 'data'.
// Use the lookup table for byte-at-a-time calculation.
uint32_t crc32_update(const uint8_t *data, size_t len)
{
    // TODO: crc = 0xFFFFFFFF
    // for each byte:
    //   index = (crc ^ byte) & 0xFF
    //   crc = (crc >> 8) ^ table[index]
    // return crc ^ 0xFFFFFFFF
    (void)data; (void)len;
    return 0;
}

// ============================================================
// Test harness
// ============================================================

int main(void)
{
    crc32_init();

    const uint8_t test[] = "123456789";
    uint32_t crc = crc32_update(test, sizeof(test) - 1);

    printf("CRC-32 of \"123456789\" = 0x%08" PRIX32 "\n", crc);
    printf("Expected               0x"CBF43926"\n");

    // TODO: Print PASS or FAIL based on comparison

    return 0;
}

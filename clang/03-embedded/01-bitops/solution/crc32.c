#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <inttypes.h>

#define CRC32_POLY 0xEDB88320

static uint32_t table[256];
static int table_ready = 0;

void crc32_init(void)
{
    for (uint32_t i = 0; i < 256; i++) {
        uint32_t crc = i;
        for (int bit = 0; bit < 8; bit++) {
            if (crc & 1)
                crc = (crc >> 1) ^ CRC32_POLY;
            else
                crc >>= 1;
        }
        table[i] = crc;
    }
    table_ready = 1;
}

uint32_t crc32_update(const uint8_t *data, size_t len)
{
    if (!table_ready) crc32_init();

    uint32_t crc = 0xFFFFFFFF;
    for (size_t i = 0; i < len; i++) {
        uint8_t index = (crc ^ data[i]) & 0xFF;
        crc = (crc >> 8) ^ table[index];
    }
    return crc ^ 0xFFFFFFFF;
}

// Naive bit-by-bit version (no lookup table)
uint32_t crc32_naive(const uint8_t *data, size_t len)
{
    uint32_t crc = 0xFFFFFFFF;
    for (size_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (int bit = 0; bit < 8; bit++) {
            if (crc & 1)
                crc = (crc >> 1) ^ CRC32_POLY;
            else
                crc >>= 1;
        }
    }
    return crc ^ 0xFFFFFFFF;
}

uint32_t swap32(uint32_t val)
{
    return (val << 24) |
           ((val & 0x0000FF00) << 8) |
           ((val & 0x00FF0000) >> 8) |
           (val >> 24);
}

int main(void)
{
    crc32_init();

    const uint8_t test[] = "123456789";
    uint32_t crc_table = crc32_update(test, sizeof(test) - 1);
    uint32_t crc_naive = crc32_naive(test, sizeof(test) - 1);
    uint32_t expected  = 0xCBF43926;

    printf("CRC-32 (table) of \"123456789\" = 0x%08" PRIX32 "\n", crc_table);
    printf("CRC-32 (naive) of \"123456789\" = 0x%08" PRIX32 "\n", crc_naive);
    printf("Expected                       = 0x%08" PRIX32 "\n", expected);

    if (crc_table == expected && crc_naive == expected)
        printf("PASS\n");
    else
        printf("FAIL\n");

    printf("\nByte-swap tests:\n");
    uint32_t val = 0x12345678;
    uint32_t swapped = swap32(val);
    printf("0x%08" PRIX32 " -> 0x%08" PRIX32 "\n", val, swapped);

    return 0;
}

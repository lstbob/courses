#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <errno.h>

#define BYTES_PER_LINE 16

void print_line(unsigned long offset, const unsigned char *buf, size_t count)
{
    printf("%08lx  ", offset);

    for (size_t i = 0; i < BYTES_PER_LINE; i++) {
        if (i < count) {
            printf("%02x ", buf[i]);
        } else {
            printf("   ");
        }
        if (i == 7) {
            putchar(' ');
        }
    }

    printf(" |");
    for (size_t i = 0; i < count; i++) {
        putchar(isprint(buf[i]) ? buf[i] : '.');
    }
    for (size_t i = count; i < BYTES_PER_LINE; i++) {
        putchar(' ');
    }
    printf("|\n");
}

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        fprintf(stderr, "Error opening '%s': %s\n", argv[1], strerror(errno));
        return 1;
    }

    unsigned char buf[BYTES_PER_LINE];
    unsigned long offset = 0;
    size_t nread;

    while ((nread = fread(buf, 1, BYTES_PER_LINE, fp)) > 0) {
        print_line(offset, buf, nread);
        offset += nread;
    }

    if (ferror(fp)) {
        fprintf(stderr, "Error reading file: %s\n", strerror(errno));
        fclose(fp);
        return 1;
    }

    fclose(fp);
    return 0;
}

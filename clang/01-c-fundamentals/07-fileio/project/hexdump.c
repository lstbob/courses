#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <errno.h>

#define BYTES_PER_LINE 16

// TODO: Print a hex dump line
//       Format: "XXXXXXXX  XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX  |AAAAAAAAAAAAAAAA|"
//       8 hex digits offset, 16 hex bytes, 2 spaces, 16 ASCII chars, pipe-delimited
void print_line(unsigned long offset, const unsigned char *buf, size_t count)
{
    // TODO: Print offset in 8-digit hex

    // TODO: Print 16 hex bytes (or spaces for padding if count < 16)

    // TODO: Print ASCII representation (. for non-printable)
}

int main(int argc, char *argv[])
{
    // TODO: Check command-line argument
    //       Usage: ./hexdump <filename>

    // TODO: Open file in binary mode ("rb")
    FILE *fp = NULL;
    // TODO

    // TODO: Read 16 bytes at a time, print each line
    //       Track offset for each line

    // TODO: Handle errors

    // TODO: Close file
    return 0;
}

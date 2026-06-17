#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define BUFSIZE 4096

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <output_file>\n", argv[0]);
        return 1;
    }

    // TODO: Open output file with O_WRONLY | O_CREAT | O_TRUNC, mode 0644

    // TODO: Loop: read from stdin into buffer

    // TODO: Write buffer to stdout

    // TODO: Write buffer to output file

    // TODO: Close output file

    return 0;
}

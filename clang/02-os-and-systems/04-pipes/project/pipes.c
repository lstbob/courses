#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <errno.h>

int main(void) {
    // TODO: Create two pipes (parent→child, child→parent)

    // TODO: Fork

    // TODO: Parent - close unused ends, write "ping", read "pong"

    // TODO: Child - close unused ends, read "ping", write "pong"

    return 0;
}

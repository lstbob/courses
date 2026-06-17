#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <command> [args...]\n", argv[0]);
        return 1;
    }

    // TODO: Fork a child process

    // TODO: In the child, execvp the command

    // TODO: In the parent, waitpid for the child

    // TODO: Print exit status (normal exit or signal)

    return 0;
}

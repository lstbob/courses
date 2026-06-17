#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <signal.h>
#include <errno.h>

#define MAX_LINE 1024
#define MAX_ARGS 64
#define MAX_COMMANDS 16

// TODO: Parse a line into commands separated by pipes
// TODO: Detect > and < redirections
// TODO: Fork and exec each command, connecting pipes
// TODO: Handle cd built-in
// TODO: Handle SIGINT gracefully

int main(void) {
    char line[MAX_LINE];

    // TODO: Install SIGINT handler (just set flag or ignore)

    while (1) {
        printf("$ ");
        fflush(stdout);

        if (!fgets(line, sizeof(line), stdin)) {
            printf("\n");
            break;
        }

        line[strcspn(line, "\n")] = '\0';

        if (strcmp(line, "exit") == 0) {
            break;
        }

        if (line[0] == '\0') {
            continue;
        }

        // TODO: Parse line into commands (split by |)

        // TODO: Check for cd built-in

        // TODO: Execute pipeline

        // TODO: Wait for all children
    }

    return 0;
}

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <errno.h>

// TODO: Declare volatile sig_atomic_t flag for shutdown

// TODO: SIGINT handler - set shutdown flag

// TODO: SIGCHLD handler - reap children with waitpid WNOHANG

int main(void) {
    // TODO: Install SIGINT handler using sigaction

    // TODO: Install SIGCHLD handler using sigaction

    // TODO: Main loop: fork child, sleep, print ".", check shutdown flag

    printf("\nShutting down...\n");
    return 0;
}

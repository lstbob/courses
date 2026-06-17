#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <errno.h>

static volatile sig_atomic_t shutdown_flag = 0;

static void handle_sigint(int sig) {
    (void)sig;
    shutdown_flag = 1;
}

static void handle_sigchld(int sig) {
    (void)sig;
    for (;;) {
        int status;
        pid_t pid = waitpid(-1, &status, WNOHANG);
        if (pid <= 0) break;
    }
}

int main(void) {
    struct sigaction sa_int = {0};
    sa_int.sa_handler = handle_sigint;
    sa_int.sa_flags = SA_RESTART;
    sigemptyset(&sa_int.sa_mask);
    if (sigaction(SIGINT, &sa_int, NULL) == -1) {
        perror("sigaction SIGINT");
        return 1;
    }

    struct sigaction sa_chld = {0};
    sa_chld.sa_handler = handle_sigchld;
    sigemptyset(&sa_chld.sa_mask);
    if (sigaction(SIGCHLD, &sa_chld, NULL) == -1) {
        perror("sigaction SIGCHLD");
        return 1;
    }

    while (!shutdown_flag) {
        pid_t pid = fork();
        if (pid == -1) {
            perror("fork");
            continue;
        }
        if (pid == 0) {
            sleep(3);
            _exit(0);
        }
        for (int i = 0; i < 6; i++) {
            if (shutdown_flag) break;
            printf(".");
            fflush(stdout);
            usleep(500000);
        }
    }

    printf("\nShutting down...\n");
    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <errno.h>

int main(void) {
    int to_child[2], to_parent[2];
    if (pipe(to_child) == -1 || pipe(to_parent) == -1) {
        perror("pipe");
        return 1;
    }

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        close(to_child[1]);
        close(to_parent[0]);

        char buf[64];
        ssize_t n = read(to_child[0], buf, sizeof(buf) - 1);
        if (n == -1) {
            perror("child read");
            _exit(1);
        }
        buf[n] = '\0';
        printf("Child received: %s\n", buf);

        const char *pong = "pong";
        if (write(to_parent[1], pong, strlen(pong)) == -1) {
            perror("child write");
            _exit(1);
        }

        close(to_child[0]);
        close(to_parent[1]);
        _exit(0);
    }

    close(to_child[0]);
    close(to_parent[1]);

    const char *ping = "ping";
    if (write(to_child[1], ping, strlen(ping)) == -1) {
        perror("parent write");
        return 1;
    }

    char buf[64];
    ssize_t n = read(to_parent[0], buf, sizeof(buf) - 1);
    if (n == -1) {
        perror("parent read");
        return 1;
    }
    buf[n] = '\0';
    printf("Parent received: %s\n", buf);

    close(to_child[1]);
    close(to_parent[0]);

    int status;
    waitpid(pid, &status, 0);

    return 0;
}

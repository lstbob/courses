#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define BUFSIZE 4096

static ssize_t xread(int fd, void *buf, size_t count) {
    ssize_t n;
    do {
        n = read(fd, buf, count);
    } while (n == -1 && errno == EINTR);
    return n;
}

static ssize_t xwrite(int fd, const void *buf, size_t count) {
    const char *p = buf;
    size_t remaining = count;
    while (remaining > 0) {
        ssize_t n = write(fd, p, remaining);
        if (n == -1) {
            if (errno == EINTR) continue;
            return -1;
        }
        p += n;
        remaining -= n;
    }
    return count;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <output_file>\n", argv[0]);
        return 1;
    }

    int out_fd = open(argv[1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (out_fd == -1) {
        perror("open");
        return 1;
    }

    char buf[BUFSIZE];
    for (;;) {
        ssize_t n = xread(STDIN_FILENO, buf, sizeof(buf));
        if (n == -1) {
            perror("read");
            close(out_fd);
            return 1;
        }
        if (n == 0) break;

        if (xwrite(STDOUT_FILENO, buf, n) == -1) {
            perror("write stdout");
            close(out_fd);
            return 1;
        }
        if (xwrite(out_fd, buf, n) == -1) {
            perror("write file");
            close(out_fd);
            return 1;
        }
    }

    if (close(out_fd) == -1) {
        perror("close");
        return 1;
    }

    return 0;
}

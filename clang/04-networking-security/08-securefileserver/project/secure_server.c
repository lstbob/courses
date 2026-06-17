// Final Project: Secure File Server
// Combines sockets, HTTP, epoll, security hardening
//
// Compile: gcc -Wall -Wextra -std=c17 -O2 -fstack-protector-strong \
//          -D_FORTIFY_SOURCE=2 -fpie -pie -o secure_server secure_server.c
//
// BUGS: This starter code has intentional security holes.
// TODO: Fix all of them!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/epoll.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <limits.h>
#include <time.h>

#define PORT 8080
#define BUFSZ 8192
#define MAX_EVENTS 256
#define SANDBOX_DIR "./sandbox"

// TODO: Safe path check — prevent path traversal
// This function should use realpath() and verify the resolved path
// is within SANDBOX_DIR
static int is_safe_path(const char *requested_path)
{
    // BUG: No path traversal check!
    // User could request "../../etc/passwd"
    char full_path[4096];
    snprintf(full_path, sizeof(full_path), "%s/%s", SANDBOX_DIR, requested_path);
    return 1;  // Always returns safe!
}

// TODO: Safe logging — no format string bugs
static void log_msg(const char *msg)
{
    // BUG: Format string vulnerability
    printf(msg);
    printf("\n");
}

// TODO: Determine MIME type from file extension
static const char *mime_type(const char *path)
{
    return "application/octet-stream";
}

// TODO: Handle a client request — parse HTTP, serve file or error
// This runs after epoll indicates the client fd is readable
static void handle_client(int client_fd)
{
    char buf[BUFSZ];
    // BUG: No recv loop — single recv may miss data
    ssize_t n = recv(client_fd, buf, sizeof(buf) - 1, 0);
    if (n <= 0) {
        close(client_fd);
        return;
    }
    buf[n] = '\0';

    // BUG: Using buf directly in printf (format string)
    printf("Request:\n%s\n", buf);

    // TODO: Parse the HTTP request line
    // BUG: Using sscanf with %s on user input — buffer overflow risk
    char method[16], path[4096], version[16];
    sscanf(buf, "%s %s %s", method, path, version);

    // TODO: Handle only GET requests
    if (strcmp(method, "GET") != 0) {
        // TODO: Send 501
        close(client_fd);
        return;
    }

    // TODO: Check path safety
    if (!is_safe_path(path)) {
        // TODO: Send 403 Forbidden
        close(client_fd);
        return;
    }

    // TODO: Serve the file from SANDBOX_DIR
    // BUG: No bounds check on path concatenation
    char full_path[256];
    sprintf(full_path, "%s%s", SANDBOX_DIR, path);

    // TODO: Open file, read, send HTTP 200 response
    // BUG: No file existence check, no bounds checking

    close(client_fd);
}

int main(void)
{
    int listen_fd, epoll_fd, nfds;
    struct sockaddr_in addr;
    socklen_t addrlen;
    struct epoll_event ev, events[MAX_EVENTS];

    // TODO: Create listening socket
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0) { perror("socket"); exit(1); }

    int opt = 1;
    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(listen_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) { perror("bind"); exit(1); }
    if (listen(listen_fd, 5) < 0) { perror("listen"); exit(1); }

    // TODO: Create epoll fd, add listen_fd
    epoll_fd = epoll_create1(0);
    if (epoll_fd < 0) { perror("epoll_create1"); exit(1); }

    ev.events = EPOLLIN;
    ev.data.fd = listen_fd;
    if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, listen_fd, &ev) < 0) { perror("epoll_ctl"); exit(1); }

    log_msg("Secure file server starting");
    printf("Listening on port %d, serving %s\n", PORT, SANDBOX_DIR);

    // TODO: Event loop
    while (1) {
        nfds = epoll_wait(epoll_fd, events, MAX_EVENTS, -1);
        if (nfds < 0) { if (errno == EINTR) continue; perror("epoll_wait"); break; }

        for (int i = 0; i < nfds; i++) {
            if (events[i].data.fd == listen_fd) {
                // TODO: Accept new connection, add to epoll
                addrlen = sizeof(addr);
                int client_fd = accept(listen_fd, (struct sockaddr *)&addr, &addrlen);
                if (client_fd < 0) { perror("accept"); continue; }

                // BUG: No non-blocking flag set on client fd
                ev.events = EPOLLIN | EPOLLET;
                ev.data.fd = client_fd;
                epoll_ctl(epoll_fd, EPOLL_CTL_ADD, client_fd, &ev);
            } else {
                // TODO: Handle client request
                handle_client(events[i].data.fd);
            }
        }
    }

    close(listen_fd);
    return 0;
}

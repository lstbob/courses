// Final Project: Secure File Server (Solution)
// Combines sockets, HTTP, epoll, security hardening
//
// Compile:
//   gcc -Wall -Wextra -std=c17 -O2 -fstack-protector-strong \
//       -D_FORTIFY_SOURCE=2 -fpie -pie \
//       -Wl,-z,relro,-z,now -z noexecstack \
//       -o secure_server secure_server.c
//
// Debug (with sanitizers):
//   gcc -Wall -Wextra -std=c17 -O1 -g \
//       -fsanitize=address -fsanitize=undefined \
//       -o secure_server_dbg secure_server.c

#define _GNU_SOURCE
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
#include <stdarg.h>

#define PORT 8080
#define BUFSZ 8192
#define MAX_EVENTS 256
#define SANDBOX_DIR "./sandbox"

static int make_socket_non_blocking(int fd)
{
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags < 0) return -1;
    return fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

static int is_safe_path(const char *requested_path)
{
    char full_path[PATH_MAX];
    int n = snprintf(full_path, sizeof(full_path), "%s/%s", SANDBOX_DIR, requested_path);
    if (n < 0 || (size_t)n >= sizeof(full_path)) return 0;

    char *resolved = realpath(full_path, NULL);
    if (!resolved) return 0;

    char sandbox_resolved[PATH_MAX];
    if (!realpath(SANDBOX_DIR, sandbox_resolved)) {
        free(resolved);
        return 0;
    }

    size_t slen = strlen(sandbox_resolved);
    int safe = (strncmp(resolved, sandbox_resolved, slen) == 0 &&
                (resolved[slen] == '/' || resolved[slen] == '\0'));
    free(resolved);
    return safe;
}

static const char *mime_type(const char *path)
{
    const char *dot = strrchr(path, '.');
    if (!dot) return "application/octet-stream";
    if (strcmp(dot, ".html") == 0 || strcmp(dot, ".htm") == 0) return "text/html";
    if (strcmp(dot, ".txt") == 0) return "text/plain";
    if (strcmp(dot, ".css") == 0) return "text/css";
    if (strcmp(dot, ".js") == 0) return "application/javascript";
    if (strcmp(dot, ".json") == 0) return "application/json";
    if (strcmp(dot, ".png") == 0) return "image/png";
    if (strcmp(dot, ".jpg") == 0 || strcmp(dot, ".jpeg") == 0) return "image/jpeg";
    if (strcmp(dot, ".gif") == 0) return "image/gif";
    if (strcmp(dot, ".ico") == 0) return "image/x-icon";
    if (strcmp(dot, ".pdf") == 0) return "application/pdf";
    return "application/octet-stream";
}

static void log_msg(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    char timestamp[64];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", tm);
    printf("[%s] ", timestamp);
    vprintf(fmt, args);
    printf("\n");
    va_end(args);
}

static void send_response(int fd, int status, const char *status_str,
                          const char *content_type,
                          const char *body, size_t body_len)
{
    char header[4096];
    int n = snprintf(header, sizeof(header),
        "HTTP/1.1 %d %s\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %zu\r\n"
        "Connection: close\r\n"
        "\r\n",
        status, status_str, content_type, body_len);
    if (n < 0 || (size_t)n >= sizeof(header)) return;

    send(fd, header, (size_t)n, 0);
    if (body && body_len > 0) {
        send(fd, body, body_len, 0);
    }
}

static void send_error(int fd, int status, const char *status_str, const char *msg)
{
    char body[4096];
    int n = snprintf(body, sizeof(body),
        "<html><body><h1>%d %s</h1><p>%s</p></body></html>",
        status, status_str, msg);
    if (n < 0 || (size_t)n >= sizeof(body)) return;
    send_response(fd, status, status_str, "text/html", body, (size_t)n);
}

static void handle_client(int client_fd)
{
    char buf[BUFSZ];
    ssize_t n;
    size_t total = 0;

    while (total < sizeof(buf) - 1) {
        n = recv(client_fd, buf + total, sizeof(buf) - 1 - total, 0);
        if (n <= 0) {
            if (n == 0) break;
            if (errno == EAGAIN || errno == EWOULDBLOCK) break;
            if (errno == EINTR) continue;
            close(client_fd);
            return;
        }
        total += (size_t)n;
        if (strstr(buf, "\r\n\r\n")) break;
    }
    if (total == 0) { close(client_fd); return; }
    buf[total] = '\0';

    char method[16] = {0}, path[4096] = {0}, version[16] = {0};
    const char *line_end = strstr(buf, "\r\n");
    if (!line_end) {
        send_error(client_fd, 400, "Bad Request", "Invalid HTTP request");
        close(client_fd);
        return;
    }

    size_t line_len = (size_t)(line_end - buf);
    char line[8192];
    if (line_len >= sizeof(line)) {
        send_error(client_fd, 413, "Payload Too Large", "Request line too long");
        close(client_fd);
        return;
    }
    memcpy(line, buf, line_len);
    line[line_len] = '\0';

    if (sscanf(line, "%15s %4095s %15s", method, path, version) != 3) {
        send_error(client_fd, 400, "Bad Request", "Malformed request line");
        close(client_fd);
        return;
    }

    log_msg("%s %s %s from fd %d", method, path, version, client_fd);

    if (strcmp(method, "GET") != 0) {
        send_error(client_fd, 501, "Not Implemented", "Only GET is supported");
        close(client_fd);
        return;
    }

    if (!is_safe_path(path)) {
        log_msg("BLOCKED path traversal attempt: %s", path);
        send_error(client_fd, 403, "Forbidden", "Path not allowed");
        close(client_fd);
        return;
    }

    const char *serve_path = path;
    if (strcmp(path, "/") == 0) serve_path = "/index.html";

    char full_path[PATH_MAX];
    int pn = snprintf(full_path, sizeof(full_path), "%s/%s", SANDBOX_DIR, serve_path + 1);
    if (pn < 0 || (size_t)pn >= sizeof(full_path)) {
        send_error(client_fd, 500, "Internal Server Error", "Path too long");
        close(client_fd);
        return;
    }

    struct stat st;
    if (stat(full_path, &st) < 0 || !S_ISREG(st.st_mode)) {
        send_error(client_fd, 404, "Not Found", "File not found");
        close(client_fd);
        return;
    }

    int file_fd = open(full_path, O_RDONLY);
    if (file_fd < 0) {
        send_error(client_fd, 500, "Internal Server Error", "Cannot open file");
        close(client_fd);
        return;
    }

    char *body = malloc((size_t)st.st_size);
    if (!body) {
        send_error(client_fd, 500, "Internal Server Error", "Out of memory");
        close(file_fd);
        close(client_fd);
        return;
    }

    size_t total_read = 0;
    while (total_read < (size_t)st.st_size) {
        ssize_t r = read(file_fd, body + total_read, (size_t)st.st_size - total_read);
        if (r <= 0) break;
        total_read += (size_t)r;
    }

    send_response(client_fd, 200, "OK", mime_type(serve_path), body, total_read);
    free(body);
    close(file_fd);
    close(client_fd);
}

int main(void)
{
    int listen_fd, epoll_fd, nfds;
    struct sockaddr_in addr;
    socklen_t addrlen;
    struct epoll_event ev, events[MAX_EVENTS];

    listen_fd = socket(AF_INET, SOCK_STREAM | SOCK_NONBLOCK, 0);
    if (listen_fd < 0) { perror("socket"); exit(1); }

    int opt = 1;
    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(listen_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) { perror("bind"); exit(1); }
    if (listen(listen_fd, SOMAXCONN) < 0) { perror("listen"); exit(1); }

    epoll_fd = epoll_create1(0);
    if (epoll_fd < 0) { perror("epoll_create1"); exit(1); }

    ev.events = EPOLLIN;
    ev.data.fd = listen_fd;
    if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, listen_fd, &ev) < 0) { perror("epoll_ctl"); exit(1); }

    log_msg("Secure file server starting on port %d, serving %s", PORT, SANDBOX_DIR);

    while (1) {
        nfds = epoll_wait(epoll_fd, events, MAX_EVENTS, -1);
        if (nfds < 0) {
            if (errno == EINTR) continue;
            perror("epoll_wait");
            break;
        }

        for (int i = 0; i < nfds; i++) {
            if (events[i].data.fd == listen_fd) {
                addrlen = sizeof(addr);
                int client_fd = accept(listen_fd, (struct sockaddr *)&addr, &addrlen);
                if (client_fd < 0) {
                    if (errno == EINTR || errno == EAGAIN) continue;
                    perror("accept");
                    continue;
                }

                if (make_socket_non_blocking(client_fd) < 0) {
                    close(client_fd);
                    continue;
                }

                ev.events = EPOLLIN | EPOLLET;
                ev.data.fd = client_fd;
                epoll_ctl(epoll_fd, EPOLL_CTL_ADD, client_fd, &ev);

                char client_ip[INET_ADDRSTRLEN];
                inet_ntop(AF_INET, &addr.sin_addr, client_ip, sizeof(client_ip));
                log_msg("New connection from %s:%d (fd %d)",
                        client_ip, ntohs(addr.sin_port), client_fd);
            } else {
                handle_client(events[i].data.fd);
            }
        }
    }

    close(listen_fd);
    return 0;
}

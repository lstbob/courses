#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define PORT 8080
#define BUFSZ 8192
#define WWW_DIR "./www"

static int parse_request_line(const char *buf, char *method, size_t msz,
                              char *path, size_t psz, char *version, size_t vsz)
{
    const char *p = buf;
    const char *end = strstr(buf, "\r\n");
    if (!end) return -1;

    size_t remaining = (size_t)(end - p);
    const char *sp1 = memchr(p, ' ', remaining);
    if (!sp1) return -1;
    size_t mlen = (size_t)(sp1 - p);
    if (mlen >= msz) return -1;
    memcpy(method, p, mlen);
    method[mlen] = '\0';

    const char *sp2 = memchr(sp1 + 1, ' ', remaining - (mlen + 1));
    if (!sp2) return -1;
    size_t plen = (size_t)(sp2 - (sp1 + 1));
    if (plen >= psz) return -1;
    memcpy(path, sp1 + 1, plen);
    path[plen] = '\0';

    size_t vlen = (size_t)(end - (sp2 + 1));
    if (vlen >= vsz) return -1;
    memcpy(version, sp2 + 1, vlen);
    version[vlen] = '\0';

    return 0;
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

static void send_response(int client_fd, int status, const char *status_str,
                          const char *content_type, const char *body, size_t body_len)
{
    char header[4096];
    int n = snprintf(header, sizeof(header),
        "HTTP/1.1 %d %s\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %zu\r\n"
        "Connection: close\r\n"
        "\r\n",
        status, status_str, content_type, body_len);

    send(client_fd, header, (size_t)n, 0);
    if (body && body_len > 0) {
        send(client_fd, body, body_len, 0);
    }
}

static void send_404(int client_fd)
{
    const char *body = "<html><body><h1>404 Not Found</h1></body></html>";
    send_response(client_fd, 404, "Not Found", "text/html", body, strlen(body));
}

static void send_500(int client_fd)
{
    const char *body = "<html><body><h1>500 Internal Server Error</h1></body></html>";
    send_response(client_fd, 500, "Internal Server Error", "text/html", body, strlen(body));
}

static void serve_file(int client_fd, const char *path)
{
    char full_path[4096];
    int n = snprintf(full_path, sizeof(full_path), "%s/%s", WWW_DIR, path);
    if (n < 0 || (size_t)n >= sizeof(full_path)) {
        send_404(client_fd);
        return;
    }

    struct stat st;
    if (stat(full_path, &st) < 0 || !S_ISREG(st.st_mode)) {
        send_404(client_fd);
        return;
    }

    int fd = open(full_path, O_RDONLY);
    if (fd < 0) {
        send_500(client_fd);
        return;
    }

    char *body = malloc((size_t)st.st_size);
    if (!body) {
        close(fd);
        send_500(client_fd);
        return;
    }

    size_t total = 0;
    while (total < (size_t)st.st_size) {
        ssize_t r = read(fd, body + total, (size_t)st.st_size - total);
        if (r <= 0) break;
        total += (size_t)r;
    }

    send_response(client_fd, 200, "OK", mime_type(path), body, total);
    free(body);
    close(fd);
}

int main(void)
{
    int listen_fd, client_fd;
    struct sockaddr_in addr;
    socklen_t addrlen;
    char buf[BUFSZ];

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

    printf("HTTP server on port %d, serving %s\n", PORT, WWW_DIR);

    while (1) {
        addrlen = sizeof(addr);
        client_fd = accept(listen_fd, (struct sockaddr *)&addr, &addrlen);
        if (client_fd < 0) { if (errno == EINTR) continue; perror("accept"); continue; }

        ssize_t n = recv(client_fd, buf, sizeof(buf) - 1, 0);
        if (n <= 0) { close(client_fd); continue; }
        buf[n] = '\0';

        char method[16] = {0}, path[4096] = {0}, version[16] = {0};
        if (parse_request_line(buf, method, sizeof(method),
                                path, sizeof(path), version, sizeof(version)) < 0) {
            send_404(client_fd);
            close(client_fd);
            continue;
        }

        if (strcmp(method, "GET") != 0) {
            const char *body = "<html><body><h1>501 Not Implemented</h1></body></html>";
            send_response(client_fd, 501, "Not Implemented", "text/html", body, strlen(body));
            close(client_fd);
            continue;
        }

        if (path[0] == '/' && path[1] == '\0') {
            memcpy(path, "/index.html", 12);
        }

        serve_file(client_fd, path + 1);
        close(client_fd);
    }

    close(listen_fd);
    return 0;
}

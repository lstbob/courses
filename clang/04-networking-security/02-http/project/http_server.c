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

// TODO: Parse HTTP request line from buf. Extract method, path, version.
// Return 0 on success, -1 on parse error.
static int parse_request_line(const char *buf, char *method, size_t msz,
                              char *path, size_t psz, char *version, size_t vsz)
{
    // BUG: No bounds checking, naive parsing
    sscanf(buf, "%s %s %s", method, path, version);
    return 0;
}

// TODO: Determine Content-Type from file extension
static const char *mime_type(const char *path)
{
    return "text/plain";
}

// TODO: Serve a file: open it, read contents, send HTTP 200 response
static void serve_file(int client_fd, const char *path)
{
    char buf[BUFSZ];
    // BUG: no bounds check on path
    char full_path[256];
    sprintf(full_path, "%s/%s", WWW_DIR, path);

    // TODO: open file, read, send HTTP response with 200 OK
    // TODO: handle 404 if file doesn't exist
}

int main(void)
{
    int listen_fd, client_fd;
    struct sockaddr_in addr;
    socklen_t addrlen;
    char buf[BUFSZ];

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    bind(listen_fd, (struct sockaddr *)&addr, sizeof(addr));
    listen(listen_fd, 5);

    printf("HTTP server on port %d, serving %s\n", PORT, WWW_DIR);

    while (1) {
        addrlen = sizeof(addr);
        client_fd = accept(listen_fd, (struct sockaddr *)&addr, &addrlen);
        if (client_fd < 0) continue;

        // TODO: read request, parse, serve file, close
        // BUG: no recv loop, single read
        ssize_t n = recv(client_fd, buf, sizeof(buf) - 1, 0);
        buf[n] = '\0';

        printf("Request:\n%s\n", buf);

        // TODO: serve file based on path
        close(client_fd);
    }

    close(listen_fd);
    return 0;
}

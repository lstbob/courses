#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <errno.h>

#define PORT 9000
#define BUFSZ 4096
#define MAX_CLIENTS 256

int main(void)
{
    int listen_fd, client_fd;
    struct sockaddr_in addr;
    socklen_t addrlen;
    fd_set read_fds, all_fds;
    int client_fds[MAX_CLIENTS];
    int nfds;
    char buf[BUFSZ];

    for (int i = 0; i < MAX_CLIENTS; i++) client_fds[i] = -1;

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

    FD_ZERO(&all_fds);
    FD_SET(listen_fd, &all_fds);
    nfds = listen_fd + 1;

    printf("Select chat server on port %d\n", PORT);

    while (1) {
        read_fds = all_fds;

        if (select(nfds, &read_fds, NULL, NULL, NULL) < 0) {
            if (errno == EINTR) continue;
            perror("select");
            break;
        }

        if (FD_ISSET(listen_fd, &read_fds)) {
            addrlen = sizeof(addr);
            client_fd = accept(listen_fd, (struct sockaddr *)&addr, &addrlen);
            if (client_fd < 0) { perror("accept"); continue; }

            int added = 0;
            for (int i = 0; i < MAX_CLIENTS; i++) {
                if (client_fds[i] == -1) {
                    client_fds[i] = client_fd;
                    FD_SET(client_fd, &all_fds);
                    if (client_fd >= nfds) nfds = client_fd + 1;
                    added = 1;
                    break;
                }
            }
            if (!added) {
                const char *msg = "Server full\n";
                send(client_fd, msg, strlen(msg), 0);
                close(client_fd);
            }
        }

        for (int i = 0; i < MAX_CLIENTS; i++) {
            int fd = client_fds[i];
            if (fd == -1) continue;
            if (FD_ISSET(fd, &read_fds)) {
                ssize_t n = recv(fd, buf, sizeof(buf) - 1, 0);
                if (n <= 0) {
                    close(fd);
                    FD_CLR(fd, &all_fds);
                    client_fds[i] = -1;
                    if (fd == nfds - 1) {
                        while (nfds > 0 && !FD_ISSET(nfds - 1, &all_fds)) nfds--;
                    }
                } else {
                    buf[n] = '\0';
                    for (int j = 0; j < MAX_CLIENTS; j++) {
                        if (client_fds[j] != -1 && client_fds[j] != fd) {
                            send(client_fds[j], buf, (size_t)n, 0);
                        }
                    }
                }
            }
        }
    }

    close(listen_fd);
    return 0;
}

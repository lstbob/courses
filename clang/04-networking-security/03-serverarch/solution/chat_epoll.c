#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/epoll.h>
#include <errno.h>

#define PORT 9000
#define BUFSZ 4096
#define MAX_EVENTS 256
#define MAX_CLIENTS 256

int main(void)
{
    int listen_fd, epoll_fd, nfds;
    struct sockaddr_in addr;
    socklen_t addrlen;
    struct epoll_event ev, events[MAX_EVENTS];
    char buf[BUFSZ];
    int client_fds[MAX_CLIENTS];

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

    epoll_fd = epoll_create1(0);
    if (epoll_fd < 0) { perror("epoll_create1"); exit(1); }

    ev.events = EPOLLIN;
    ev.data.fd = listen_fd;
    if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, listen_fd, &ev) < 0) { perror("epoll_ctl"); exit(1); }

    printf("Epoll chat server on port %d\n", PORT);

    while (1) {
        nfds = epoll_wait(epoll_fd, events, MAX_EVENTS, -1);
        if (nfds < 0) { if (errno == EINTR) continue; perror("epoll_wait"); break; }

        for (int i = 0; i < nfds; i++) {
            if (events[i].data.fd == listen_fd) {
                addrlen = sizeof(addr);
                int client_fd = accept(listen_fd, (struct sockaddr *)&addr, &addrlen);
                if (client_fd < 0) { perror("accept"); continue; }

                int added = 0;
                for (int j = 0; j < MAX_CLIENTS; j++) {
                    if (client_fds[j] == -1) {
                        client_fds[j] = client_fd;
                        added = 1;
                        break;
                    }
                }
                if (!added) {
                    const char *msg = "Server full\n";
                    send(client_fd, msg, strlen(msg), 0);
                    close(client_fd);
                    continue;
                }

                ev.events = EPOLLIN | EPOLLET;
                ev.data.fd = client_fd;
                epoll_ctl(epoll_fd, EPOLL_CTL_ADD, client_fd, &ev);
            } else {
                int fd = events[i].data.fd;
                while (1) {
                    ssize_t n = recv(fd, buf, sizeof(buf) - 1, 0);
                    if (n > 0) {
                        buf[n] = '\0';
                        for (int j = 0; j < MAX_CLIENTS; j++) {
                            if (client_fds[j] != -1 && client_fds[j] != fd) {
                                send(client_fds[j], buf, (size_t)n, 0);
                            }
                        }
                    } else if (n == 0) {
                        close(fd);
                        for (int j = 0; j < MAX_CLIENTS; j++) {
                            if (client_fds[j] == fd) {
                                client_fds[j] = -1;
                                break;
                            }
                        }
                        break;
                    } else {
                        if (errno == EAGAIN) break;
                        if (errno == EINTR) continue;
                        close(fd);
                        for (int j = 0; j < MAX_CLIENTS; j++) {
                            if (client_fds[j] == fd) {
                                client_fds[j] = -1;
                                break;
                            }
                        }
                        break;
                    }
                }
            }
        }
    }

    close(listen_fd);
    return 0;
}

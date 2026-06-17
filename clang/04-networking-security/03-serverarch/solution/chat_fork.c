#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <errno.h>
#include <signal.h>

#define PORT 9000
#define BUFSZ 4096
#define MAX_CLIENTS 256

static int all_clients[MAX_CLIENTS];
static int client_count = 0;

static void broadcast(const char *msg, size_t len, int sender_fd)
{
    for (int i = 0; i < client_count; i++) {
        if (all_clients[i] != sender_fd && all_clients[i] != -1) {
            send(all_clients[i], msg, len, 0);
        }
    }
}

static int add_client(int fd)
{
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (all_clients[i] == -1) {
            all_clients[i] = fd;
            client_count++;
            return i;
        }
    }
    return -1;
}

static void remove_client(int fd)
{
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (all_clients[i] == fd) {
            all_clients[i] = -1;
            client_count--;
            return;
        }
    }
}

static void handle_client(int client_fd)
{
    char buf[BUFSZ];
    ssize_t n;
    while ((n = recv(client_fd, buf, sizeof(buf) - 1, 0)) > 0) {
        buf[n] = '\0';
        broadcast(buf, (size_t)n, client_fd);
    }
    remove_client(client_fd);
    close(client_fd);
    exit(0);
}

int main(void)
{
    int listen_fd, client_fd;
    struct sockaddr_in addr;
    socklen_t addrlen;

    for (int i = 0; i < MAX_CLIENTS; i++) all_clients[i] = -1;

    signal(SIGCHLD, SIG_IGN);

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

    printf("Fork chat server on port %d\n", PORT);

    while (1) {
        addrlen = sizeof(addr);
        client_fd = accept(listen_fd, (struct sockaddr *)&addr, &addrlen);
        if (client_fd < 0) { if (errno == EINTR) continue; perror("accept"); continue; }

        if (add_client(client_fd) < 0) {
            close(client_fd);
            continue;
        }

        pid_t pid = fork();
        if (pid == 0) {
            close(listen_fd);
            handle_client(client_fd);
        } else if (pid < 0) {
            perror("fork");
            remove_client(client_fd);
            close(client_fd);
        } else {
            close(client_fd);
        }
    }

    close(listen_fd);
    return 0;
}

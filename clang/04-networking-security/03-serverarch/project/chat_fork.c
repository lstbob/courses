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

// TODO: This array is shared between parent and children.
// Each slot holds a client fd belonging to a child process.
// BUG: No synchronization — writes from children can race.
int all_clients[MAX_CLIENTS];
int client_count = 0;

// TODO: Broadcast message to all connected clients
static void broadcast(const char *msg, size_t len, int sender_fd)
{
    // BUG: iterates with no lock; two children might crash here
    for (int i = 0; i < client_count; i++) {
        if (all_clients[i] != sender_fd) {
            send(all_clients[i], msg, len, 0);
        }
    }
}

// TODO: Handle a single client: read messages, broadcast
static void handle_client(int client_fd)
{
    // BUG: missing broadcast on message receive
    char buf[BUFSZ];
    ssize_t n;
    while ((n = recv(client_fd, buf, sizeof(buf) - 1, 0)) > 0) {
        buf[n] = '\0';
        // TODO: broadcast message to all other clients
    }
    close(client_fd);
}

int main(void)
{
    int listen_fd, client_fd;
    struct sockaddr_in addr;
    socklen_t addrlen;

    // TODO: Ignore SIGCHLD to avoid zombies, or use waitpid()
    // TODO: Create socket, bind, listen

    printf("Fork chat server on port %d\n", PORT);

    while (1) {
        // TODO: Accept connection
        // TODO: Add to all_clients array
        // TODO: Fork — child calls handle_client(), parent continues loop
    }

    close(listen_fd);
    return 0;
}

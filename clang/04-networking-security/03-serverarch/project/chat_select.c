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

    // TODO: Initialize client_fds array to -1
    // TODO: Create socket, bind, listen
    // TODO: Initialize all_fds with listen_fd

    printf("Select chat server on port %d\n", PORT);

    while (1) {
        // TODO: Copy all_fds to read_fds (select modifies it)
        // TODO: Call select() with max fd + 1
        // TODO: If listen_fd is set, accept new connection
        //   - Add to client_fds array
        //   - Add to all_fds
        //   - Update nfds if this fd is larger
        // TODO: For each client fd, if set in read_fds:
        //   - recv() data
        //   - If recv returns 0: close, remove from all_fds, mark -1
        //   - Else: broadcast to all other clients
    }

    close(listen_fd);
    return 0;
}

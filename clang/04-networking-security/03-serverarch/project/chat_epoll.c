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

    // TODO: Create socket, bind, listen
    // TODO: Create epoll fd with epoll_create1(0)
    // TODO: Add listen_fd to epoll with EPOLLIN

    printf("Epoll chat server on port %d\n", PORT);

    while (1) {
        // TODO: epoll_wait() for events
        // TODO: For each event:
        //   - If fd is listen_fd: accept, add to epoll
        //   - Else: recv data, broadcast to other clients
        //   - Handle EPOLLET if used (read until EAGAIN)
    }

    close(listen_fd);
    return 0;
}

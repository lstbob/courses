#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <errno.h>

#define PORT 8080
#define BUFSZ 4096

int main(void)
{
    int listen_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len;
    char buf[BUFSZ];
    ssize_t n;

    // TODO: Create socket with AF_INET, SOCK_STREAM, 0
    listen_fd = -1;

    // TODO: Set server address (AF_INET, PORT, INADDR_ANY)
    // Remember: htons() for port

    // TODO: Bind the socket

    // TODO: Listen with backlog 5

    printf("Echo server listening on port %d\n", PORT);

    // TODO: Accept loop — accept a connection, echo data back
    // Handle: partial send/recv, EINTR, connection close

    // BUG: missing close(listen_fd), missing accept loop
    return 0;
}

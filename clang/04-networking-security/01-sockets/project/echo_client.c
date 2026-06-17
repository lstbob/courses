#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <errno.h>

#define PORT 8080
#define BUFSZ 4096

int main(int argc, char *argv[])
{
    int sockfd;
    struct sockaddr_in server_addr;
    char buf[BUFSZ];
    ssize_t n;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <message>\n", argv[0]);
        exit(1);
    }

    // TODO: Create socket

    // TODO: Set server address (AF_INET, PORT, 127.0.0.1)
    // Use inet_pton() for address conversion

    // TODO: Connect to server

    // TODO: Send the message from argv[1]
    // Handle partial sends

    // TODO: Receive echo and print

    // TODO: Close socket

    return 0;
}

# Module 4.01: TCP Sockets

## Theory

### What is a Socket?
A socket is a file descriptor that represents a communication endpoint. In Unix, "everything is a file" — sockets are just special file descriptors you can read from and write to. The `read()` and `write()` syscalls work on sockets, but the socket-specific `send()` and `recv()` give you flags for more control.

### Socket API Overview

```
Client                    Server
  |                         |
  |      socket()           |
  |      bind()             |
  |      listen()           |
  |      accept()           |
  |                         |
  | socket()                |
  | connect() ------------->|  (accept returns new fd)
  | send() ---------------->|  recv()
  | recv() <----------------|  send()
  | close()                 |  close()
```

### Key Structures and Functions

**`socket(int domain, int type, int protocol)`**
- `AF_INET` — IPv4 (AF = Address Family)
- `AF_INET6` — IPv6
- `SOCK_STREAM` — TCP (reliable, ordered)
- `SOCK_DGRAM` — UDP (unreliable, datagram)
- Returns a file descriptor, or -1 on error

**`sockaddr_in`** — the IPv4 socket address structure:
```c
struct sockaddr_in {
    sa_family_t sin_family;    // AF_INET
    in_port_t   sin_port;      // port number (network byte order)
    struct in_addr sin_addr;   // IPv4 address (network byte order)
};
```

**Byte Ordering:**
- Network byte order = Big Endian
- Host byte order = Little Endian on x86
- `htons()` — host-to-network short (16-bit)
- `htonl()` — host-to-network long (32-bit)
- `ntohs()` — network-to-host short
- `ntohl()` — network-to-host long

**`bind(int sockfd, const struct sockaddr *addr, socklen_t addrlen)`**
- Associates socket with a local address and port
- `INADDR_ANY` (0.0.0.0) binds to all interfaces

**`listen(int sockfd, int backlog)`**
- Marks socket as passive (will accept connections)
- `backlog` is the max length of the pending connections queue

**`accept(int sockfd, struct sockaddr *addr, socklen_t *addrlen)`**
- Blocks until a connection arrives
- Returns a NEW socket fd for the connection
- The original listening socket continues listening

**`connect(int sockfd, const struct sockaddr *addr, socklen_t addrlen)`**
- Client connects to a server

**`send(int sockfd, const void *buf, size_t len, int flags)` / `recv()`**
- Returns number of bytes sent/received
- May return less than requested! Must loop.
- Returns 0 on connection close, -1 on error
- `EINTR` — interrupted by signal, retry
- `EWOULDBLOCK` / `EAGAIN` — non-blocking, no data ready

**`close(int fd)` vs `shutdown(int sockfd, int how)`**
- `close()` decrements reference count, closes when 0
- `shutdown()` immediately terminates communication (`SHUT_RD`, `SHUT_WR`, `SHUT_RDWR`)

### C# Bridge

| C# Concept | C Equivalent |
|---|---|
| `TcpListener` | `socket()` + `bind()` + `listen()` + `accept()` |
| `TcpClient` | `socket()` + `connect()` |
| `NetworkStream` | raw `send()`/`recv()` on socket fd |
| `IPAddress.Parse()` | `inet_pton()` |
| `.ToString()` | `inet_ntop()` |
| `EndPoint` serialization | `sockaddr_in` manual struct packing |
| `async/await` | blocking syscalls (or epoll — Module 4.03) |
| `Encoding.UTF8.GetBytes()` | manual byte buffers |

In C#, `TcpListener` and `TcpClient` abstract away raw socket structures. You never touch `sockaddr_in`, never think about byte ordering, and `NetworkStream` handles partial reads. In C, you do all of this manually.

## Exercises

1. **Echo Server:** Implement a TCP echo server that listens on port 8080. For each client, read data and send it back. Handle partial sends/recvs. Handle `EINTR`.
2. **Echo Client:** Implement a TCP echo client that connects to localhost:8080, sends a message from argv[1], and prints the response.
3. **Test with Telnet:** Run your server and test with `telnet localhost 8080`. Type messages and verify they echo back.
4. **IPv6:** Modify the server to support both IPv4 and IPv6 using `AF_INET6` and dual-stack sockets.
5. **Concurrent Echo:** Modify the server to fork a child for each client (preview of Module 4.03).

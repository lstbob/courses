# Module 4.03: Server Architectures

## Theory

### The C10K Problem

In 1999, Dan Kegler identified a challenge: how to handle 10,000 concurrent connections. The problem isn't the CPU — it's the I/O multiplexing architecture. Different approaches scale very differently.

### Architecture 1: Fork-per-Client

```c
while (1) {
    client_fd = accept(server_fd, ...);
    if (fork() == 0) {
        close(server_fd);
        handle_client(client_fd);
        close(client_fd);
        exit(0);
    }
    close(client_fd);
}
```

**Pros:** Simple, each client gets its own process space
**Cons:** Fork is expensive (copy-on-write helps but still O(n) per child), limited by `max processes`, context switching overhead

### Architecture 2: Select-based

`select()` monitors multiple file descriptors, blocking until one or more are ready.

```c
fd_set read_fds;
FD_ZERO(&read_fds);
FD_SET(server_fd, &read_fds);
int max_fd = server_fd;
select(max_fd + 1, &read_fds, NULL, NULL, NULL);
```

**Limitations:**
- `FD_SETSIZE` is typically 1024 — can't monitor more than 1024 FDs
- O(n) scan: must iterate all FDs to find which are ready
- Bitmask is copied between kernel and userspace each call

### Architecture 3: Poll-based

`poll()` uses an array of `struct pollfd`, removing the 1024 limit, but still O(n) to find ready events.

```c
struct pollfd fds[MAX_CONN];
fds[0].fd = server_fd;
fds[0].events = POLLIN;
poll(fds, nfds, -1);
```

### Architecture 4: Epoll (Linux)

Epoll is O(1) — it only returns the FDs that are ready.

```c
int epoll_fd = epoll_create1(0);
struct epoll_event ev;
ev.events = EPOLLIN;
ev.data.fd = server_fd;
epoll_ctl(epoll_fd, EPOLL_CTL_ADD, server_fd, &ev);

struct epoll_event events[MAX_EVENTS];
int n = epoll_wait(epoll_fd, events, MAX_EVENTS, -1);
for (int i = 0; i < n; i++) {
    // events[i].data.fd is ready
}
```

**Edge-triggered (EPOLLET):** notified only when state changes (e.g., new data arrives). Must read until EAGAIN.
**Level-triggered (default):** notified while data is available. Simpler but can cause thundering herd with multiple threads.

### C# Bridge

| C# | C |
|---|---|
| `async Task HandleClient()` | `fork()` for each client |
| `Task.WhenAll()` | `select()` / `poll()` |
| `SocketAsyncEventArgs` / IO completion ports | `epoll` |
| `await socket.ReceiveAsync()` | `epoll_wait()` + `recv()` |
| ThreadPool | process pool / thread pool |
| `Task` suspension | event loop callback |

In C#, `async`/`await` gives you the illusion of sequential code while the runtime handles multiplexing via IO completion ports (Windows) or epoll (Linux via libuv in ASP.NET). In C, you build the event loop yourself.

## Exercises

1. **Fork Server:** Implement a fork-per-client chat server. Each client can type messages; they are broadcast to all other connected children (use a shared file or pipe).
2. **Select Server:** Implement a select-based single-threaded chat server. Maintain a list of client FDs. Broadcast messages.
3. **Epoll Server:** Implement an epoll-based chat server. Compare performance.
4. **Benchmark:** Write a test that connects 100 clients simultaneously to each server. Measure throughput and latency.
5. **Edge vs Level:** Modify epoll server to use EPOLLET. Handle EAGAIN correctly.

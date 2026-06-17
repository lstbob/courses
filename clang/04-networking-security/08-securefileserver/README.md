# Module 4.08: Final — Secure File Server

## Overview

This module combines everything from Courses 4.01–4.07 into a single, real-world application: a secure file server that handles concurrent clients while defending against path traversal, buffer overflows, format string bugs, and more.

## Design

```
Client ──TCP──> [epoll event loop] ──> parse HTTP request
                              │
                              v
                    [path sandbox check]
                              │
                    ┌─────────┴──────────┐
                    │   valid path        │  invalid path
                    v                     v
              open file              send 403
              send 200               Forbidden
```

### Threat Model

| Threat | Mitigation | Module Ref |
|---|---|---|
| Path traversal (`../../etc/passwd`) | `realpath()` comparison against sandbox | 4.02 |
| Buffer overflow (long paths) | Bounds-checked functions (`snprintf`, `fgets`) | 4.04 |
| Format string in logging | `printf("%s", log_msg)` not `printf(log_msg)` | 4.05 |
| Heap exploitation | No unsafe `free` patterns, ASan in dev | 4.06 |
| Arbitrary code execution | NX, PIE, stack canary, FORTIFY_SOURCE | 4.07 |
| DoS (slow loris) | Timeouts (setsockopt SO_RCVTIMEO) | 4.03 |

### Sandbox Strategy

The server only serves files from a designated directory (`./sandbox/`). To prevent path traversal:

1. Resolve the requested path with `realpath()`
2. Verify the resolved path starts with the sandbox directory
3. Reject if it doesn't

This prevents `GET /../../../etc/passwd` attacks.

### Concurrency with epoll

The server uses epoll with edge-triggered (EPOLLET) mode for maximum scalability. Each client connection is non-blocking. The event loop handles accept, read, and write readiness.

### Hardening Checklist

- [ ] `-fstack-protector-strong`
- [ ] `-D_FORTIFY_SOURCE=2`
- [ ] `-fpie -pie`
- [ ] `-Wl,-z,relro,-z,now` (Full RELRO)
- [ ] `-z noexecstack` (NX)
- [ ] `-fsanitize=address` (dev builds)
- [ ] `-fsanitize=undefined` (dev builds)

### C# Security Comparison

| C# | C |
|---|---|
| `Path.GetFullPath()` | `realpath()` |
| `Directory.GetCurrentDirectory()` | manual sandbox path tracking |
| `Path.Combine()` | `snprintf` path construction |
| No format string bugs | must audit `printf` calls |
| Bounds checking on arrays | `snprintf` / bounds checks required |
| GC prevents heap bugs | manual memory management |
| `HttpListener` built-in | you build from sockets |
| `async/await` | `epoll_wait()` loop |

## Exercises

1. **Implement sandbox check:** Write `is_safe_path()` that uses `realpath()` and compares against the sandbox prefix.
2. **Implement epoll dispatch:** Complete the event loop with accept, read, and write handlers.
3. **Implement safe logging:** Write a `log_msg()` function that uses `printf("%s", msg)` format.
4. **Implement the HTTP response builder:** Build proper HTTP/1.1 responses with Content-Type and Content-Length.
5. **Full hardening:** Compile with all hardening flags and verify with `readelf` and `checksec`.
6. **Test with malicious inputs:** Try path traversal, long paths, format string payloads, and invalid HTTP requests.

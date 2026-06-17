# Module 4.02: HTTP Protocol

## Theory

### HTTP Message Format

HTTP is a text-based protocol. Every message consists of:

1. **Start line** — request line (`GET /index.html HTTP/1.1\r\n`) or status line (`HTTP/1.1 200 OK\r\n`)
2. **Headers** — zero or more `Key: Value\r\n` pairs
3. **Empty line** — `\r\n` separating headers from body
4. **Body** — optional, length specified by `Content-Length`

```
GET /index.html HTTP/1.1\r\n
Host: localhost:8080\r\n
User-Agent: curl/7.68\r\n
\r\n
```

```
HTTP/1.1 200 OK\r\n
Content-Type: text/html\r\n
Content-Length: 128\r\n
\r\n
<html>... (128 bytes)
```

### Parsing HTTP Requests

**Request line:**
```
METHOD SPACE PATH SPACE VERSION \r\n
```
- Method: GET, POST, HEAD, etc.
- PATH: `/`, `/index.html`, `/api/data`
- Version: `HTTP/1.0`, `HTTP/1.1`

**Headers:**
```
Header-Name: value\r\n
```
- Parse with `strstr(buf, "\r\n")` to find line boundaries
- Split on `: ` to get key/value
- Convert header name to lowercase for case-insensitive matching

### Status Codes

| Code | Meaning |
|---|---|
| 200 | OK |
| 201 | Created |
| 301 | Moved Permanently |
| 400 | Bad Request |
| 404 | Not Found |
| 413 | Payload Too Large |
| 500 | Internal Server Error |
| 501 | Not Implemented |

### Content Negotiation

- `Content-Type`: MIME type (`text/html`, `text/plain`, `image/png`, `application/octet-stream`)
- `Content-Length`: exact byte count of body
- `Connection: close` — server closes connection after response

### C# Bridge

| C# | C |
|---|---|
| `HttpListener` | raw socket + manual HTTP parsing |
| `HttpListenerRequest.Url` | parse request line manually |
| `HttpListenerRequest.Headers` | `strstr` + manual split on `\r\n` |
| `HttpListenerResponse` | format response string manually |
| `StreamReader.ReadLine()` | buffer bytes, scan for `\r\n` |
| `Encoding.UTF8.GetString()` | null-terminate byte buffer |
| `File.ReadAllBytes()` | `open()` + `read()` + `stat()` |

In C#, `HttpListener` handles all parsing, routing, and response formatting. In C, you read raw bytes from a socket, scan for `\r\n`, manually parse the method/path/version, then build your response with `snprintf()`.

## Exercises

1. **Parse GET Request:** Read a request from a socket, parse the method and path. Print them. Send back a 501 if method isn't GET.
2. **Serve Files:** Read the requested path, check if file exists in `./www/`, send 200 with file contents or 404.
3. **MIME Types:** Map file extensions to Content-Type headers (`.html` → `text/html`, `.txt` → `text/plain`, etc.)
4. **404 Handling:** Return a proper HTTP 404 response with an HTML body when file is not found.
5. **Connection Handling:** Support `Connection: close` header — close after response if specified.

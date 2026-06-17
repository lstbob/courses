# Module 08: Final — Concurrent Log Aggregator

## Overview

This final module combines everything you've learned: goroutines, channels, HTTP/JSON, interfaces, error handling, and context. You'll build a concurrent log aggregator that reads from multiple simulated log sources and serves the aggregated data via HTTP.

## Architecture

```
                   ┌──────────┐
  api ──goroutine──▶          │
  db  ──goroutine──▶   Aggr-  │──▶ GET /logs?source=X&level=Y
  cache ──goroutine──▶  egator │──▶ GET /sources
  worker ──goroutine──▶          │──▶ GET /stats
                   └──────────┘
```

- Each log source runs in its own goroutine
- Sources send `LogEntry` values to the aggregator
- The aggregator stores entries in a thread-safe slice
- HTTP endpoints query the aggregator with optional filters
- Graceful shutdown via context cancellation

## Concepts Applied

### Goroutines per Source
Each log source is a goroutine running `generateLogs(ctx, sourceName, aggregator)`. This is the fan-in pattern — multiple producers, one consumer (the aggregator).

### Channels (Not Used Directly)
In this project, sources call `aggregator.Add()` directly with mutex protection instead of channels. This is intentional — not every concurrent pattern needs channels. Mutex-based state is simpler when you have one shared data structure with occasional reads.

### HTTP/JSON
The aggregator exposes its data via REST endpoints. This uses the same `net/http` and `encoding/json` patterns from Module 07.

### Interfaces for Testability
The aggregator could be extracted into an interface:

```go
type LogCollector interface {
    Add(entry LogEntry)
    Get(source, level string) []LogEntry
    Sources() []string
}
```

This makes it easy to swap implementations or write tests.

### Error Handling
- Context cancellation propagates to all goroutines
- HTTP handlers return proper error codes (400, 404, 500)
- Server shutdown respects context deadlines

### Graceful Shutdown
```go
sigCh := make(chan os.Signal, 1)
signal.Notify(sigCh, syscall.SIGINT, syscall.SIGTERM)

go func() {
    <-sigCh
    cancel() // cancels all source goroutines
    server.Shutdown(ctx)
}()
```

## Design Decisions

| Decision | Choice | Why |
|---|---|---|
| State protection | `sync.Mutex` | Simple, adequate for this scale |
| Log generation | `time.Ticker` | Simulates real log frequency |
| Filtering | Linear scan | Fine for in-memory aggregation |
| Shutdown | Signal → cancel | Standard Go graceful shutdown |
| JSON encoding | `json.NewEncoder` | Streams directly to HTTP response |

## C# Comparison

In C#, this might use:
- `BackgroundService` for log sources
- `Channel<T>` or `ConcurrentQueue<T>` for aggregation
- `IHostedService` for lifecycle management
- ASP.NET Core Minimal APIs for HTTP
- `CancellationToken` for shutdown

Go's approach is lower-level and more explicit, but the total code is comparable in size.

## Exercises

1. Add a new log source (e.g., "auth") without changing the aggregator
2. Implement an `/export` endpoint that returns logs as downloadable JSON
3. Add a `DELETE /logs` endpoint that clears all entries
4. Change the aggregator to use a buffered channel instead of mutex
5. Add a `sync.WaitGroup` to wait for all sources before shutdown
6. Write a test using Go's `testing` package
7. Run with `-race` and verify no data races

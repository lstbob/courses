package main

import (
	"context"
	"log"
	"net/http"
	"os"
	"os/signal"
	"syscall"
	"time"
)

// TODO: Define source names and their possible log messages
//   sources := []string{"api", "db", "cache", "worker"}
//   messages := map[string][]string{ ... }

// TODO: Implement generateLogs(ctx context.Context, source string, agg *Aggregator)
//   - Create ticker (random interval between 100-500ms)
//   - Loop: select on ctx.Done() (return) or ticker.C (generate random log entry)
//   - Log levels: INFO, WARN, ERROR, DEBUG
//   - Pick random message from the source's message list

func main() {
	// TODO: Create Aggregator

	// TODO: Create context with cancel

	// TODO: Start a goroutine for each log source

	// TODO: Create http.ServeMux and register endpoints:
	//   GET /logs     -> query params: source, level
	//   GET /sources  -> list sources
	//   GET /stats    -> total count

	// TODO: Create http.Server

	// TODO: Handle graceful shutdown with signal.Notify

	// TODO: Start server
}

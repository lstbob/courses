package main

import (
	"context"
	"fmt"
	"time"
)

func main() {
	// TODO: Create a context with timeout of 5 seconds

	// TODO: Create a rate limiter using time.NewTicker
	//   - Allow 3 operations per second: time.Second / 3

	// TODO: Execute 10 operations, rate-limited
	//   Use a select to read from ticker.C or ctx.Done()
	//   Print each operation with timestamp

	// TODO: Stop the ticker
}

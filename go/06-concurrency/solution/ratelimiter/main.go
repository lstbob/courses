package main

import (
	"context"
	"fmt"
	"time"
)

func main() {
	ctx, cancel := context.WithTimeout(context.Background(), 5*time.Second)
	defer cancel()

	rateLimit := 3
	ticker := time.NewTicker(time.Second / time.Duration(rateLimit))
	defer ticker.Stop()

	operations := 10
	completed := 0

	for completed < operations {
		select {
		case <-ctx.Done():
			fmt.Println("Timed out before completing all operations")
			return
		case <-ticker.C:
			completed++
			fmt.Printf("Operation %d completed at %s\n", completed, time.Now().Format("15:04:05.000"))
		}
	}
}

package main

import (
	"fmt"
	"net/http"
	"os"
	"time"
)

// TODO: Define a Result struct with URL (string), Size (int64), Err (error) fields

// TODO: Implement checkURL(url string, timeout time.Duration) Result
//   - Create an http.Client with the given timeout
//   - Perform a GET request
//   - If error, return Result{URL: url, Err: err}
//   - Defer resp.Body.Close()
//   - Return Result with ContentLength as Size

func main() {
	urls := os.Args[1:]
	if len(urls) == 0 {
		fmt.Println("Usage: urlchecker <url1> <url2> ...")
		return
	}

	// TODO: Create a buffered channel of Result with capacity len(urls)

	// TODO: For each URL, launch a goroutine that calls checkURL and sends to channel

	// TODO: Receive from channel len(urls) times and print results
}

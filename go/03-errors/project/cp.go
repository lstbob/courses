package main

import (
	"errors"
	"flag"
	"fmt"
	"io"
	"os"
)

// TODO: Define sentinel errors:
//   var ErrSourceNotFound = errors.New("source file not found")
//   var ErrDestinationExists = errors.New("destination already exists")
//   var ErrSourceIsDestination = errors.New("source and destination are the same file")

// TODO: Implement copyFile(src, dst string, noOverwrite bool) error
// Steps:
//   1. Stat source file — return ErrSourceNotFound if missing
//   2. If noOverwrite is true, stat destination — return ErrDestinationExists if present
//   3. Check if source and destination are the same file (os.SameFile)
//   4. Open source with os.Open, defer close
//   5. Create destination with os.Create, defer close
//   6. io.Copy from source to destination
//   7. Print bytes copied

func main() {
	noOverwrite := flag.Bool("n", false, "do not overwrite existing destination")
	flag.Parse()

	args := flag.Args()
	if len(args) != 2 {
		fmt.Fprintf(os.Stderr, "Usage: cp [-n] <source> <destination>\n")
		os.Exit(1)
	}

	// TODO: Call copyFile(args[0], args[1], *noOverwrite)
	// TODO: Handle error — print and exit with code 1
}

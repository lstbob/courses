package main

import (
	"errors"
	"flag"
	"fmt"
	"io"
	"os"
)

var (
	ErrSourceNotFound      = errors.New("source file not found")
	ErrDestinationExists   = errors.New("destination already exists")
	ErrSourceIsDestination = errors.New("source and destination are the same file")
)

func copyFile(src, dst string, noOverwrite bool) error {
	srcInfo, err := os.Stat(src)
	if err != nil {
		if errors.Is(err, os.ErrNotExist) {
			return fmt.Errorf("%w: %s", ErrSourceNotFound, src)
		}
		return fmt.Errorf("stat source: %w", err)
	}

	if srcInfo.IsDir() {
		return fmt.Errorf("source is a directory: %s", src)
	}

	dstInfo, err := os.Stat(dst)
	if err == nil {
		if noOverwrite {
			return fmt.Errorf("%w: %s", ErrDestinationExists, dst)
		}
		if os.SameFile(srcInfo, dstInfo) {
			return ErrSourceIsDestination
		}
	} else if !errors.Is(err, os.ErrNotExist) {
		return fmt.Errorf("stat destination: %w", err)
	}

	srcFile, err := os.Open(src)
	if err != nil {
		return fmt.Errorf("open source: %w", err)
	}
	defer srcFile.Close()

	dstFile, err := os.Create(dst)
	if err != nil {
		return fmt.Errorf("create destination: %w", err)
	}
	defer dstFile.Close()

	written, err := io.Copy(dstFile, srcFile)
	if err != nil {
		return fmt.Errorf("copy: %w", err)
	}

	fmt.Printf("Copied %d bytes from %s to %s\n", written, src, dst)
	return nil
}

func main() {
	noOverwrite := flag.Bool("n", false, "do not overwrite existing destination")
	flag.Parse()

	args := flag.Args()
	if len(args) != 2 {
		fmt.Fprintf(os.Stderr, "Usage: cp [-n] <source> <destination>\n")
		os.Exit(1)
	}

	if err := copyFile(args[0], args[1], *noOverwrite); err != nil {
		fmt.Fprintf(os.Stderr, "Error: %v\n", err)
		os.Exit(1)
	}
}

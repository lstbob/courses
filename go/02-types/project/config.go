package main

import (
	"encoding/json"
	"fmt"
	"os"
)

// TODO: Define a Config struct with JSON tags:
//   - Host  string `json:"host"`
//   - Port  int    `json:"port"`
//   - Debug bool   `json:"debug"`
//   - Timeout int  `json:"timeout"`
//   - AllowedIPs []string `json:"allowed_ips"`

// TODO: Add a Validate() *Config method that:
//   - Returns an error if Host is empty
//   - Sets Port to 8080 if zero
//   - Sets Timeout to 30 if zero

func main() {
	if len(os.Args) < 2 {
		fmt.Println("Usage: config <path-to-config.json>")
		return
	}

	// TODO: Read file at os.Args[1] with os.ReadFile

	// TODO: Unmarshal JSON into Config struct

	// TODO: Validate config and print result or error
}

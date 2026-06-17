package main

import (
	"encoding/json"
	"errors"
	"fmt"
	"os"
)

type Config struct {
	Host       string   `json:"host"`
	Port       int      `json:"port"`
	Debug      bool     `json:"debug"`
	Timeout    int      `json:"timeout"`
	AllowedIPs []string `json:"allowed_ips"`
}

func (c *Config) Validate() error {
	if c.Host == "" {
		return errors.New("host is required")
	}
	if c.Port == 0 {
		c.Port = 8080
	}
	if c.Timeout == 0 {
		c.Timeout = 30
	}
	return nil
}

func main() {
	if len(os.Args) < 2 {
		fmt.Println("Usage: config <path-to-config.json>")
		return
	}

	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Fprintf(os.Stderr, "Error reading file: %v\n", err)
		return
	}

	var cfg Config
	if err := json.Unmarshal(data, &cfg); err != nil {
		fmt.Fprintf(os.Stderr, "Error parsing JSON: %v\n", err)
		return
	}

	if err := cfg.Validate(); err != nil {
		fmt.Fprintf(os.Stderr, "Validation error: %v\n", err)
		return
	}

	fmt.Printf("Config loaded successfully:\n")
	fmt.Printf("  Host: %s\n", cfg.Host)
	fmt.Printf("  Port: %d\n", cfg.Port)
	fmt.Printf("  Debug: %t\n", cfg.Debug)
	fmt.Printf("  Timeout: %ds\n", cfg.Timeout)
	fmt.Printf("  Allowed IPs: %v\n", cfg.AllowedIPs)
}

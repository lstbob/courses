package main

import (
	"sync"
	"time"
)

type LogEntry struct {
	Source    string    `json:"source"`
	Level     string    `json:"level"`
	Message   string    `json:"message"`
	Timestamp time.Time `json:"timestamp"`
}

type Aggregator struct {
	mu      sync.Mutex
	entries []LogEntry
}

func NewAggregator() *Aggregator {
	return &Aggregator{
		entries: make([]LogEntry, 0),
	}
}

func (a *Aggregator) Add(entry LogEntry) {
	a.mu.Lock()
	defer a.mu.Unlock()
	a.entries = append(a.entries, entry)
}

func (a *Aggregator) Get(source, level string) []LogEntry {
	a.mu.Lock()
	defer a.mu.Unlock()

	var result []LogEntry
	for _, e := range a.entries {
		if source != "" && e.Source != source {
			continue
		}
		if level != "" && e.Level != level {
			continue
		}
		result = append(result, e)
	}
	return result
}

func (a *Aggregator) Sources() []string {
	a.mu.Lock()
	defer a.mu.Unlock()

	seen := make(map[string]bool)
	for _, e := range a.entries {
		seen[e.Source] = true
	}
	sources := make([]string, 0, len(seen))
	for s := range seen {
		sources = append(sources, s)
	}
	return sources
}

func (a *Aggregator) Len() int {
	a.mu.Lock()
	defer a.mu.Unlock()
	return len(a.entries)
}

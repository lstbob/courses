package main

import (
	"sync"
	"time"
)

// TODO: Define a LogEntry struct with fields:
//   Source    string
//   Level     string   (INFO, WARN, ERROR, DEBUG)
//   Message   string
//   Timestamp time.Time

// TODO: Define an Aggregator struct with:
//   mu      sync.Mutex
//   entries []LogEntry

// TODO: Implement NewAggregator() *Aggregator

// TODO: Implement (a *Aggregator) Add(entry LogEntry)
//   - Lock, append, unlock

// TODO: Implement (a *Aggregator) Get(source, level string) []LogEntry
//   - Lock, filter by source and/or level (empty string means "all"), unlock

// TODO: Implement (a *Aggregator) Sources() []string
//   - Lock, collect unique source names, unlock

// TODO: Implement (a *Aggregator) Len() int
//   - Lock, get len(entries), unlock

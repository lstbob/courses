package main

import (
	"encoding/json"
	"fmt"
	"log"
	"net/http"
	"sync"
)

// TODO: Define a Task struct with JSON tags:
//   ID int, Title string, Completed bool

// TODO: Create a TodoStore struct with:
//   mu    sync.Mutex
//   tasks []Task
//   nextID int

// TODO: Methods on TodoStore:
//   Add(title string) (Task, error)
//   List() []Task
//   Complete(id int) (Task, error)

func main() {
	store := &TodoStore{}

	mux := http.NewServeMux()

	// TODO: Register routes:
	//   GET  /api/todos              -> list all
	//   POST /api/todos              -> add (read JSON body with Title)
	//   PUT  /api/todos/{id}/complete -> mark complete (use r.PathValue("id"))

	// TODO: Add logging middleware

	// TODO: Start server on :8080
}

// TODO: writeJSON helper: set Content-Type, write status code, encode v

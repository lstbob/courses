package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

// TODO: Define a Task struct with ID, Description, and Done fields

// TODO: Add a method MarkDone() to set Done to true
// Hint: func (t *Task) MarkDone() { ... }

// TODO: Add a method String() that returns a formatted task representation
// Hint: use fmt.Sprintf like $"[{status}] {id}: {desc}"

func main() {
	// TODO: Create a slice of tasks with a few sample Task values

	// TODO: Parse os.Args[1:] for commands:
	//   "list"           — display all tasks
	//   "add <desc>"     — append a new task
	//   "done <id>"      — mark task as completed
	//   "help"           — show usage

	args := os.Args[1:]
	if len(args) == 0 {
		printUsage()
		return
	}
}

func printUsage() {
	fmt.Println("Usage: todo <command> [arguments]")
	fmt.Println("Commands:")
	fmt.Println("  list              Show all tasks")
	fmt.Println("  add <description> Add a new task")
	fmt.Println("  done <id>         Mark task as done")
	fmt.Println("  help              Show this help")
}

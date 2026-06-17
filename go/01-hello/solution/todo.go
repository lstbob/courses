package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

type Task struct {
	ID          int
	Description string
	Done        bool
}

func (t *Task) MarkDone() {
	t.Done = true
}

func (t *Task) String() string {
	status := " "
	if t.Done {
		status = "x"
	}
	return fmt.Sprintf("[%s] %d: %s", status, t.ID, t.Description)
}

func main() {
	tasks := []Task{
		{ID: 1, Description: "Learn Go basics", Done: false},
		{ID: 2, Description: "Build a CLI app", Done: false},
		{ID: 3, Description: "Compare with C#", Done: true},
	}

	args := os.Args[1:]
	if len(args) == 0 {
		printUsage()
		return
	}

	switch args[0] {
	case "list":
		for _, t := range tasks {
			fmt.Println(t.String())
		}
	case "add":
		if len(args) < 2 {
			fmt.Println("Error: missing description")
			return
		}
		desc := strings.Join(args[1:], " ")
		newID := len(tasks) + 1
		tasks = append(tasks, Task{ID: newID, Description: desc, Done: false})
		fmt.Printf("Added task %d: %s\n", newID, desc)
	case "done":
		if len(args) < 2 {
			fmt.Println("Error: missing task ID")
			return
		}
		id, err := strconv.Atoi(args[1])
		if err != nil {
			fmt.Println("Error: invalid ID")
			return
		}
		for i := range tasks {
			if tasks[i].ID == id {
				tasks[i].MarkDone()
				fmt.Printf("Task %d marked as done\n", id)
				return
			}
		}
		fmt.Printf("Task %d not found\n", id)
	default:
		printUsage()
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

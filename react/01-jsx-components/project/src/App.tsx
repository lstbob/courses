import { useState } from 'react'

interface Todo {
  id: number
  text: string
  completed: boolean
}

function TodoItem({ todo, onToggle, onDelete }: {
  todo: Todo
  onToggle: (id: number) => void
  onDelete: (id: number) => void
}) {
  // TODO: Render a single todo item
  // - Show text with strikethrough when completed
  // - onClick on the text toggles completion
  // - Delete button removes the item
  return null
}

function TodoList() {
  const [todos, setTodos] = useState<Todo[]>([])
  const [input, setInput] = useState('')

  // TODO: Implement addTodo
  // - Create a new Todo object with unique id
  // - Append to the todos array

  // TODO: Implement toggleTodo
  // - Flip the completed flag for the matching todo

  // TODO: Implement deleteTodo
  // - Remove the todo with the given id

  return (
    <div>
      <h2>Todo List</h2>
      {/* TODO: Input field + Add button */}
      {/* TODO: Show empty state when no todos */}
      {/* TODO: Render TodoItem for each todo */}
    </div>
  )
}

function Counter() {
  const [count, setCount] = useState(0)

  // TODO: Implement increment, decrement (min 0), and reset

  return (
    <div>
      <h2>Counter</h2>
      {/* TODO: Display count */}
      {/* TODO: Increment button */}
      {/* TODO: Decrement button (disabled at 0) */}
      {/* TODO: Reset button */}
    </div>
  )
}

function App() {
  return (
    <div>
      <h1>Module 01: JSX &amp; Components</h1>
      <Counter />
      <hr />
      <TodoList />
    </div>
  )
}

export default App

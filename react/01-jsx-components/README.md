# Module 01: JSX & Components

## Learning Objectives
- Understand JSX as a declarative UI syntax
- Create functional components with TypeScript
- Manage local state with `useState`
- Handle events, conditional rendering, and lists

## JSX vs C# String Building

In C#, you build UI with string concatenation, `StringBuilder`, or Razor templates:

```csharp
// C#: Imperative UI building
var sb = new StringBuilder();
sb.Append("<div class=\"card\">");
sb.Append($"<h2>{model.Title}</h2>");
sb.Append("</div>");
return sb.ToString();
```

In React, you write JSX — a declarative syntax that compiles to JavaScript function calls:

```tsx
// React: Declarative UI
return (
  <div className="card">
    <h2>{model.title}</h2>
  </div>
);
```

JSX is not a template string — it's syntactic sugar for `React.createElement`. This means you get full TypeScript type checking inside your markup.

### Key Differences from C# Mental Models

| Concept | C# | React |
|---------|-----|-------|
| UI building | StringBuilder/Razor | JSX (declarative) |
| Component | Class with Render method | Function returning JSX |
| State | Class fields / properties | `useState` hook |
| Props | `[Parameter]` attribute | Function parameters |
| Events | Event handlers (`+=`) | Props (`onClick={fn}`) |

## Components = Functions

A React component is just a function that returns JSX:

```tsx
function Greeting({ name }: { name: string }): JSX.Element {
  return <h1>Hello, {name}!</h1>;
}
```

Compare to C# Blazor (if you've seen it):

```csharp
// Blazor
@code {
    [Parameter] public string Name { get; set; }
}
<h1>Hello, @Name!</h1>
```

React props are plain function parameters. No attributes, no reflection — just TypeScript interfaces:

```tsx
interface GreetingProps {
  name: string;
  age?: number;          // optional prop
  onGreet: () => void;   // callback prop (like an event)
}
```

## `useState` — Local Component State

Where C# uses class fields, React uses the `useState` hook:

```tsx
const [count, setCount] = useState(0);
```

This is equivalent to:

```csharp
private int _count = 0;
public int Count
{
    get => _count;
    set
    {
        _count = value;
        NotifyPropertyChanged();  // triggers re-render
    }
}
```

Key insight: **React re-renders the entire component function** when state changes. The old value is discarded. Hooks must be called in the same order every render — this is the "rules of hooks."

## Event Handling

Events are passed as props, not wired with `+=`:

```tsx
<button onClick={(e) => setCount(c => c + 1)}>
  Count is {count}
</button>
```

The `e` is a **synthetic event** — React's cross-browser wrapper. You don't need to unsubscribe; React handles cleanup.

## Conditional Rendering

C# uses `if/else`:

```csharp
if (isLoggedIn)
    return "<button>Logout</button>";
else
    return "<button>Login</button>";
```

React uses expressions:

```tsx
return (
  <>
    {isLoggedIn && <button>Logout</button>}
    {!isLoggedIn && <button>Login</button>}
  </>
);
```

The `&&` operator returns the right side if the left is truthy. For if/else, use ternary:

```tsx
{isLoggedIn ? <LogoutButton /> : <LoginButton />}
```

## Lists

C#'s `foreach`:

```csharp
var items = new List<string> { "a", "b", "c" };
var html = "<ul>";
foreach (var item in items)
    html += $"<li>{item}</li>";
html += "</ul>";
```

React's `map`:

```tsx
<ul>
  {items.map((item, index) => (
    <li key={index}>{item}</li>
  ))}
</ul>
```

The `key` prop helps React identify which items changed. Use stable IDs when possible, not index.

## Exercises

1. **Counter**: Create a counter with increment, decrement, and reset buttons
2. **Todo List**: Add items via input field, mark complete, delete items
3. **Conditional Display**: Show empty state when no todos exist
4. **Props Refactor**: Extract a `TodoItem` component that receives `todo` and `onToggle` props

## Project Structure

```
project/
├── index.html
├── package.json
├── tsconfig.json
├── vite.config.ts
└── src/
    ├── main.tsx
    └── App.tsx
```

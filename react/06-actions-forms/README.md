# Module 06: React 19 Actions & Forms

## Learning Objectives
- Use `<form action={fn}>` for form-level actions
- Track form state with `useActionState`
- Show pending state with `useFormStatus`
- Implement optimistic updates with `useOptimistic`
- Validate forms with Zod

## Forms Before React 19

Before React 19, forms required manual `onSubmit` handlers and local state:

```tsx
function OldForm() {
    const [name, setName] = useState('')
    const [error, setError] = useState('')
    const [pending, setPending] = useState(false)

    const handleSubmit = async (e: FormEvent) => {
        e.preventDefault()
        setPending(true)
        try {
            await submitToApi(name)
        } catch (err) {
            setError(err.message)
        } finally {
            setPending(false)
        }
    }
}
```

## `<form action={fn}>` — React 19 Actions

React 19 introduces form-level actions — a function passed to the `action` prop:

```tsx
async function submitName(formData: FormData) {
    const name = formData.get('name')
    await submitToApi(name)
}

function Form() {
    return (
        <form action={submitName}>
            <input name="name" required />
            <button type="submit">Submit</button>
        </form>
    )
}
```

The `FormData` API is like reading `Request.Form` in ASP.NET:

```csharp
public async Task<IActionResult> Submit(IFormCollection form)
{
    var name = form["name"];
    await SubmitToApi(name);
}
```

## `useActionState` — Form State + Pending

`useActionState` combines form submission logic with state tracking:

```tsx
const [state, formAction, pending] = useActionState(
    async (prevState: State, formData: FormData) => {
        const name = formData.get('name')
        if (!name) return { error: 'Name is required' }
        await submitToApi(name)
        return { success: true }
    },
    { error: null, success: false }
)
```

This replaces the manual `useState` + `useEffect` pattern. The action receives the previous state for accumulator patterns.

## `useFormStatus` — Child Reads Parent Form

A child component can read its parent form's pending status:

```tsx
function SubmitButton() {
    const { pending } = useFormStatus()
    return <button disabled={pending}>{pending ? 'Saving...' : 'Save'}</button>
}
```

No prop drilling needed. Like `[CascadingParameter]` in Blazor, but specific to forms.

## `useOptimistic` — Optimistic UI

Show the expected result before the server confirms:

```tsx
function MessageList({ messages, sendMessage }: Props) {
    const [optimisticMessages, addOptimistic] = useOptimistic(
        messages,
        (state, newMessage: string) => [...state, { text: newMessage, pending: true }]
    )

    async function formAction(formData: FormData) {
        const text = formData.get('message') as string
        addOptimistic(text)
        await sendMessage(text)  // may fail — revert on error
    }
}
```

## Validation with Zod

C# uses data annotations:

```csharp
public class RegisterRequest
{
    [Required, StringLength(100)]
    public string Name { get; set; }

    [Required, EmailAddress]
    public string Email { get; set; }

    [Required, MinLength(8)]
    public string Password { get; set; }
}
```

Zod achieves the same with a schema:

```tsx
import { z } from 'zod'

const RegisterSchema = z.object({
    name: z.string().min(1, 'Name is required').max(100),
    email: z.string().email('Invalid email'),
    password: z.string().min(8, 'Password must be at least 8 characters'),
})
```

## Controlled vs Uncontrolled Inputs

| Controlled | Uncontrolled |
|---|---|
| `value` + `onChange` state | `ref` or `name` attribute |
| Every keystroke re-renders | FormData on submit |
| Better for instant validation | Better for large forms |
| More boilerplate | Less code |

React 19 encourages **uncontrolled inputs with `name` attributes** since `FormData` handles reading values.

## Exercises

1. Build a multi-step registration form (step 1: name/email, step 2: password, step 3: review)
2. Validate each step with Zod
3. Use `useActionState` for form submission
4. Use `useFormStatus` for submit button loading state
5. Use `useOptimistic` for a "preview" of submitted data
6. Handle server errors gracefully

## Project Structure

```
project/
├── src/
│   ├── actions.ts
│   ├── RegistrationForm.tsx
│   ├── App.tsx
│   ├── main.tsx
├── index.html
├── package.json
├── tsconfig.json
└── vite.config.ts
```

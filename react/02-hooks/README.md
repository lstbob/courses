# Module 02: Hooks — useState & useEffect

## Learning Objectives
- Understand `useEffect` as a replacement for lifecycle methods
- Manage loading, success, and error states
- Create custom hooks for data fetching
- Understand the dependency array mental model

## From Lifecycle Methods to Effects

In C# desktop/mobile frameworks, you override lifecycle methods:

```csharp
protected override void OnInitialized()
{
    // componentDidMount equivalent
    LoadData();
}

protected override void OnParametersSet()
{
    // componentDidUpdate equivalent
    ReloadIfNeeded();
}

public void Dispose()
{
    // componentWillUnmount equivalent
    Unsubscribe();
}
```

React replaces all three with `useEffect`:

```tsx
// componentDidMount
useEffect(() => {
    LoadData()
}, [])

// componentDidUpdate (when userId changes)
useEffect(() => {
    ReloadIfNeeded(userId)
}, [userId])

// componentWillUnmount
useEffect(() => {
    Subscribe()
    return () => Unsubscribe()  // cleanup
}, [])
```

## The Dependency Array Mental Model

Forget "lifecycle events." Think **synchronization**:

> `useEffect` synchronizes your component with the outside world (APIs, subscriptions, DOM).

- `[]` — run once when mounted, cleanup on unmount
- `[a, b]` — re-run when `a` or `b` change
- `undefined` — run on every render (rarely needed)

If you find yourself listing dependencies manually, use the `exhaustive-deps` ESLint rule.

## Loading/Error Pattern

A discriminated union type cleanly models async state:

```tsx
type State<T> =
  | { status: 'loading' }
  | { status: 'success'; data: T }
  | { status: 'error'; error: string }
```

This is analogous to:

```csharp
public class ApiResult<T>
{
    public bool IsLoading { get; set; }
    public T? Data { get; set; }
    public string? Error { get; set; }
}
```

But TypeScript's discriminated unions are safer — you can't access `data` when `status === 'loading'` without a type guard.

## Custom Hook: `useFetch`

Custom hooks are the primary code reuse mechanism in React. Unlike C# where you'd create a service class:

```csharp
public class WeatherService : IWeatherService
{
    public async Task<WeatherData> GetForecastAsync(string city) { ... }
}

// In component:
protected override async Task OnInitializedAsync()
{
    data = await weatherService.GetForecastAsync("London");
}
```

In React, you create a **custom hook** that encapsulates state + effect:

```tsx
function useFetch<T>(url: string): State<T> {
    const [state, setState] = useState<State<T>>({ status: 'loading' })

    useEffect(() => {
        let cancelled = false
        setState({ status: 'loading' })

        fetch(url)
            .then(res => res.json())
            .then(data => {
                if (!cancelled) setState({ status: 'success', data })
            })
            .catch(err => {
                if (!cancelled) setState({ status: 'error', error: err.message })
            })

        return () => { cancelled = true }
    }, [url])

    return state
}
```

The `cancelled` flag prevents setting state on an unmounted component (equivalent to `Dispose`).

## Open-Meteo API

We'll use the free Open-Meteo API (no key required):

```
GET https://api.open-meteo.com/v1/forecast?latitude=51.5&longitude=-0.12&current_weather=true
```

## Exercises

1. Build a `WeatherDashboard` component that fetches weather for a city
2. Add loading spinner, error message, and data display
3. Add a city selector (dropdown or search input)
4. Refactor fetching into a reusable `useFetch` hook
5. Handle race conditions (rapid city changes)

## Project Structure

```
project/
├── src/
│   ├── main.tsx
│   ├── App.tsx
│   ├── WeatherDashboard.tsx
│   └── useFetch.ts
├── index.html
├── package.json
├── tsconfig.json
└── vite.config.ts
```

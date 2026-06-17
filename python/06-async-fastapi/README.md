# Module 06: Async Python & FastAPI — Cooperative Concurrency and Auto-documented APIs

## Overview
Python's `async`/`await` (3.5+) brings cooperative concurrency without threads or callbacks. FastAPI leverages type hints for request validation, serialization, and auto-generated OpenAPI docs — a modern alternative to ASP.NET Core.

## Key C# → Python Concepts

### async def / await vs async Task / await
```python
# Python
async def fetch_data(url: str) -> dict[str, Any]:
    async with httpx.AsyncClient() as client:
        resp = await client.get(url)
        return resp.json()
```

```csharp
// C#
async Task<Dictionary<string, object>> FetchDataAsync(string url)
{
    using var client = new HttpClient();
    var resp = await client.GetAsync(url);
    return resp.Content.ReadFromJsonAsync<Dictionary<string, object>>();
}
```

Key difference: Python uses `async def` (not `async Task<T>`), and awaits on `awaitable` objects (coroutines, tasks, futures).

### asyncio.run(main()) vs Implicit Event Loop
```python
# Python — must explicitly create and run the event loop
async def main() -> None:
    result = await fetch_data("https://api.example.com")
    print(result)

if __name__ == "__main__":
    asyncio.run(main())  # creates loop, runs, closes
```

```csharp
// C# — event loop implicit (ASP.NET) or built-in (Console)
await MainAsync();  // compiler auto-generates the loop
```

C# `async Main()` is syntactic sugar. Python requires `asyncio.run()` or `loop.run_until_complete()`.

### asyncio.gather vs Task.WhenAll
```python
# Python
async def fetch_all(urls: list[str]) -> list[dict[str, Any]]:
    async with httpx.AsyncClient() as client:
        tasks = [client.get(url) for url in urls]
        results = await asyncio.gather(*tasks)
        return [r.json() for r in results]
```

```csharp
// C#
async Task<List<Dictionary<string, object>>> FetchAllAsync(List<string> urls)
{
    using var client = new HttpClient();
    var tasks = urls.Select(u => client.GetAsync(u));
    var results = await Task.WhenAll(tasks);
    return results.Select(r => r.Content.ReadFromJsonAsync<Dictionary<string, object>>()).ToList();
}
```

`asyncio.gather(*tasks)` vs `Task.WhenAll(tasks)`. Both run tasks concurrently.

### FastAPI vs ASP.NET Core
```python
# Python — FastAPI
from fastapi import FastAPI
from pydantic import BaseModel

app = FastAPI()

class Item(BaseModel):
    name: str
    price: float

@app.get("/items/{item_id}")
async def get_item(item_id: int) -> Item:
    return Item(name="Widget", price=9.99)
```

```csharp
// C# — ASP.NET Core
[ApiController]
[Route("[controller]")]
public class ItemsController : ControllerBase
{
    [HttpGet("{id}")]
    public async Task<Item> GetItem(int id)
    {
        return new Item { Name = "Widget", Price = 9.99 };
    }
}

public record Item(string Name, double Price);
```

FastAPI uses type hints for validation + serialization automatically. No separate controller class needed.

### Pydantic Models vs C# Records + Data Annotations
```python
# Python — Pydantic
from pydantic import BaseModel, Field

class StockPrice(BaseModel):
    symbol: str = Field(..., min_length=1, max_length=5)
    price: float = Field(..., gt=0)
    change: float
```

```csharp
// C# — record + data annotations
public record StockPrice(
    [Required, MinLength(1), MaxLength(5)] string Symbol,
    [Range(0, double.MaxValue)] double Price,
    double Change
);
```

Pydantic validates at construction time, generates JSON Schema, and powers FastAPI's OpenAPI docs.

### httpx.AsyncClient vs HttpClient
```python
# Python — httpx
async with httpx.AsyncClient() as client:
    resp = await client.get("https://api.example.com/stocks/AAPL")
    data = resp.json()
```

```csharp
// C# — HttpClient
using var client = new HttpClient();
var resp = await client.GetAsync("https://api.example.com/stocks/AAPL");
var data = await resp.Content.ReadFromJsonAsync<StockPrice>();
```

httpx has a similar API to `requests` (synchronous) but supports async natively.

| C# | Python |
|----|--------|
| `async Task<T> Foo()` | `async def foo() -> T` |
| `await Task.WhenAll(t1, t2)` | `await asyncio.gather(t1, t2)` |
| `HttpClient` | `httpx.AsyncClient` |
| `[ApiController]` | `app = FastAPI()` |
| `record` + data annotations | Pydantic `BaseModel` |

## Project: Stock Price Lookup API

Build a FastAPI server with a single endpoint that fetches real stock data from an external API using `httpx.AsyncClient`.

### Exercises
1. ✅ Create a FastAPI app with a `/stock/{symbol}` endpoint
2. ✅ Define a Pydantic `StockPrice` model (symbol, price, change, timestamp)
3. ✅ Use `httpx.AsyncClient` to fetch from a mock/fake stock API
4. ✅ Add error handling for invalid symbols (HTTP 404)
5. ✅ Run multiple concurrent requests with `asyncio.gather`
6. (Bonus) Add a `/stocks` endpoint that accepts multiple symbols via query params
7. (Bonus) Add async background task to log every request

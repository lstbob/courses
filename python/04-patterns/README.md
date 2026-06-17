# Module 04: Pythonic Patterns — Decorators, Context Managers, Generators

## Overview
Build an ETL pipeline that streams a large CSV, transforms rows using generator pipelines, and writes output. You'll learn three Python features that have no direct C# equivalent.

## Key Concepts

### Generators: `yield` vs `yield return`

```python
# Python — lazy sequence via generator
def read_rows(path: str):
    with open(path) as f:
        for line in f:
            yield line.strip().split(",")
```

```csharp
// C# — lazy sequence via yield return
IEnumerable<string[]> ReadRows(string path)
{
    using var reader = new StreamReader(path);
    while (!reader.EndOfStream)
        yield return reader.ReadLine()!.Split(',');
}
```

Generators maintain state between calls — their stack frame is suspended at `yield` and resumed on next iteration. This is how Python implements lazy evaluation without `IEnumerable<T>`.

### Generator Expressions

```python
squares = (x * x for x in range(10))  # lazy, not a list!
print(list(squares))  # [0, 1, 4, 9, 16, 25, 36, 49, 64, 81]
```

Generator expressions are the lazy version of list comprehensions — they produce values one at a time.

### Chaining Generators (Pipeline Pattern)

```python
def parse_rows(rows):
    for row in rows:
        yield [float(c) if "." in c else int(c) for c in row]

def filter_valid(rows):
    for row in rows:
        if all(isinstance(v, (int, float)) for v in row):
            yield row

pipeline = filter_valid(parse_rows(read_rows("data.csv")))
```

Each stage feeds the next lazily — no intermediate lists. This is Python's equivalent of LINQ's deferred execution.

### Decorators

```python
import time
from functools import wraps

def timer(func):
    @wraps(func)
    def wrapper(*args, **kwargs):
        start = time.perf_counter()
        result = func(*args, **kwargs)
        elapsed = time.perf_counter() - start
        print(f"{func.__name__} took {elapsed:.3f}s")
        return result
    return wrapper

@timer
def slow_function():
    ...
```

| Python | C# |
|---|---|
| `@decorator` | `[Attribute]` |
| Runtime wrapping | Compile-time metadata |
| Can modify behavior | Typically metadata-only |
| `functools.wraps` preserves metadata | Attributes baked into assembly |

### Context Managers

```python
# Class-based
class ManagedFile:
    def __init__(self, path: str):
        self.path = path

    def __enter__(self):
        self.file = open(self.path)
        return self.file

    def __exit__(self, exc_type, exc_val, exc_tb):
        self.file.close()

with ManagedFile("data.csv") as f:
    data = f.read()
```

```python
# Generator-based (simpler)
from contextlib import contextmanager

@contextmanager
def managed_file(path: str):
    f = open(path)
    try:
        yield f
    finally:
        f.close()
```

```csharp
// C# — IDisposable + using
using var reader = new StreamReader("data.csv");
var content = reader.ReadToEnd();
```

### `@contextmanager` with `yield`

The `@contextmanager` decorator converts a generator into a context manager. The `yield` splits `__enter__` (before yield) from `__exit__` (after yield, in finally):

```python
@contextmanager
def database_session(conn_string: str):
    conn = create_connection(conn_string)
    try:
        yield conn
    finally:
        conn.close()
```

## Project: ETL Pipeline

Build a streaming ETL pipeline that:
1. Reads a large CSV of sales data
2. Transforms rows (parse, clean, validate)
3. Filters rows (reject missing values, negative prices)
4. Writes transformed data to output CSV

### Requirements
- Use generators for lazy row-by-row processing
- Use `@contextmanager` for database/file session (or `@timer` decorator)
- Build a composable pipeline: `read → parse → filter → transform → write`
- Use generator expressions where appropriate

### Exercises
1. Add a `@retry(max_attempts=3)` decorator for flaky API calls
2. Add a `@log_calls` decorator that prints function name + args
3. Create a `batch(n)` generator that yields chunks of rows
4. Add an `@timer` decorator to measure each pipeline stage
5. Compare memory usage of streaming vs loading all at once

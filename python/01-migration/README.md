# Module 01: The Great Migration — From C# to Python

## Overview
This module bridges the gap between C# and Python by porting a familiar tool: a CSV sales analyzer. You'll learn Python's syntax through direct comparisons to C#.

## Key C# → Python Concepts

### Dynamic Typing vs Static Typing
```python
# Python — dynamic, runtime-checked
value = 42        # int
value = "hello"   # now str — perfectly legal
```

```csharp
// C# — static, compile-time checked
int value = 42;
value = "hello";  // ❌ CS0029: cannot implicitly convert
```

Python trades compile-time safety for rapid prototyping. Type hints (Module 02) add optional static checking.

### Indentation vs Braces
```python
# Python — indentation defines blocks
for item in items:
    if item > 0:
        print(item)
```

```csharp
// C# — braces define blocks
for (var item in items)
{
    if (item > 0)
    {
        Console.WriteLine(item);
    }
}
```

Python enforces consistent indentation (PEP 8: 4 spaces). No `{}`, no `end`, no `;;`.

### `with open()` vs `using` / `StreamReader`
```python
# Python — context manager
with open("data.csv") as f:
    content = f.read()
# file auto-closed
```

```csharp
// C# — IDisposable
using (var reader = new StreamReader("data.csv"))
{
    var content = reader.ReadToEnd();
}
```

### List Comprehensions vs LINQ
```python
# Python — comprehension
squares = [x * x for x in range(10) if x % 2 == 0]
```

```csharp
// C# — LINQ
var squares = Enumerable.Range(0, 10)
    .Where(x => x % 2 == 0)
    .Select(x => x * x)
    .ToList();
```

### `self` Explicit vs `this` Implicit
```python
class Point:
    def __init__(self, x, y):
        self.x = x          # self is explicit parameter
        self.y = y
```

```csharp
class Point
{
    public Point(int x, int y)
    {
        this.x = x;         // this is implicit, optional
        this.y = y;
    }
}
```

### No `new` Keyword
```python
p = Point(3, 4)    # no "new" keyword
items = [1, 2, 3]  # no "new List<int> { 1, 2, 3 }"
```

```csharp
var p = new Point(3, 4);
var items = new List<int> { 1, 2, 3 };
```

### `if __name__ == "__main__":` Pattern
```python
# Python — script guard
def main():
    print("Hello")

if __name__ == "__main__":
    main()
```

This prevents execution when the module is imported. C# uses top-level statements (or `Main()` in a `class Program`).

### `pip`/`uv` vs NuGet
```bash
# Python
pip install pandas requests    # or: uv add pandas requests
pip install -r requirements.txt
python -m venv .venv
```

```bash
# C#
dotnet add package Newtonsoft.Json
dotnet restore
```

## Project: CSV Sales Analyzer

Port this C# pseudocode to Python without any external dependencies (stdlib only).

### Requirements
1. Read `sales.csv` (columns: `date,product,category,price,quantity`)
2. Compute per-column stats:
   - `price`: total, average, min, max
   - `quantity`: total, average, min, max
3. Print results formatted neatly

### Exercises
1. ✅ Implement the basic analyzer
2. Add a `--summary` flag that shows only grand totals
3. Add error handling for malformed rows (try/report/skip)
4. Write a lambda/sort: find top-3 products by revenue (`price * quantity`)
5. Split the analyzer into importable module(s) with `if __name__ == "__main__":`

## C# Reference (Pseudocode)

```csharp
var lines = File.ReadAllLines("sales.csv");
var headers = lines[0].Split(',');
var rows = lines.Skip(1).Select(l => l.Split(','));

var prices = rows.Select(r => double.Parse(r[3]));
var quantities = rows.Select(r => int.Parse(r[4]));

Console.WriteLine($"Total Price: {prices.Sum()}");
Console.WriteLine($"Avg  Price: {prices.Average()}");
Console.WriteLine($"Min  Price: {prices.Min()}");
Console.WriteLine($"Max  Price: {prices.Max()}");
```

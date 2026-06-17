# Module 02: Type Hints & Testing — Gradual Typing and Pytest

## Overview
Add static types and automated tests to Python code. Python's type system is *gradual* — optional but enforceable via `mypy`. Testing uses the lightweight `pytest` framework.

## Key C# → Python Concepts

### Type Annotations vs Static Typing
```python
# Python — optional, checked by mypy
def avg(data: list[float]) -> float:
    return sum(data) / len(data)

value: int | None = None       # Union type (3.10+ syntax)
config: dict[str, Any] = {}    # generic container
```

```csharp
// C# — mandatory, checked by compiler
double Avg(List<double> data) => data.Average();
int? value = null;
Dictionary<string, object> config = new();
```

Python is *still dynamically typed at runtime* — hints are metadata, not enforced.

### Protocol vs C# Interfaces (Structural Typing)
```python
from typing import Protocol

class Drawable(Protocol):
    def draw(self) -> None: ...

def render(obj: Drawable) -> None:
    obj.draw()

class Circle:           # no "implements Drawable"
    def draw(self) -> None:
        print("Circle") # satisfies protocol structurally
```

```csharp
interface IDrawable { void Draw(); }
class Circle : IDrawable  // explicit implementation
{
    public void Draw() => Console.WriteLine("Circle");
}
```

C# interfaces are *nominal* (must declare `: IDrawable`). Python Protocols are *structural* (duck typing with a type-checkable shape).

### @dataclass vs C# Records
```python
from dataclasses import dataclass

@dataclass
class Point:
    x: float
    y: float

p = Point(3, 4)
print(p)           # Point(x=3, y=4) — auto __repr__
p2 = Point(3, 4)
print(p == p2)     # True — auto __eq__
```

```csharp
record Point(double X, double Y);
var p = new Point(3, 4);
Console.WriteLine(p);            // Point { X = 3, Y = 4 }
Console.WriteLine(p == new(3,4));// True
```

Both generate `ToString`/`__str__`, `Equals`/`__eq__`, `GetHashCode`/`__hash__`.

### pytest vs xUnit / NUnit
```python
# Python — pytest (function-based)
def test_addition():
    assert 1 + 1 == 2

@pytest.mark.parametrize("a,b,expected", [
    (1, 1, 2),
    (2, 3, 5),
    (0, 0, 0),
])
def test_add(a, b, expected):
    assert add(a, b) == expected
```

```csharp
// C# — xUnit
[Theory]
[InlineData(1, 1, 2)]
[InlineData(2, 3, 5)]
[InlineData(0, 0, 0)]
public void Add_ReturnsSum(int a, int b, int expected)
{
    Assert.Equal(expected, Add(a, b));
}
```

`assert` is a keyword (not `Assert.Equal`). `parametrize` replaces `[Theory][InlineData]`.

### Fixtures vs [SetUp]
```python
# Python — pytest fixtures (injected by name)
@pytest.fixture
def sample_data() -> list[int]:
    return [1, 2, 3, 4, 5]

def test_avg(sample_data: list[int]):
    assert avg(sample_data) == 3.0
```

```csharp
// C# — xUnit IClassFixture / [SetUp]
public class TestClass : IClassFixture<SetupData>
{
    [Fact]
    public void TestAvg()
    {
        Assert.Equal(3.0, Avg(_data));
    }
}
```

Fixtures are function-scoped, composable, and don't need base classes.

### Mypy Strict Mode
```bash
mypy --strict .
```

| C# | Python |
|----|--------|
| Compiler errors | `mypy` errors |
| `dotnet build` | `mypy --strict .` |
| `Nullable<T>` | `T \| None` or `Optional[T]` |
| `interface IFoo` | `class Foo(Protocol)` |

## Project: CSV Stats Analyzer with Types + Tests

Enhance the Module 01 CSV analyzer with full type annotations and pytest tests.

### Exercises
1. ✅ Add type hints to all functions — `list[float]`, `dict[str, float]`, `Optional`
2. ✅ Add a `@dataclass` for `SalesRecord` (or `StatsResult`)
3. ✅ Create a `StatsProvider(Protocol)` that analyzers can implement
4. ✅ Write parametrized tests for `compute_stats`
5. ✅ Write a pytest fixture that provides sample CSV rows
6. Run `mypy --strict .` and fix all issues
7. (Bonus) Add a test that reads `sales.csv` and asserts known values

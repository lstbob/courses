# Module 05: Dunders & Pattern Matching — Operator Overloading and Structural Pattern Matching

## Overview
Python's "dunder" (double-underscore) methods let your objects hook into every language operator and built-in function. Combined with `match/case` structural pattern matching (3.10+), you get a powerful toolkit for building expressive DSLs.

## Key C# → Python Concepts

### \_\_init\_\_, \_\_repr\_\_, \_\_str\_\_ vs Constructors / ToString()
```python
class Point:
    def __init__(self, x: float, y: float):   # constructor
        self.x = x
        self.y = y

    def __repr__(self) -> str:                 # debug: Point(3.0, 4.0)
        return f"Point({self.x}, {self.y})"

    def __str__(self) -> str:                  # display: (3.0, 4.0)
        return f"({self.x}, {self.y})"
```

```csharp
record Point(double X, double Y);
// ToString() → "Point { X = 3, Y = 4 }"
```

`__repr__` is for developers (what you see in the REPL). `__str__` is for users (`print()`).

### \_\_eq\_\_ + \_\_hash\_\_ vs Equals() + GetHashCode()
```python
class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y

    def __eq__(self, other: object) -> bool:
        if not isinstance(other, Point):
            return NotImplemented
        return self.x == other.x and self.y == other.y

    def __hash__(self) -> int:
        return hash((self.x, self.y))  # tuple-based hash
```

```csharp
record Point(double X, double Y);
// auto-generated Equals / GetHashCode
```

Always implement `__hash__` when you implement `__eq__` (or use `@dataclass(frozen=True)`).

### \_\_add\_\_, \_\_mul\_\_ vs Operator Overloading
```python
class Vector:
    def __init__(self, x: float, y: float):
        self.x = x
        self.y = y

    def __add__(self, other: "Vector") -> "Vector":
        return Vector(self.x + other.x, self.y + other.y)

    def __mul__(self, scalar: float) -> "Vector":
        return Vector(self.x * scalar, self.y * scalar)

    def __rmul__(self, scalar: float) -> "Vector":
        return self * scalar  # handles 3 * v
```

```csharp
record Vector(double X, double Y)
{
    public static Vector operator +(Vector a, Vector b) => new(a.X + b.X, a.Y + b.Y);
    public static Vector operator *(Vector v, double s) => new(v.X * s, v.Y * s);
}
```

`__radd__`, `__rmul__` handle reversed operands (e.g., `3 * v` where `int.__mul__` doesn't know `Vector`).

### Structural Pattern Matching: `match/case` vs C# Switch
```python
# Python 3.10+
def evaluate(expr: object) -> int:
    match expr:
        case ("add", int(x), int(y)):
            return x + y
        case ("mul", x, y) if isinstance(x, int) and isinstance(y, int):
            return x * y
        case int(n):
            return n
        case _:
            raise ValueError(f"Unknown expression: {expr}")
```

```csharp
// C# switch expression
return expr switch
{
    ("add", int x, int y) => x + y,
    ("mul", int x, int y) => x * y,
    int n => n,
    _ => throw new ArgumentException($"Unknown: {expr}")
};
```

| C# | Python |
|----|--------|
| `switch (x)` | `match x:` |
| `case 1:` | `case 1:` |
| `var x` | capture as name |
| `when x > 0` | `if x > 0` (guard) |
| `_` (discard) | `case _:` |
| positional patterns on tuples | tuple/list patterns |
| `{ Prop: value }` | dictionary / class patterns |

## Project: S-expression Calculator

An S-expression (`(+ 1 (* 2 3))`) is a Lisp-style nested list where the first element is the operator and the rest are operands. You'll parse and evaluate them using dunders + pattern matching.

### Exercises
1. ✅ Create `SExpr` class with `__init__`, `__repr__`, `__str__`
2. ✅ Implement `__eq__` and `__hash__` so identical expressions compare equal
3. ✅ Use `match/case` for the `evaluate` function — handle `+`, `-`, `*`, `/`
4. ✅ Handle nested expressions recursively
5. ✅ Support `int` and `float` operands
6. (Bonus) Add an `Env` class to support variables: `(+ x 5)`
7. (Bonus) Implement `__add__` / `__mul__` on SExpr to build expressions with `+`

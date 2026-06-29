# Module 1.06: Structs, Enums & Pattern Matching

## C# Bridge

In C#, an `enum` is just a named set of integers — it carries no data. To represent "a value that is one of several shapes," you reach for a class hierarchy or a `record` with a `switch` expression. Rust's enums are **algebraic data types**: each variant can carry different data, so one `enum` replaces a whole inheritance hierarchy.

| C# | Rust |
|----|------|
| `class` / `record` | `struct` (data) + `impl` (methods) |
| inheritance | none — use composition + traits |
| `enum` (named ints) | `enum` (each variant can carry data) |
| nullable reference / `?` | `Option<T>` (`Some`/`None`) |
| `try`/`catch`/`throw` | `Result<T, E>` (`Ok`/`Err`) |
| `switch` (non-exhaustive) | `match` (exhaustive — compiler enforces) |
| `is`/`as` casts | patterns + destructuring |

## Theory

### Structs

```rust
struct Point { x: f64, y: f64 }      // named fields
struct Color(u8, u8, u8);            // tuple struct
struct Unit;                          // unit struct (no data)

impl Point {
    fn new(x: f64, y: f64) -> Point { Point { x, y } }   // associated function (static)
    fn distance(&self, other: &Point) -> f64 {            // method (&self)
        ((self.x - other.x).powi(2) + (self.y - other.y).powi(2)).sqrt()
    }
}
```

There are no classes — data lives in a `struct`, behavior in an `impl` block. No inheritance; you compose with fields and share behavior with traits (module 7).

### Enums Carry Data

```rust
enum Token {
    Number(f64),
    Str(String),
    Bool(bool),
    Null,
    Ident(String),
}
```

This one type represents five different shapes. In C# you'd model this as an abstract `Token` base class with five subclasses — far more code.

### `Option<T>` — No Null

```rust
let maybe: Option<i32> = Some(5);   // or None
```

Rust has no `null`. Absence is `Option<T>`. You **cannot** forget to check — the type system forces you to handle `None` before accessing the value. This is C#'s nullable reference types, except mandatory and compiler-enforced everywhere.

### `Result<T, E>` — No Exceptions

```rust
fn parse(s: &str) -> Result<i32, std::num::ParseIntError> { s.parse() }

match parse("42") {
    Ok(n)  => println!("got {n}"),
    Err(e) => println!("error: {e}"),
}
```

Errors are values, returned in the type. No `throw`, no stack unwinding, no forgotten `catch`.

### `match` — Exhaustive Pattern Matching

```rust
match token {
    Token::Number(n) => println!("num {n}"),
    Token::Str(s)    => println!("str {s}"),
    Token::Bool(b)   => println!("bool {b}"),
    Token::Null      => println!("null"),
    Token::Ident(s)  => println!("id {s}"),
}
```

The compiler checks exhaustiveness — if you add a variant later and forget a `match` arm, it's a compile error. `switch` in C# only gained this with `switch` expressions on closed types, and only partially.

`if let` is the lightweight form for "I only care about one variant":
```rust
if let Token::Number(n) = token {
    println!("it's a number: {n}");
}
```

### The `?` Operator

`?` propagates `Err` early — like `throw` but explicit and type-checked:
```rust
fn parse_line(line: &str) -> Result<Vec<Token>, ParseError> {
    let mut out = Vec::new();
    for word in line.split_whitespace() {
        let t = parse_token(word)?;   // on Err, return Err immediately
        out.push(t);
    }
    Ok(out)
}
```

## Exercises

### Exercise 1: Token Enum

Define `Token` (variants: `Number(f64)`, `Str(String)`, `Bool(bool)`, `Null`, `Ident(String)`) and a `ParseError` enum (`Empty`, `Unknown(String)`). Derive `Debug, Clone` on `Token`.

### Exercise 2: Parse One Token

Implement `parse_token(s: &str) -> Result<Token, ParseError>`. Recognize `true`/`false`/`null`, numbers (`s.parse::<f64>()`), quoted strings (`"..."`), and bare identifiers (alphanumeric + `_`); else `Unknown`.

### Exercise 3: Parse a Line with `?`

Implement `parse_line(line: &str) -> Result<Vec<Token>, ParseError>` that splits on whitespace and parses each word with `?`. On the first bad token, the whole line fails.

### Exercise 4: Describe with `match`

Implement `describe(t: &Token) -> String` using `match` to produce a human-readable form. In `main`, parse `"42 true null \"hello\" x_1 @bad"` and either print each token's description or the error (use a `match` on the `Result`).

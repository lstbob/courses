# Module 1.01: Toolchain & Hello Rust

## C# Bridge

You know `dotnet new` → `dotnet run`. One command and the SDK restores packages, compiles, and the CLR JITs your code while a garbage collector manages memory. Rust is simpler: there is no runtime, no JIT, no GC. `cargo` is your `dotnet` — it builds, runs, tests, and manages dependencies — but the output is a single native binary.

When you run `cargo run`, cargo invokes `rustc` (the compiler), which takes your `.rs` source and produces a native executable. No intermediate IL, no runtime startup.

In C#, your code lives inside a `class`. `Main()` is a static method of a class. In Rust, `fn main()` is a standalone function — it is the only function the operating system knows about. There are no classes anywhere in Rust.

`println!` is a **macro**, not a function. The `!` is the giveaway. C#'s `Console.WriteLine($"Hello {name}")` uses interpolated strings; Rust's `println!("Hello {name}")` does the same with inline format args. The difference: the format string is checked at compile time — a wrong number of arguments is a build error, not a runtime `FormatException`.

## Theory

### The Cargo Pipeline

```
src/main.rs  →  [rustc]  →  target/debug/greeter
```

Cargo wraps `rustc` and manages the manifest (`Cargo.toml`), dependencies, and the `target/` output directory. Common commands:

| Command | Purpose |
|---------|---------|
| `cargo new <name>` | Scaffold a new binary crate |
| `cargo run` | Compile (if changed) and execute |
| `cargo run -- args` | Execute with arguments to the program |
| `cargo build` | Compile to `target/debug/` |
| `cargo build --release` | Optimized build to `target/release/` |
| `cargo check` | Type-check without producing a binary (fast) |
| `cargo fmt` | Format the code (like `dotnet format`) |
| `cargo clippy` | Lint (Rust's style + correctness lints) |
| `cargo test` | Run `#[test]` functions |

### `Cargo.toml` — The Manifest

```toml
[package]
name = "greeter"
version = "0.1.0"
edition = "2021"

[dependencies]
```

This is your `.csproj`. `[package]` describes the crate; `[dependencies]` lists external crates (NuGet equivalents), fetched from crates.io.

### `fn main()` Signatures

Two common forms:

```rust
fn main()                          // no args, no return
fn main() -> Result<(), Box<dyn std::error::Error>>  // with error propagation
```

There is no `argc`/`argv` parameter. Command-line arguments are read via `std::env::args()` at runtime, on demand. The `Result` return form lets you use the `?` operator in `main` (covered in module 6); for now we use the simple form.

The process exit code: `main` returning `()` → exit `0`; returning `Err` → exit non-zero.

### `println!` — Formatted Output

```rust
let name = "Ada";
let year = 2026;
println!("Hello, {name}! The year is {year}.");
println!("Positional: {0} {1} {0}", "a", "b");
println!("Debug: {:?}", vec![1, 2, 3]);
println!("Pretty: {:#?}", vec![1, 2, 3]);
```

Format specifiers: `{}` (Display), `{:?}` (Debug), `{:x}` (hex), `{:>10}` (right-align width 10), `{:.2}` (2 decimal places). Unlike C's `printf`, types are inferred from the arguments — but the trait must be implemented (`Display` or `Debug`).

### `use` — Bringing Items Into Scope

```rust
use std::env;        // like `using System;`
let args: Vec<String> = env::args().collect();
```

`use` brings crate items into scope. It is path-based, not namespace-based — there are no namespaces, only modules and crates.

## Debugging

Cargo's debug build includes full debug symbols by default. In nvim, set a breakpoint (`<leader>bp`), then `<leader>db` → **"Launch file (codelldb)"** → point at `target/debug/greeter`. Or from the CLI:

```bash
rust-gdb ./target/debug/greeter
# or: gdb ./target/debug/greeter
```

Common GDB commands (same as for C):
- `break main` — set breakpoint
- `run` — start
- `next` — step over
- `print args` — print a variable

## Exercises

### Exercise 1: Compile and Run

Create a program that prints `Hello, Rust!` and exits 0. Run it:
```bash
cargo run
echo $?
```

### Exercise 2: Command-Line Arguments

Modify the program to read arguments from `std::env::args()`. The first real argument (skipping the program name) is a name. Print `"Hello, <name>!"` for the first argument. If no argument is given, print `"Hello, world!"`.

```bash
cargo run -- Alice    # → Hello, Alice!
cargo run             # → Hello, world!
```

### Exercise 3: Debug Step-Through

Build with `cargo build`, then start `gdb ./target/debug/greeter` (or use nvim DAP). Set a breakpoint at `main`, step with `next`, and inspect the collected args vector. Use `quit` to exit.

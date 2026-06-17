# Module 02: Types, Zero Values, Slices, Maps

## Zero Values

Go has no `null` keyword. Every type has a **zero value** assigned automatically when declared without initialization:

| Type | Zero Value |
|---|---|
| `int`, `float64` | `0` |
| `bool` | `false` |
| `string` | `""` (empty string) |
| pointer, slice, map, channel, interface | `nil` |

```go
var x int       // x == 0
var s string    // s == ""
var p *Task     // p == nil
```

In C#, `default(int)` is `0`, `default(string)` is `null`, `default(bool)` is `false`. Go replaces `null` with type-appropriate zero values for value types, and `nil` for reference-like types (pointers, slices, maps, channels, interfaces).

The critical difference: you can safely use a zero-value string (it's `""`, not `null`). Calling `s.Length` on a zero-value string in Go is fine (it's 0). Calling `.Length` on a null string in C# throws `NullReferenceException`.

## No Implicit Conversions

Go requires **explicit casts** for all type conversions. There is no implicit widening:

```go
var i int = 42
var f float64 = float64(i)   // explicit cast required
var i2 int = int(f)          // explicit cast required

var x int64 = 5
var y int = int(x)           // int64 → int requires cast
```

In C#, `int i = 5; double d = i;` works implicitly. Go forces you to be explicit — every cast is intentional.

## Slices vs Arrays

Go has both **arrays** and **slices**. Arrays are fixed-size value types. Slices are dynamic views into arrays.

```go
// Array — fixed size, value type
var arr [3]int = [3]int{1, 2, 3}

// Slice — dynamic, reference-like
var sl []int = []int{1, 2, 3}
sl = append(sl, 4)          // append grows the slice
part := sl[1:3]             // slice expression: {2, 3}
```

In C#, arrays are reference types and `List<T>` is the dynamic collection. Go's slice is closer to `List<T>` but with built-in syntax:

| Operation | C# | Go |
|---|---|---|
| Create | `new List<int>{1,2,3}` | `[]int{1, 2, 3}` |
| Append | `list.Add(4)` | `sl = append(sl, 4)` |
| Range | `list[1..3]` | `sl[1:3]` |
| Length | `list.Count` | `len(sl)` |
| Copy | `list.ToArray()` | `copy(dst, src)` |

Slices are the most common collection type in Go. Arrays are rarely used directly.

## Maps

```go
m := map[string]int{"a": 1, "b": 2}
m["c"] = 3
v, ok := m["a"]   // v=1, ok=true
v2, ok2 := m["z"] // v2=0, ok2=false
delete(m, "a")
```

In C#, `Dictionary<string, int>`:

```csharp
var m = new Dictionary<string, int> { ["a"] = 1, ["b"] = 2 };
m.TryGetValue("a", out var v);  // two-value return pattern
```

Go's map access returns two values: the value and a boolean indicating presence. This is the idiomatic "comma ok" pattern used throughout Go (also for channel receives and type assertions).

## `make()` Function

`make()` is used to initialize slices, maps, and channels with specific sizes:

```go
sl := make([]int, 5)          // length=5, capacity=5, all zeros
sl2 := make([]int, 0, 10)     // length=0, capacity=10
m := make(map[string]int)     // empty map
ch := make(chan int, 10)      // buffered channel, capacity=10
```

Without `make`, a map literal works (`map[string]int{}`), but you can't add to a nil map. Always initialize maps with `make` or a literal.

## `encoding/json` with Struct Tags

Go uses struct tags for JSON serialization (like C# attributes but as raw strings):

```go
type Config struct {
    Host string `json:"host"`
    Port int    `json:"port,omitempty"`
}

data, _ := json.Marshal(cfg)      // vs JsonSerializer.Serialize
json.Unmarshal(raw, &cfg)         // vs JsonSerializer.Deserialize
```

C# comparison:

```csharp
class Config {
    [JsonPropertyName("host")]
    public string Host { get; set; }
    [JsonIgnore(Condition = JsonIgnoreCondition.WhenWritingDefault)]
    public int Port { get; set; }
}
```

Go tags are simpler but less type-safe — typos in tag strings won't be caught at compile time.

## Exercises

1. Declare variables of each basic type and print their zero values
2. Write a function that converts `int64` to `int32` and handles overflow
3. Create a slice of 5 ints, append 3 more, then slice to get elements 2-5
4. Build a frequency counter using `map[string]int`
5. Complete the JSON config parser in `project/config.go`
6. Create a struct with JSON tags and experiment with `Marshal`/`Unmarshal`
7. Compare Go's nil slices vs empty slices (both have len 0 but differ in nil check)

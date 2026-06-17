# Module 03: Signals & Reactivity

## Overview
Signals are Angular's primitive for reactive state. They replace the need for manual change detection, `StateHasChanged`, or complex observable pipelines. A signal is a value wrapper that tracks who reads it and notifies them when it changes.

## C# Comparison

Think of signals like `IObservable<T>` + `INotifyPropertyChanged` combined:

```csharp
// C# — manual notification
private int _count;
public int Count {
  get => _count;
  set { _count = value; OnPropertyChanged(); }
}
```

```typescript
// Angular — automatic
count = signal(0);
```

No property-changed events, no manual raising — Angular's template automatically re-renders where `count()` is used.

## Core Signal API

### signal()

Creates a writable signal with an initial value:

```typescript
const count = signal(0);        // initial value
count.set(5);                    // replace value
count.update(v => v + 1);       // derive new value from current
```

### computed()

Creates a read-only signal that derives from other signals:

```typescript
const doubled = computed(() => count() * 2);
const isEven = computed(() => count() % 2 === 0);
```

Computed signals are lazy and memoized — they only recalculate when dependencies change. Like `Select` in LINQ.

### effect()

Runs side effects when signals change:

```typescript
effect(() => {
  console.log(`Count changed to ${count()}`);
});
```

Effects automatically track signal dependencies. Like subscribing to `INotifyPropertyChanged` but automatic.

## Signal-Based Inputs & Outputs

Angular 21+ prefers signals for component communication:

```typescript
// In the CHILD
product = input<Product>();              // required input
label = input('default label');          // input with default
addToCart = output<Product>();           // output emitter

// In the PARENT template
<app-product-card [product]="item" (addToCart)="onAdd($event)" />
```

This replaces the older `@Input()` / `@Output()` decorators.

## Template Binding

```html
<p>Count: {{ count() }}</p>        <!-- auto-updates -->
<p>Doubled: {{ doubled() }}</p>    <!-- computed signal -->
<button (click)="count.update(c => c + 1)">+</button>
```

Signals in templates are auto-tracked — Angular knows exactly which bindings depend on which signals and only updates those DOM nodes.

## Why This Matters

In C#/Blazor, every `StateHasChanged()` call re-renders the entire component. Signals give fine-grained reactivity — only the specific DOM text node that reads `count()` gets updated. This means better performance with zero effort.

## Exercise

1. Create a `CounterComponent` with increment/decrement/reset buttons
2. Add computed signals: `doubled`, `squared`, `isPositive`
3. Use `effect()` to log changes to console
4. Create a `StatsComponent` that accepts signal-based inputs
5. Display min, max, average of a list of signals

## Files in this Module

- `project/` — starter code with `// TODO:` markers
- `solution/` — complete working solution

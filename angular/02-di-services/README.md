# Module 02: Dependency Injection & Services

## Overview
Angular's DI system is one of its defining features — it feels immediately familiar to C# developers. Services are singletons (by default), injectable into components, and follow the same "constructor injection" pattern as ASP.NET Core.

## C# vs Angular DI

| C# / ASP.NET Core | Angular |
|-------------------|---------|
| `services.AddSingleton<T>()` | `@Injectable({ providedIn: 'root' })` |
| `services.AddScoped<T>()` | `@Injectable({ providedIn: 'any' })` |
| `services.AddTransient<T>()` | component-level `providers: [T]` |
| Constructor injection | Constructor injection OR `inject()` function |

## Injectable Services

```typescript
@Injectable({ providedIn: 'root' })
export class LoggerService {
  log(message: string) { console.log(message); }
}
```

This is the Angular equivalent of:

```csharp
services.AddSingleton<LoggerService>();
```

The `providedIn: 'root'` makes the service available app-wide as a singleton.

## Injecting Services

### Constructor Injection (classic, most like C#)

```typescript
@Component({ ... })
export class ProductListComponent {
  constructor(private logger: LoggerService) { }
  //                                      ^
  // TypeScript access modifier auto-creates a field — like `readonly` in C#
}
```

Compare to C#:

```csharp
public class ProductListComponent {
  private readonly LoggerService _logger;
  public ProductListComponent(LoggerService logger) {
    _logger = logger;
  }
}
```

### inject() Function (modern, less boilerplate)

```typescript
@Component({ ... })
export class ProductListComponent {
  private logger = inject(LoggerService);
}
```

The `inject()` function is the **functional** approach — no constructor needed. This is preferred in Angular 21+ for its simplicity.

## Hierarchical Injectors

Each component gets its own child injector. If a service is provided at the component level, that component and its children get a new instance:

```typescript
@Component({
  providers: [LoggerService]  // new instance for this subtree
})
export class ProductListComponent { ... }
```

Compare to C# `AddScoped` — scoped per request. In Angular, it's scoped per component subtree.

## Services with Signals

Angular services can expose reactive state via signals:

```typescript
@Injectable({ providedIn: 'root' })
export class CartService {
  private itemsSignal = signal<Product[]>([]);
  readonly items = this.itemsSignal.asReadonly();

  addItem(product: Product) {
    this.itemsSignal.update(items => [...items, product]);
  }
}
```

Components consume this signal — any change auto-updates the template.

## Exercise

1. Create a `LoggerService` that logs messages to the console with timestamps
2. Create a `ConfigService` that provides app configuration values
3. Inject both services into a component using `inject()`
4. Create a `CartService` that maintains a signal-based product list
5. Display the cart count in a header component

## Files in this Module

- `project/` — starter code with `// TODO:` markers
- `solution/` — complete working solution

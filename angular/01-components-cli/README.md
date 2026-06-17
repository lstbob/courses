# Module 01: Components & Angular CLI

## Overview
Angular components are the building blocks of every UI. In the same way a C# class encapsulates data + behavior, an Angular component encapsulates template + logic + styles.

## Key Concepts

### Angular CLI vs .NET CLI

| C# / .NET | Angular |
|-----------|---------|
| `dotnet new sln` | `ng new my-app` |
| `dotnet new classlib` | `ng generate library` |
| `dotnet new webapi` | (just `ng new`) |
| `dotnet build` | `ng build` |
| `dotnet run` | `ng serve` |

### @Component Decorator

Where C# uses `[ApiController]` attributes, Angular uses the `@Component` decorator to attach metadata to a class:

```typescript
@Component({
  selector: 'app-product-card',
  template: `...`,
  styles: [`...`],
  standalone: true
})
export class ProductCardComponent { ... }
```

- **selector** — CSS tag name (like `<app-product-card>`)
- **template** — inline HTML or URL via `templateUrl`
- **styles** — inline or via `styleUrls`
- **standalone** — true by default in Angular 21+ (no NgModules needed)

### Component Communication

| C# Property | Angular |
|-------------|---------|
| `public string Name { get; set; }` | `@Input() name = ''` or `name = input('')` |
| `public event Action<Guid> OnSelected;` | `@Output() selected = new EventEmitter<Guid>()` or `selected = output<Guid>()` |

**Inputs** pass data IN to a child component. **Outputs** emit events OUT to a parent.

### Template Syntax

```html
<!-- Interpolation -->
<h1>{{ product.name }}</h1>

<!-- Property binding -->
<img [src]="product.imageUrl">

<!-- Event binding -->
<button (click)="addToCart()">Add</button>

<!-- Two-way binding -->
<input [(ngModel)]="product.name">
```

### Component Lifecycle

Like ASP.NET middleware pipeline, Angular components have lifecycle hooks:

- `ngOnInit()` — after first binding (like `OnInitialized` in Blazor)
- `ngOnChanges()` — when inputs change
- `ngOnDestroy()` — cleanup (like `IDisposable.Dispose()`)

## Exercise

1. Run `ng new product-app` to scaffold a new project
2. Generate `ProductListComponent` using `ng generate component`
3. Create a `ProductCardComponent` with `@Input() product` and `@Output() addToCart`
4. Use `*ngFor` (or `@for`) to render a list of products
5. Display product name, price, and an "Add to Cart" button

## Files in this Module

- `project/` — starter code with `// TODO:` markers
- `solution/` — complete working solution

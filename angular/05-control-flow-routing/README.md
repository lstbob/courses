# Module 05: Control Flow & Routing

## Overview
Angular 21+ ships with a new control flow syntax (`@if`, `@for`, `@switch`) that replaces structural directives like `*ngIf`. Combined with the Router, these make up the core of Angular app navigation and rendering.

## New Control Flow

### @if / @else

```html
@if (isLoggedIn()) {
  <app-dashboard />
} @else {
  <app-login />
}
```

Compare to C#:

```csharp
@if (isLoggedIn) {
  <Dashboard />
} else {
  <Login />
}
```

### @for

```html
@for (product of products(); track product.id) {
  <app-product-card [product]="product" />
} @empty {
  <p>No products found.</p>
}
```

`track` is required — like React's `key` prop, it helps Angular identify items for efficient updates. The `@empty` block is shown when the collection is empty.

### @switch

```html
@switch (status()) {
  @case ('loading') { <app-spinner /> }
  @case ('error')   { <app-error /> }
  @default          { <app-content /> }
}
```

### @defer (Lazy Loading)

Deferred blocks lazy-load their content when a condition is met:

```html
@defer (on viewport) {
  <app-heavy-component />
} @placeholder {
  <p>Loading...</p>
} @loading (minimum 500ms) {
  <app-spinner />
} @error {
  <p>Failed to load.</p>
}
```

Triggers include `on viewport`, `on interaction`, `on hover`, `on timer(5s)`, and `on immediate`.

## Router

### Defining Routes

```typescript
export const routes: Routes = [
  { path: '', redirectTo: 'products', pathMatch: 'full' },
  { path: 'products', loadComponent: () => import('./product-list.component') },
  { path: 'products/:id', loadComponent: () => import('./product-detail.component') },
  { path: 'cart', loadComponent: () => import('./cart.component') },
  { path: '**', redirectTo: 'products' }
];
```

`loadComponent` lazy-loads the component only when the route is navigated to — like lazy loading in ASP.NET MVC areas.

### Router Link

```html
<a [routerLink]="['/products', product.id]">View Details</a>
<button (click)="router.navigate(['/cart'])">Cart</button>
```

### Route Parameters

```typescript
id = input.required<string>();  // auto-populated from route param ':id'
```

### Route Guards

```typescript
export const authGuard: CanActivateFn = () => {
  const auth = inject(AuthService);
  return auth.isLoggedIn() ? true : inject(Router).createUrlTree(['/login']);
};
```

## Exercise

1. Create routes for products list, product detail, cart, and a catch-all
2. Use `@for` with `track` to render products
3. Use `@defer` to lazy-load a heavy analytics component "on viewport"
4. Implement a route guard that redirects unauthenticated users
5. Read route parameters with the `input()` function

## Files in this Module

- `project/` — starter code with `// TODO:` markers
- `solution/` — complete working solution

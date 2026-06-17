# Module 04: HTTP & Resources

## Overview
Angular provides a rich set of tools for HTTP communication — from the familiar `HttpClient` to modern declarative APIs like `resource()` and `httpResource()`.

## HttpClient vs .NET HttpClient

The Angular `HttpClient` is remarkably similar to `System.Net.Http.HttpClient`:

| C# | Angular |
|----|---------|
| `client.GetAsync(url)` | `client.get(url)` |
| `client.PostAsync(url, body)` | `client.post(url, body)` |
| `await response.Content.ReadAsAsync<T>()` | `firstValueFrom(client.get<T>(url))` |
| `DefaultRequestHeaders` | `HttpHeaders` or interceptors |
| `DelegatingHandler` (middleware) | `HttpInterceptorFn` |

## Modern Angular HTTP Approaches

### resource() (Angular 19+)

A declarative way to handle async data with built-in loading/error states:

```typescript
productResource = resource({
  request: () => this.id(),
  loader: ({ request: id }) => this.http.get<Product>(`/api/products/${id}`)
});
```

Provides reactive state: `productResource.value()`, `productResource.isLoading()`, `productResource.error()`.

### httpResource() (Angular 22+)

Even simpler — dedicated for HTTP:

```typescript
productsResource = httpResource<Product[]>(() => '/api/products');
```

### toSignal()

Bridge between RxJS Observables and Signals:

```typescript
products$ = this.http.get<Product[]>('/api/products');
products = toSignal(this.products$, { initialValue: [] });
```

## HttpClient Interceptors

Interceptors are functions that transform outgoing requests or incoming responses — like `DelegatingHandler` in .NET:

```typescript
export const authInterceptor: HttpInterceptorFn = (req, next) => {
  const token = inject(AuthService).getToken();
  const clone = req.clone({
    headers: req.headers.set('Authorization', `Bearer ${token}`)
  });
  return next(clone);
};
```

Register in `bootstrapApplication`:

```typescript
bootstrapApplication(AppComponent, {
  providers: [provideHttpClient(withInterceptors([authInterceptor]))]
});
```

## Error Handling

```typescript
http.get<Product[]>('/api/products').pipe(
  retry(2),
  catchError(err => {
    this.error.set(err.message);
    return of([]);
  })
);
```

This parallels C#'s Polly retry policies.

## Exercise

1. Create a `WeatherService` that fetches forecast data from a public API
2. Use `httpResource()` to load weather data declaratively
3. Display loading spinner, error message, and data states
4. Add an interceptor that logs all HTTP requests
5. Implement retry logic for failed requests

## Files in this Module

- `project/` — starter code with `// TODO:` markers
- `solution/` — complete working solution

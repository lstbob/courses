# Angular for C# Engineers — Learn-by-Doing

A progressive, project-based Angular curriculum for experienced C# developers. 7 modules covering Angular 21+ with standalone components, signals, and modern best practices.

## Modules

| # | Module | Project | Key C# Contrast |
|---|--------|---------|-----------------|
| 1 | **Components & CLI** | Product list app | `@Component` decorator, `@Input`/`@Output`, CLI vs `dotnet new` |
| 2 | **DI & Services** | Logger + config service | Constructor DI = ASP.NET Core; `providedIn: 'root'` |
| 3 | **Signals** | Counter + derived stats | `signal()`/`computed()` — fine-grained reactivity |
| 4 | **HTTP & Resources** | Weather dashboard | `HttpClient` + `resource()` declarative async |
| 5 | **Control Flow & Routing** | Product catalog | `@if`/`@for`/`@defer` + lazy routes |
| 6 | **RxJS & Signals** | Typeahead search | `switchMap` + `debounceTime`, `toSignal()` bridge |
| 7 | **Final** | Ticket Management App | Standalone + signals + router + SSR + testing |

## Quick Start

```bash
cd 01-components-cli/project
npm install
ng serve
```

# Module 07: Final — Ticket Management App

## Overview
This final module brings together everything from modules 1–6 into a complete, production-grade Angular application: a Ticket Management System with authentication, CRUD operations, real-time updates, server-side rendering, and testing.

## Architecture

```
src/
  app/
    auth/         Authentication service + guard
    tickets/      Ticket list, detail, form components
    dashboard/    Dashboard with statistics
    shared/       Shared UI components
    core/         HTTP interceptors, core services
  main.ts
  app.config.ts    App configuration + providers
  app.routes.ts    Route definitions
```

## What We're Building

- **Auth:** JWT-based login with route guards
- **Dashboard:** Statistics panel with signals and computed values
- **Ticket List:** Searchable, filterable, paginated ticket list
- **Ticket Detail:** Full ticket view with comments
- **Ticket Form:** Signal-based form for creating/editing tickets (Angular 22+ Signal Forms)
- **Real-time:** WebSocket updates via RxJS
- **SSR:** Angular Server-Side Rendering with incremental hydration
- **Tests:** Unit tests with Vitest + TestBed, E2E with Playwright

## Key Angular Features

### Signal Forms (Angular 22+)

```typescript
const form = new FormGroup({
  title: new FormControl('', Validators.required),
  description: new FormControl(''),
  priority: new FormControl('medium')
});

// All values are signals
const titleValue = form.controls.title.value;
const isValid = form.valid;
```

### Server-Side Rendering

```bash
ng add @angular/ssr
```

SSR improves SEO and initial load time. Incremental hydration means only interactive parts re-render on the client.

### Testing

```typescript
// Vitest + TestBed
import { ComponentFixture, TestBed } from '@angular/core/testing';

describe('TicketListComponent', () => {
  let component: TicketListComponent;
  let fixture: ComponentFixture<TicketListComponent>;

  beforeEach(() => {
    TestBed.configureTestingModule({
      imports: [TicketListComponent]
    });
    fixture = TestBed.createComponent(TicketListComponent);
    component = fixture.componentInstance;
  });

  it('should create', () => {
    expect(component).toBeTruthy();
  });
});
```

## Exercise

1. Implement JWT authentication with login/register pages
2. Create an auth guard that protects ticket routes
3. Build a ticket dashboard with signal-driven statistics
4. Implement CRUD operations using `httpResource()`
5. Add real-time ticket updates via WebSocket
6. Create signal-based forms for ticket creation
7. Configure SSR with `@angular/ssr`
8. Write unit tests for the ticket service
9. Add E2E test with Playwright for login flow

## Files in this Module

- `project/` — starter code with `// TODO:` markers
- `solution/` — complete working solution

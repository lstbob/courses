# Module 07: Final — SaaS Dashboard

## Learning Objectives
- Combine all modules into a full SaaS application
- Use Server Components for data pages, Client Components for interactivity
- Implement authentication with Server Actions
- Build dashboard layouts with route groups
- Write E2E tests with Playwright
- Prepare for deployment

## Architecture Overview

This module combines every concept from Modules 01–06:

```
app/
├── (auth)/            ← Route group (no layout inheritance)
│   ├── login/
│   │   └── page.tsx   ← Client Component (form)
│   └── layout.tsx     ← Auth-specific layout
├── dashboard/         ← Protected routes
│   ├── page.tsx       ← Server Component (data)
│   ├── settings/
│   │   └── page.tsx   ← Client Component (form)
│   └── layout.tsx     ← Dashboard layout with sidebar
├── layout.tsx         ← Root layout
└── page.tsx           ← Landing page (Server Component)
```

## Route Groups

Route groups `(groupName)` prevent layout nesting. In C#:

```csharp
// Areas in ASP.NET
app.MapAreaControllerRoute("Admin", "Admin", "Admin/{controller=Home}/{action=Index}");
```

In Next.js:

```
app/(marketing)/about/page.tsx   → /about
app/(auth)/login/page.tsx        → /login
```

Same URL path, different layouts.

## Authentication Pattern

We'll use a cookie-based session (simplified JWT):

```tsx
// Server Action
export async function login(formData: FormData) {
    const email = formData.get('email')
    const password = formData.get('password')

    const user = await authenticateUser(email, password)
    if (!user) return { error: 'Invalid credentials' }

    const session = await createSession(user.id)
    cookies().set('session', session, { httpOnly: true, secure: true })

    redirect('/dashboard')
}
```

Server Components check the session:

```tsx
export default async function DashboardPage() {
    const user = await getCurrentUser()  // reads cookie, fetches user
    if (!user) redirect('/login')

    const data = await fetchDashboardData(user.id)
    return <DashboardView user={user} data={data} />
}
```

## Testing with Playwright

Playwright is the E2E testing standard for web apps:

```tsx
import { test, expect } from '@playwright/test'

test('user can log in', async ({ page }) => {
    await page.goto('/login')
    await page.fill('[name="email"]', 'admin@example.com')
    await page.fill('[name="password"]', 'password123')
    await page.click('button[type="submit"]')
    await expect(page).toHaveURL('/dashboard')
    await expect(page.locator('h1')).toContainText('Dashboard')
})
```

## Deployment

Next.js apps deploy to Vercel with zero config:

```bash
npx next build
```

Or deploy to any Node.js server:

```bash
npm run build
node .next/standalone/server.js
```

## Exercises

1. Set up the full Next.js project with all routes
2. Implement authentication (login, logout, session)
3. Build the dashboard with stats from an API
4. Add settings page with form validation
5. Add E2E test coverage with Playwright
6. Run `next build` and verify no errors

## Project Structure

```
project/
├── app/
│   ├── layout.tsx
│   ├── page.tsx
│   ├── (auth)/
│   │   ├── layout.tsx
│   │   └── login/
│   │       └── page.tsx
│   └── dashboard/
│       ├── layout.tsx
│       ├── page.tsx
│       └── settings/
│           └── page.tsx
├── components/
│   └── Dashboard.tsx
├── lib/
│   └── auth.ts
├── actions/
│   └── auth.ts
├── package.json
├── next.config.ts
├── tsconfig.json
└── playwright.config.ts
```

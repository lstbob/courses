# Module 05: Server Components & Next.js

## Learning Objectives
- Understand Server Components vs Client Components
- Use file-based routing with Next.js App Router
- Fetch data directly in async Server Components
- Build mutations with Server Actions
- Use streaming with Suspense boundaries

## Server Components Are the Default

In Next.js App Router, **all components are Server Components by default**. You opt into client interactivity with `"use client"`.

This feels natural to C# developers:

```csharp
// ASP.NET MVC — data fetching happens on the server
public async Task<IActionResult> Index()
{
    var products = await _db.Products.ToListAsync();
    return View(products);
}
```

```tsx
// React Server Component — same pattern!
export default async function Page() {
    const products = await fetchProducts()
    return <ProductList products={products} />
}
```

Key insight: **Server Components run on the server, send only HTML to the client.** No JavaScript bundle for static content.

## Server vs Client Components

| Server Component | Client Component |
|---|---|
| Runs on server | Runs on client (browser) |
| Can be `async` | Cannot be `async` |
| No hooks, no state | Full hook access |
| No event handlers | Full event handler access |
| Smaller bundle | Includes JS |
| Direct DB access | Must call API |

**When to use `"use client"`:** Only when you need interactivity (state, effects, event handlers, browser APIs).

## File-Based Routing

Next.js uses the filesystem as the router:

```
app/
├── page.tsx          → /
├── layout.tsx        → shared layout for all children
├── blog/
│   ├── page.tsx      → /blog
│   └── [slug]/
│       └── page.tsx  → /blog/:slug
```

This is cleaner than ASP.NET's attribute routing:

```csharp
[Route("blog/{slug}")]
public async Task<IActionResult> Post(string slug) { ... }
```

## Server Actions

Server Actions are functions that run on the server, called from the client:

```tsx
// Server Action (can be in a separate file with "use server")
async function createPost(formData: FormData) {
    'use server'
    const title = formData.get('title')
    await db.Posts.CreateAsync(new Post { Title = title })
    revalidatePath('/blog')
}

// Client component calls it directly
<form action={createPost}>
    <input name="title" />
    <button type="submit">Create</button>
</form>
```

No API route needed. This is like ASP.NET's `[HttpPost]` action method, but colocated with the component.

## Streaming and Suspense

Suspense lets you show fallback UI while data loads:

```tsx
import { Suspense } from 'react'

export default function Page() {
    return (
        <div>
            <h1>Blog</h1>
            <Suspense fallback={<p>Loading posts...</p>}>
                <BlogPosts />
            </Suspense>
        </div>
    )
}

async function BlogPosts() {
    const posts = await fetchPosts()  // slow query
    return posts.map(p => <BlogCard key={p.id} post={p} />)
}
```

With `loading.tsx`, Next.js automatically wraps the page in Suspense:

```tsx
// app/blog/loading.tsx
export default function Loading() {
    return <p>Loading blog...</p>
}
```

## Exercises

1. Initialize a Next.js project in the project directory
2. Create layouts and nested routes for a blog
3. Build a Server Component that fetches blog posts from an API
4. Add a dynamic route `[slug]` for individual posts
5. Implement a Server Action to create new posts
6. Add `loading.tsx` for streaming UI

## Project Structure

```
project/
├── app/
│   ├── layout.tsx
│   ├── page.tsx
│   ├── loading.tsx
│   └── blog/
│       ├── page.tsx
│       ├── loading.tsx
│       └── [slug]/
│           └── page.tsx
├── components/
│   └── BlogCard.tsx
├── lib/
│   └── posts.ts
├── package.json
├── next.config.ts
└── tsconfig.json
```

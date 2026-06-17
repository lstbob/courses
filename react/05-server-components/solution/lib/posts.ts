export interface Post {
  id: number
  title: string
  body: string
  slug: string
}

function slugify(text: string): string {
  return text
    .toLowerCase()
    .replace(/[^a-z0-9]+/g, '-')
    .replace(/(^-|-$)/g, '')
}

export async function fetchPosts(): Promise<Post[]> {
  const res = await fetch('https://jsonplaceholder.typicode.com/posts?_limit=10')
  if (!res.ok) throw new Error(`HTTP ${res.status}: ${res.statusText}`)
  const data = await res.json() as Array<{ id: number; title: string; body: string }>
  return data.map(p => ({
    id: p.id,
    title: p.title,
    body: p.body,
    slug: `${slugify(p.title)}-${p.id}`,
  }))
}

export async function fetchPost(slug: string): Promise<Post | null> {
  const posts = await fetchPosts()
  return posts.find(p => p.slug === slug) ?? null
}

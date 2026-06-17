import Link from 'next/link'

interface Post {
  id: number
  title: string
  body: string
  slug: string
}

// TODO: Implement BlogCard component
// - Show post title, excerpt, and read more link
// - Link to /blog/{slug}
// - Clean card styling
// - This is a Server Component (no "use client")

export default function BlogCard({ post }: { post: Post }) {
  return (
    <div>
      {/* TODO: Card UI */}
    </div>
  )
}

import Link from 'next/link'

interface Post {
  id: number
  title: string
  body: string
  slug: string
}

export default function BlogCard({ post }: { post: Post }) {
  return (
    <div style={{
      border: '1px solid #e0e0e0',
      borderRadius: '8px',
      padding: '1.5rem',
      transition: 'box-shadow 0.2s',
    }}>
      <h2>{post.title}</h2>
      <p>{post.body.slice(0, 150)}...</p>
      <Link href={`/blog/${post.slug}`}>Read More →</Link>
    </div>
  )
}

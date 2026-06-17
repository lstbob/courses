import BlogCard from '@/components/BlogCard'
import { fetchPosts } from '@/lib/posts'

export default async function BlogPage() {
  const posts = await fetchPosts()

  if (posts.length === 0) {
    return (
      <div>
        <h1>Blog Posts</h1>
        <p>No posts yet. Check back soon!</p>
      </div>
    )
  }

  return (
    <div>
      <h1>Blog Posts</h1>
      <div style={{ display: 'flex', flexDirection: 'column', gap: '1rem' }}>
        {posts.map(post => (
          <BlogCard key={post.id} post={post} />
        ))}
      </div>
    </div>
  )
}

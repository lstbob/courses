import Link from 'next/link'
import { fetchPost, fetchPosts } from '@/lib/posts'
import { notFound } from 'next/navigation'

interface Props {
  params: Promise<{ slug: string }>
}

export default async function BlogPostPage({ params }: Props) {
  const { slug } = await params
  const post = await fetchPost(slug)

  if (!post) {
    notFound()
  }

  return (
    <div>
      <Link href="/blog">← Back to Blog</Link>
      <article>
        <h1>{post.title}</h1>
        <p style={{ whiteSpace: 'pre-wrap' }}>{post.body}</p>
      </article>
    </div>
  )
}

export async function generateStaticParams() {
  const posts = await fetchPosts()
  return posts.map(post => ({ slug: post.slug }))
}

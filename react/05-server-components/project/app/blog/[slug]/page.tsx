// TODO: Implement individual blog post page
// - Dynamic route: /blog/:slug
// - Fetch single post by slug
// - Show full post content
// - Back to blog link
// - Handle 404 (post not found)

interface Props {
  params: Promise<{ slug: string }>
}

export default async function BlogPostPage({ params }: Props) {
  const { slug } = await params
  return (
    <div>
      {/* TODO: Fetch and display post by slug */}
    </div>
  )
}

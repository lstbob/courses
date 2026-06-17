import Link from 'next/link'

export default function Home() {
  return (
    <div>
      <h1>Welcome to the Blog</h1>
      <p>
        This is a demo blog built with Next.js Server Components.
        All data fetching happens on the server — no client-side JavaScript needed
        for page rendering.
      </p>
      <Link href="/blog">View Blog Posts →</Link>
    </div>
  )
}

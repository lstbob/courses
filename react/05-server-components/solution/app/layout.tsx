import type { Metadata } from 'next'
import Link from 'next/link'

export const metadata: Metadata = {
  title: 'Module 05: Server Components',
  description: 'Learning Next.js Server Components',
}

export default function RootLayout({
  children,
}: {
  children: React.ReactNode
}) {
  return (
    <html lang="en">
      <body style={{ margin: 0, fontFamily: 'system-ui, sans-serif' }}>
        <nav style={{ background: '#1a1a2e', color: '#fff', padding: '1rem 2rem', display: 'flex', gap: '2rem' }}>
          <Link href="/" style={{ color: '#fff', textDecoration: 'none', fontWeight: 'bold' }}>Home</Link>
          <Link href="/blog" style={{ color: '#fff', textDecoration: 'none' }}>Blog</Link>
        </nav>
        <main style={{ padding: '2rem', maxWidth: '800px', margin: '0 auto' }}>
          {children}
        </main>
        <footer style={{ textAlign: 'center', padding: '2rem', color: '#666', borderTop: '1px solid #eee' }}>
          Module 05 - Server Components & Next.js
        </footer>
      </body>
    </html>
  )
}

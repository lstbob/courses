import Link from 'next/link'

export default function Home() {
  return (
    <div style={{
      minHeight: '100vh',
      display: 'flex',
      flexDirection: 'column',
      alignItems: 'center',
      justifyContent: 'center',
      textAlign: 'center',
      padding: '2rem',
    }}>
      <h1 style={{ fontSize: '3rem', marginBottom: '1rem' }}>SaaS Dashboard</h1>
      <p style={{ fontSize: '1.2rem', color: '#666', maxWidth: '600px', marginBottom: '2rem' }}>
        A full-stack SaaS application built with Next.js, React 19, and TypeScript.
        Combines Server Components, Client Components, Server Actions, and state management.
      </p>
      <div style={{ display: 'flex', gap: '1rem' }}>
        <Link href="/login"
          style={{
            padding: '0.75rem 2rem',
            background: '#0070f3',
            color: '#fff',
            textDecoration: 'none',
            borderRadius: '8px',
            fontWeight: 'bold',
          }}>
          Get Started
        </Link>
        <Link href="/dashboard"
          style={{
            padding: '0.75rem 2rem',
            border: '2px solid #0070f3',
            color: '#0070f3',
            textDecoration: 'none',
            borderRadius: '8px',
            fontWeight: 'bold',
          }}>
          Dashboard
        </Link>
      </div>
      <div style={{ display: 'flex', gap: '3rem', marginTop: '4rem' }}>
        <div>
          <h3>Server Components</h3>
          <p style={{ color: '#666' }}>Data fetching on the server</p>
        </div>
        <div>
          <h3>Client Components</h3>
          <p style={{ color: '#666' }}>Rich interactivity</p>
        </div>
        <div>
          <h3>Server Actions</h3>
          <p style={{ color: '#666' }}>Mutations without API routes</p>
        </div>
      </div>
    </div>
  )
}

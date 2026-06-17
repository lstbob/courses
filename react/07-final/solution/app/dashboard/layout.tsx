import Link from 'next/link'
import { getCurrentUser } from '@/lib/auth'
import { redirect } from 'next/navigation'
import { logout } from '@/actions/auth'

export default async function DashboardLayout({ children }: { children: React.ReactNode }) {
  const user = await getCurrentUser()
  if (!user) redirect('/login')

  return (
    <div style={{ display: 'flex', minHeight: '100vh' }}>
      <aside style={{
        width: '240px',
        background: '#1a1a2e',
        color: '#fff',
        padding: '1.5rem',
        display: 'flex',
        flexDirection: 'column',
      }}>
        <h2 style={{ marginBottom: '2rem' }}>Dashboard</h2>
        <nav style={{ display: 'flex', flexDirection: 'column', gap: '0.5rem', flex: 1 }}>
          <Link href="/dashboard" style={{ color: '#fff', textDecoration: 'none', padding: '0.5rem', borderRadius: '4px' }}>
            Overview
          </Link>
          <Link href="/dashboard/settings" style={{ color: '#fff', textDecoration: 'none', padding: '0.5rem', borderRadius: '4px' }}>
            Settings
          </Link>
        </nav>
        <form action={logout}>
          <button type="submit" style={{
            background: 'transparent',
            color: '#ff6b6b',
            border: '1px solid #ff6b6b',
            padding: '0.5rem',
            borderRadius: '4px',
            cursor: 'pointer',
            width: '100%',
          }}>
            Logout ({user.name})
          </button>
        </form>
      </aside>
      <main style={{ flex: 1, padding: '2rem' }}>
        {children}
      </main>
    </div>
  )
}

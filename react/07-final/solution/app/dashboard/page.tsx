import { Suspense } from 'react'
import { getCurrentUser } from '@/lib/auth'
import { redirect } from 'next/navigation'
import Dashboard from '@/components/Dashboard'

async function DashboardStats() {
  await new Promise(resolve => setTimeout(resolve, 500))

  return (
    <div style={{ display: 'grid', gridTemplateColumns: 'repeat(3, 1fr)', gap: '1rem', marginBottom: '2rem' }}>
      <div style={{ background: '#fff', padding: '1.5rem', borderRadius: '8px', boxShadow: '0 2px 4px rgba(0,0,0,0.1)' }}>
        <h3>Users</h3>
        <p style={{ fontSize: '2rem', fontWeight: 'bold', margin: 0 }}>1,234</p>
      </div>
      <div style={{ background: '#fff', padding: '1.5rem', borderRadius: '8px', boxShadow: '0 2px 4px rgba(0,0,0,0.1)' }}>
        <h3>Revenue</h3>
        <p style={{ fontSize: '2rem', fontWeight: 'bold', margin: 0 }}>$12,345</p>
      </div>
      <div style={{ background: '#fff', padding: '1.5rem', borderRadius: '8px', boxShadow: '0 2px 4px rgba(0,0,0,0.1)' }}>
        <h3>Orders</h3>
        <p style={{ fontSize: '2rem', fontWeight: 'bold', margin: 0 }}>567</p>
      </div>
    </div>
  )
}

export default async function DashboardPage() {
  const user = await getCurrentUser()
  if (!user) redirect('/login')

  return (
    <div>
      <h1>Dashboard</h1>
      <p>Welcome back, {user.name}!</p>
      <Suspense fallback={<p>Loading stats...</p>}>
        <DashboardStats />
      </Suspense>
      <Dashboard />
    </div>
  )
}

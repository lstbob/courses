'use client'

import { useQuery } from '@tanstack/react-query'

interface Activity {
  id: number
  user: string
  action: string
  time: string
}

async function fetchActivity(): Promise<Activity[]> {
  await new Promise(resolve => setTimeout(resolve, 300))
  return [
    { id: 1, user: 'Alice', action: 'Created a new project', time: '2 minutes ago' },
    { id: 2, user: 'Bob', action: 'Updated settings', time: '15 minutes ago' },
    { id: 3, user: 'Charlie', action: 'Completed onboarding', time: '1 hour ago' },
    { id: 4, user: 'Diana', action: 'Upgraded to Pro plan', time: '3 hours ago' },
  ]
}

export default function Dashboard() {
  const { data: activity, isLoading } = useQuery({
    queryKey: ['activity'],
    queryFn: fetchActivity,
  })

  return (
    <div>
      <h2>Recent Activity</h2>
      {isLoading ? (
        <p>Loading activity...</p>
      ) : (
        <div style={{ background: '#fff', borderRadius: '8px', boxShadow: '0 2px 4px rgba(0,0,0,0.1)' }}>
          {activity?.map(a => (
            <div key={a.id} style={{
              padding: '1rem',
              borderBottom: '1px solid #eee',
              display: 'flex',
              justifyContent: 'space-between',
            }}>
              <div>
                <strong>{a.user}</strong> {a.action}
              </div>
              <span style={{ color: '#999', fontSize: '0.9rem' }}>{a.time}</span>
            </div>
          ))}
        </div>
      )}
    </div>
  )
}

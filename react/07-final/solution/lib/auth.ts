import { cookies } from 'next/headers'

export interface User {
  id: string
  name: string
  email: string
}

const MOCK_USERS: Record<string, { password: string; user: User }> = {
  'admin@example.com': {
    password: 'password123',
    user: { id: '1', name: 'Admin User', email: 'admin@example.com' },
  },
}

export async function getCurrentUser(): Promise<User | null> {
  const cookieStore = await cookies()
  const sessionId = cookieStore.get('session')?.value

  if (!sessionId) return null

  const user = MOCK_USERS['admin@example.com']?.user
  return user ?? null
}

export async function createSession(_userId: string): Promise<string> {
  return 'mock-session-token'
}

export async function destroySession(): Promise<void> {
  const cookieStore = await cookies()
  cookieStore.delete('session')
}

export async function authenticateUser(email: string, password: string): Promise<User | null> {
  const record = MOCK_USERS[email.toLowerCase()]
  if (!record || record.password !== password) return null
  return record.user
}

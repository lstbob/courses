// TODO: Implement authentication helpers
// - getCurrentUser(): reads session cookie, returns user or null
// - createSession(userId): creates a session token, stores in DB/cookie
// - destroySession(): clears session cookie
// - authenticateUser(email, password): validates credentials

export interface User {
  id: string
  name: string
  email: string
}

export async function getCurrentUser(): Promise<User | null> {
  // TODO: Read session from cookie, look up user
  return null
}

export async function createSession(userId: string): Promise<string> {
  // TODO: Create a session token and return it
  return ''
}

export async function destroySession(): Promise<void> {
  // TODO: Clear session cookie
}

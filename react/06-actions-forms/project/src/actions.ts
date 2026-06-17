export interface RegistrationData {
  name: string
  email: string
  password: string
}

// TODO: Implement validateRegistration using Zod
// - name: string, min 1, max 100
// - email: valid email
// - password: min 8 chars, must contain number

// TODO: Implement submitRegistration
// - Simulate API call with a delay
// - Throw on specific conditions (e.g., email already taken)
// - Return success with user data

export async function submitRegistration(data: RegistrationData): Promise<{ success: boolean; message: string }> {
  // Simulate network delay
  await new Promise(resolve => setTimeout(resolve, 1500))

  // TODO: Add validation and error handling

  return { success: true, message: 'Registration successful!' }
}

import { Injectable, signal } from '@angular/core';
import { User } from './ticket.model';

// TODO: Add @Injectable decorator
export class AuthService {
  // TODO: Create signal for current user (nullable)
  // TODO: Create computed signal for isLoggedIn

  // TODO: Implement login(username: string, password: string): Promise<void>
  // - Call API
  // - Store user in signal
  // - Store token in localStorage

  // TODO: Implement logout(): void
  // - Clear user signal
  // - Remove token from localStorage

  // TODO: Implement getToken(): string | null
}

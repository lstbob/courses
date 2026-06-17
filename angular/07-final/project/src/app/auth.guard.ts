import { inject } from '@angular/core';
import { Router } from '@angular/router';
import { AuthService } from './auth.service';

// TODO: Implement CanActivateFn
// - Check if user is logged in via AuthService
// - If not logged in, redirect to /login
// - Return true if logged in, UrlTree if not

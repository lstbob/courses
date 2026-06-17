import { Injectable } from '@angular/core';

@Injectable({ providedIn: 'root' })
export class LoggerService {
  log(message: string): void {
    console.log(`[${new Date().toISOString()}] LOG: ${message}`);
  }

  warn(message: string): void {
    console.warn(`[${new Date().toISOString()}] WARN: ${message}`);
  }

  error(message: string): void {
    console.error(`[${new Date().toISOString()}] ERROR: ${message}`);
  }
}

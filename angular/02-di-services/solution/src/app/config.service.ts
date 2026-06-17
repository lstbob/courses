import { Injectable } from '@angular/core';

@Injectable({ providedIn: 'root' })
export class ConfigService {
  readonly appVersion = '2.1.0';
  readonly apiUrl = 'https://api.example.com/v2';
  readonly maxItems = 50;

  getConfig(): Record<string, unknown> {
    return {
      appVersion: this.appVersion,
      apiUrl: this.apiUrl,
      maxItems: this.maxItems
    };
  }
}

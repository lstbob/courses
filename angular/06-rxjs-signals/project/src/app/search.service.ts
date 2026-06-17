import { Injectable, inject } from '@angular/core';
import { HttpClient } from '@angular/common/http';
import { Observable, of } from 'rxjs';
import { delay } from 'rxjs/operators';

// TODO: Add @Injectable decorator
export class SearchService {
  private http = inject(HttpClient);

  // Mock data for typeahead search
  private mockItems = [
    'Angular Framework', 'RxJS Observables', 'Signals Reactivity',
    'TypeScript Programming', 'Dependency Injection', 'HTTP Client',
    'Component Architecture', 'Router Navigation', 'Form Controls',
    'State Management', 'Reactive Forms', 'Standalone Components',
    'Lazy Loading', 'Route Guards', 'HTTP Interceptors'
  ];

  // TODO: Implement search(term: string): Observable<string[]>
  // - Filter mock items by term (case-insensitive)
  // - Add a 300ms simulated delay
  // - Return the filtered results

  // TODO: Implement searchViaHttp(term: string): Observable<string[]>
  // - Use HttpClient to call a search endpoint
  // - Add error handling
}

import { Injectable, inject } from '@angular/core';
import { HttpClient } from '@angular/common/http';
import { Observable, of } from 'rxjs';
import { delay, catchError, map } from 'rxjs/operators';

@Injectable({ providedIn: 'root' })
export class SearchService {
  private http = inject(HttpClient);

  private mockItems = [
    'Angular Framework', 'RxJS Observables', 'Signals Reactivity',
    'TypeScript Programming', 'Dependency Injection', 'HTTP Client',
    'Component Architecture', 'Router Navigation', 'Form Controls',
    'State Management', 'Reactive Forms', 'Standalone Components',
    'Lazy Loading', 'Route Guards', 'HTTP Interceptors'
  ];

  search(term: string): Observable<string[]> {
    return of(this.mockItems).pipe(
      delay(300),
      map(items =>
        items.filter(item =>
          item.toLowerCase().includes(term.toLowerCase())
        )
      )
    );
  }

  searchViaHttp(term: string): Observable<string[]> {
    return this.http.get<string[]>(`/api/search?q=${encodeURIComponent(term)}`).pipe(
      catchError(() => of([]))
    );
  }
}

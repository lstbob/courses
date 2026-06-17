import { Injectable, OnDestroy, signal } from '@angular/core';
import { webSocket, WebSocketSubject } from 'rxjs/webSocket';
import { Subscription } from 'rxjs';

@Injectable({ providedIn: 'root' })
export class RealtimeService implements OnDestroy {
  messages = signal<string[]>([]);
  isConnected = signal(false);

  private socket$: WebSocketSubject<string> | null = null;
  private subscription: Subscription | null = null;

  connect(url: string): void {
    this.disconnect();
    this.socket$ = webSocket<string>(url);
    this.subscription = this.socket$.subscribe({
      next: (msg) => {
        this.messages.update(msgs => [...msgs, msg]);
      },
      error: (err) => console.error('WebSocket error:', err),
      complete: () => this.isConnected.set(false)
    });
    this.isConnected.set(true);
  }

  disconnect(): void {
    this.subscription?.unsubscribe();
    this.socket$?.complete();
    this.subscription = null;
    this.socket$ = null;
    this.isConnected.set(false);
  }

  send(message: string): void {
    this.socket$?.next(message);
  }

  ngOnDestroy(): void {
    this.disconnect();
  }
}

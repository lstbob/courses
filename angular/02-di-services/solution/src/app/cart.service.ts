import { Injectable, computed, signal } from '@angular/core';
import { Product } from './product.model';

@Injectable({ providedIn: 'root' })
export class CartService {
  private itemsSignal = signal<Product[]>([]);
  readonly items = this.itemsSignal.asReadonly();
  readonly count = computed(() => this.items().length);

  addItem(product: Product): void {
    this.itemsSignal.update(items => [...items, product]);
  }

  removeItem(productId: number): void {
    this.itemsSignal.update(items => items.filter(p => p.id !== productId));
  }

  clear(): void {
    this.itemsSignal.set([]);
  }
}

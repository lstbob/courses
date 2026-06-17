import { Component } from '@angular/core';
import { ProductListComponent } from './product-list.component';

@Component({
  selector: 'app-root',
  standalone: true,
  imports: [ProductListComponent],
  template: `
    <h1>Product Store</h1>
    <app-product-list />
  `
})
export class AppComponent {}

export interface CartItem {
  productId: number
  title: string
  price: number
  quantity: number
}

// TODO: Create a Zustand store for the shopping cart
// State: items: CartItem[]
// Actions: addItem, removeItem, updateQuantity, clearCart, totalItems, totalPrice

// Hint: use create<CartState>() from 'zustand'

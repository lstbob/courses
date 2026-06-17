import { useCartStore } from '../store/cartStore'

export function Cart() {
  const items = useCartStore(s => s.items)
  const updateQuantity = useCartStore(s => s.updateQuantity)
  const removeItem = useCartStore(s => s.removeItem)
  const clearCart = useCartStore(s => s.clearCart)
  const totalPrice = useCartStore(s => s.totalPrice())

  if (items.length === 0) {
    return (
      <div>
        <h2>Cart</h2>
        <p>Your cart is empty.</p>
      </div>
    )
  }

  return (
    <div>
      <h2>Cart ({useCartStore(s => s.totalItems())} items)</h2>
      <button onClick={clearCart}>Clear Cart</button>
      <ul>
        {items.map(item => (
          <li key={item.productId}>
            <strong>{item.title}</strong>
            <br />
            ${item.price.toFixed(2)} x {item.quantity} = ${(item.price * item.quantity).toFixed(2)}
            <br />
            <button onClick={() => updateQuantity(item.productId, item.quantity - 1)}>-</button>
            <button onClick={() => updateQuantity(item.productId, item.quantity + 1)}>+</button>
            <button onClick={() => removeItem(item.productId)}>Remove</button>
          </li>
        ))}
      </ul>
      <p><strong>Total: ${totalPrice.toFixed(2)}</strong></p>
    </div>
  )
}

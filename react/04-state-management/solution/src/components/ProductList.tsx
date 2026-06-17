import { useQuery } from '@tanstack/react-query'
import { fetchProducts, type Product } from '../api/products'
import { useCartStore } from '../store/cartStore'

function ProductCard({ product }: { product: Product }) {
  const addItem = useCartStore(s => s.addItem)

  return (
    <div style={{ border: '1px solid #ccc', padding: '1rem', margin: '0.5rem', borderRadius: '8px', maxWidth: '300px' }}>
      <img src={product.image} alt={product.title} style={{ width: '100%', height: '150px', objectFit: 'contain' }} />
      <h3>{product.title}</h3>
      <p>${product.price.toFixed(2)}</p>
      <button onClick={() => addItem({ productId: product.id, title: product.title, price: product.price })}>
        Add to Cart
      </button>
    </div>
  )
}

export function ProductList() {
  const { data: products, isLoading, error } = useQuery({
    queryKey: ['products'],
    queryFn: fetchProducts,
  })

  if (isLoading) return <p>Loading products...</p>
  if (error) return <p style={{ color: 'red' }}>Error: {error.message}</p>
  if (!products) return <p>No products found.</p>

  return (
    <div>
      <h2>Products</h2>
      <div style={{ display: 'flex', flexWrap: 'wrap' }}>
        {products.map(product => (
          <ProductCard key={product.id} product={product} />
        ))}
      </div>
    </div>
  )
}

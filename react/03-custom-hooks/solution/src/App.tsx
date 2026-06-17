import { useState } from 'react'
import { useFetch, type State } from './hooks/useFetch'
import { useDebounce } from './hooks/useDebounce'
import { useLocalStorage } from './hooks/useLocalStorage'

interface GeoResult {
  id: number
  name: string
  country: string
  latitude: number
  longitude: number
}

interface GeoResponse {
  results?: GeoResult[]
}

function CitySearch() {
  const [query, setQuery] = useState('')
  const [recentSearches, setRecentSearches] = useLocalStorage<string[]>('recent-searches', [])
  const debouncedQuery = useDebounce(query, 300)
  const url = debouncedQuery.trim()
    ? `https://geocoding-api.open-meteo.com/v1/search?name=${encodeURIComponent(debouncedQuery)}`
    : null
  const state = useFetch<GeoResponse>(url)

  function handleSelect(cityName: string) {
    setRecentSearches([cityName, ...recentSearches.filter(s => s !== cityName)].slice(0, 5))
    setQuery(cityName)
  }

  return (
    <div>
      <h2>City Search</h2>
      <input
        value={query}
        onChange={(e) => setQuery(e.target.value)}
        placeholder="Search cities..."
      />

      {recentSearches.length > 0 && (
        <div>
          <h3>Recent Searches</h3>
          {recentSearches.map((s, i) => (
            <button key={i} onClick={() => handleSelect(s)}>{s}</button>
          ))}
        </div>
      )}

      <div>
        <SearchResults state={state} onSelect={handleSelect} />
      </div>
    </div>
  )
}

function SearchResults({ state, onSelect }: { state: State<GeoResponse>; onSelect: (name: string) => void }) {
  switch (state.status) {
    case 'loading':
      return <p>Searching...</p>
    case 'error':
      return <p style={{ color: 'red' }}>{state.error}</p>
    case 'success': {
      const results = state.data.results
      if (!results || results.length === 0) return <p>No results found</p>
      return (
        <ul>
          {results.map(r => (
            <li key={r.id}>
              {r.name}, {r.country}{' '}
              <button onClick={() => onSelect(r.name)}>Select</button>
            </li>
          ))}
        </ul>
      )
    }
  }
}

function App() {
  return (
    <div>
      <h1>Module 03: Custom Hooks</h1>
      <CitySearch />
    </div>
  )
}

export default App

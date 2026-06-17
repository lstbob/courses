import { useState } from 'react'
import { useFetch, type State } from './hooks/useFetch'
import { useDebounce } from './hooks/useDebounce'
import { useLocalStorage } from './hooks/useLocalStorage'

// TODO: Build a search interface that:
// 1. Uses useLocalStorage to persist recent searches
// 2. Uses useDebounce to delay API calls until user stops typing
// 3. Uses useFetch to search Open-Meteo geocoding API:
//    https://geocoding-api.open-meteo.com/v1/search?name=${query}
// 4. Shows recent searches as quick-select buttons

function App() {
  return (
    <div>
      <h1>Module 03: Custom Hooks</h1>
      {/* TODO: Search component */}
    </div>
  )
}

export default App

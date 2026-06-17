import { useState, useEffect } from 'react'

export type State<T> =
  | { status: 'loading' }
  | { status: 'success'; data: T }
  | { status: 'error'; error: string }

export function useFetch<T>(url: string | null): State<T> {
  const [state, setState] = useState<State<T>>({ status: 'loading' })

  useEffect(() => {
    if (!url) {
      setState({ status: 'loading' })
      return
    }

    let cancelled = false
    setState({ status: 'loading' })

    fetch(url)
      .then(res => {
        if (!res.ok) throw new Error(`HTTP ${res.status}: ${res.statusText}`)
        return res.json() as Promise<T>
      })
      .then(data => {
        if (!cancelled) setState({ status: 'success', data })
      })
      .catch(err => {
        if (!cancelled) setState({ status: 'error', error: err.message })
      })

    return () => {
      cancelled = true
    }
  }, [url])

  return state
}

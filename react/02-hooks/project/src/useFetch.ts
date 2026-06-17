export type State<T> =
  | { status: 'loading' }
  | { status: 'success'; data: T }
  | { status: 'error'; error: string }

// TODO: Implement useFetch<T>(url: string): State<T>
// - Set state to loading when url changes
// - Fetch data and handle success/error
// - Cancel in-flight requests on unmount or url change
// - Return the state object

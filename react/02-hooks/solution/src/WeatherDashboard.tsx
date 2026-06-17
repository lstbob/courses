import { useState } from 'react'
import { useFetch, type State } from './useFetch'

interface CurrentWeather {
  temperature: number
  windspeed: number
  weathercode: number
}

interface WeatherResponse {
  current_weather: CurrentWeather
}

const CITIES = [
  { name: 'London', lat: 51.5, lon: -0.12 },
  { name: 'Tokyo', lat: 35.68, lon: 139.69 },
  { name: 'New York', lat: 40.71, lon: -74.01 },
  { name: 'Sydney', lat: -33.87, lon: 151.21 },
]

const WEATHER_CODES: Record<number, string> = {
  0: 'Clear sky',
  1: 'Mainly clear',
  2: 'Partly cloudy',
  3: 'Overcast',
  45: 'Foggy',
  51: 'Light drizzle',
  61: 'Rain',
  71: 'Snow',
  95: 'Thunderstorm',
}

function WeatherDisplay({ state }: { state: State<WeatherResponse> }) {
  switch (state.status) {
    case 'loading':
      return <p>Loading weather data...</p>
    case 'error':
      return <p style={{ color: 'red' }}>Error: {state.error}</p>
    case 'success': {
      const w = state.data.current_weather
      return (
        <div>
          <p>Temperature: {w.temperature}°C</p>
          <p>Wind Speed: {w.windspeed} km/h</p>
          <p>Conditions: {WEATHER_CODES[w.weathercode] ?? 'Unknown'}</p>
        </div>
      )
    }
  }
}

function WeatherDashboard() {
  const [cityIndex, setCityIndex] = useState(0)
  const city = CITIES[cityIndex]

  const url = `https://api.open-meteo.com/v1/forecast?latitude=${city.lat}&longitude=${city.lon}&current_weather=true`
  const state = useFetch<WeatherResponse>(url)

  return (
    <div>
      <h2>Weather Dashboard</h2>
      <select value={cityIndex} onChange={(e) => setCityIndex(Number(e.target.value))}>
        {CITIES.map((c, i) => (
          <option key={i} value={i}>{c.name}</option>
        ))}
      </select>
      <WeatherDisplay state={state} />
    </div>
  )
}

export default WeatherDashboard

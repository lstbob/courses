import { useState } from 'react'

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

function WeatherDashboard() {
  const [cityIndex, setCityIndex] = useState(0)
  const city = CITIES[cityIndex]

  // TODO: Use useFetch<WeatherResponse> to fetch weather data
  // URL: https://api.open-meteo.com/v1/forecast?latitude=${city.lat}&longitude=${city.lon}&current_weather=true

  // TODO: Render loading spinner when status is 'loading'

  // TODO: Render error message when status is 'error'

  // TODO: Render weather data when status is 'success'

  return (
    <div>
      <h2>Weather Dashboard</h2>
      {/* TODO: City selector dropdown */}
      {/* TODO: Weather display */}
    </div>
  )
}

export default WeatherDashboard

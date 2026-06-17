export interface WeatherForecast {
  date: string;
  temperatureC: number;
  temperatureF: number;
  summary: string;
}

export interface WeatherConfig {
  city: string;
  units: 'metric' | 'imperial';
}

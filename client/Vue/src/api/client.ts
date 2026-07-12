import axios from 'axios'
import type { ApiResponse } from '@/types/dto'

const api = axios.create({
  baseURL: '/api/v1',
  timeout: 10000,
  headers: {
    'Content-Type': 'application/json',
    'X-Client': 'Vue',
    'X-Client-Version': '1.0.0'
  }
})

api.interceptors.request.use((config) => {
  const traceId = `${Date.now()}-${Math.random().toString(36).substr(2, 9)}`
  config.headers['X-TraceId'] = traceId
  return config
})

api.interceptors.response.use(
  (response) => response,
  (error) => {
    console.error('API Error:', error)
    return Promise.reject(error)
  }
)

export async function request<T>(config: Parameters<typeof api.request>[0]): Promise<ApiResponse<T>> {
  const response = await api.request<ApiResponse<T>>(config)
  return response.data
}

export default api
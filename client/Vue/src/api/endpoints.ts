import type { ApiResponse, CreateSessionRequest, DrawResponse, SessionResponse, FeedbackRequest, UpdatePreferenceRequest } from '@/types/dto'
import type { HistoryRecord, Preference } from '@/types/domain'
import { request } from './client'

export const endpoints = {
  session: {
    create: async (data: CreateSessionRequest): Promise<ApiResponse<SessionResponse>> =>
      request({ method: 'POST', url: '/session', data }),
    
    getPool: async (sessionId: string): Promise<ApiResponse<SessionResponse>> =>
      request({ method: 'GET', url: `/session/${sessionId}/pool` }),
    
    draw: async (sessionId: string): Promise<ApiResponse<DrawResponse>> =>
      request({ method: 'POST', url: `/session/${sessionId}/draw` }),
    
    redraw: async (sessionId: string): Promise<ApiResponse<DrawResponse>> =>
      request({ method: 'POST', url: `/session/${sessionId}/redraw` }),
    
    finish: async (sessionId: string, poi: any): Promise<ApiResponse<SessionResponse>> =>
      request({ method: 'POST', url: `/session/${sessionId}/finish`, data: poi }),
    
    cancel: async (sessionId: string): Promise<ApiResponse<void>> =>
      request({ method: 'DELETE', url: `/session/${sessionId}` })
  },
  
  history: {
    getAll: async (): Promise<ApiResponse<HistoryRecord[]>> =>
      request({ method: 'GET', url: '/history' }),
    
    feedback: async (data: FeedbackRequest): Promise<ApiResponse<void>> =>
      request({ method: 'POST', url: '/history/feedback', data }),
    
    clear: async (): Promise<ApiResponse<void>> =>
      request({ method: 'DELETE', url: '/history' })
  },
  
  preference: {
    get: async (): Promise<ApiResponse<Preference>> =>
      request({ method: 'GET', url: '/preference' }),
    
    update: async (data: UpdatePreferenceRequest): Promise<ApiResponse<Preference>> =>
      request({ method: 'PUT', url: '/preference', data })
  }
}
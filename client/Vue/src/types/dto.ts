export interface ApiResponse<T = unknown> {
  code: number
  message: string
  timestamp: number
  data: T
}

export interface CreateSessionRequest {
  location: {
    lat: number
    lng: number
  }
  filter: {
    maxDistance?: number
    maxPrice?: number
    category?: string
  }
}

export interface DrawResponse {
  poi: Poi
  remainingCount: number
  drawCount: number
}

export interface SessionResponse {
  sessionId: string
  location: Location
  filter: Filter
  remainingCount: number
  drawCount: number
  status: SessionStatus
}

export interface FeedbackRequest {
  recordId: string
  feedback: Feedback
}

export interface UpdatePreferenceRequest {
  defaultDistance?: number
  defaultBudget?: number
  defaultCategory?: string
  weightMap?: Record<string, number>
  theme?: 'dark' | 'light'
  enableNotification?: boolean
  enableLunchReminder?: boolean
  enableDinnerReminder?: boolean
}

import type { Poi, Location, Filter, SessionStatus, Feedback } from './domain'
export type { Poi, Location, Filter, SessionStatus, Feedback }
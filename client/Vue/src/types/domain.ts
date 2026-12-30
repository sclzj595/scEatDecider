export interface Location {
  lat: number
  lng: number
}

export interface Poi {
  id: string
  name: string
  address: string
  distance: number
  price: number
  rating: number
  category: string
  tags: string[]
  location: Location
}

export interface Filter {
  maxDistance: number
  maxPrice: number
  category: string
  onlyOpenNow: boolean
}

export interface DecisionPool {
  id: string
  location: Location
  filter: Filter
  candidates: Poi[]
  removedIds: string[]
}

export interface DecisionSession {
  sessionId: string
  location: Location
  filter: Filter
  startTime: string
  endTime?: string
  drawCount: number
  finalPoi?: Poi
  status: SessionStatus
}

export type SessionStatus = 'ACTIVE' | 'FINISHED' | 'CANCELLED'

export interface HistoryRecord {
  id: string
  sessionId: string
  poiId: string
  poiName: string
  poiCategory: string
  chooseTime: string
  createTime?: string
  tags?: string[]
  rating?: number
  distance?: number
  price?: number
  feedback?: Feedback
}

export type Feedback = 'SATISFIED' | 'NEUTRAL' | 'UNSATISFIED'

export interface Preference {
  userId: string
  defaultDistance: number
  defaultBudget: number
  defaultCategory: string
  weightMap: Record<string, number>
  theme: 'dark' | 'light'
  enableNotification: boolean
  enableLunchReminder: boolean
  enableDinnerReminder: boolean
}
import { endpoints } from '@/api/endpoints'
import type { Location, Filter, Poi } from '@/types/domain'
import type { SessionResponse, DrawResponse } from '@/types/dto'

export class DecisionService {
  static async createSession(location: Location, filter: Filter): Promise<SessionResponse> {
    const response = await endpoints.session.create({
      location,
      filter: {
        maxDistance: filter.maxDistance || undefined,
        maxPrice: filter.maxPrice || undefined,
        category: filter.category || undefined
      }
    })
    return response.data
  }

  static async getPoolStatus(sessionId: string): Promise<SessionResponse> {
    const response = await endpoints.session.getPool(sessionId)
    return response.data
  }

  static async draw(sessionId: string): Promise<DrawResponse> {
    const response = await endpoints.session.draw(sessionId)
    return response.data
  }

  static async redraw(sessionId: string): Promise<DrawResponse> {
    const response = await endpoints.session.redraw(sessionId)
    return response.data
  }

  static async finish(sessionId: string, poi: Poi): Promise<SessionResponse> {
    const response = await endpoints.session.finish(sessionId, poi)
    return response.data
  }

  static async cancel(sessionId: string): Promise<void> {
    await endpoints.session.cancel(sessionId)
  }
}
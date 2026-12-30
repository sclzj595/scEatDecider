import { endpoints } from '@/api/endpoints'
import type { HistoryRecord, Feedback } from '@/types/domain'

export class HistoryService {
  static async getAll(): Promise<HistoryRecord[]> {
    const response = await endpoints.history.getAll()
    return response.data
  }

  static async submitFeedback(historyId: string, feedbackType: Feedback): Promise<void> {
    await endpoints.history.feedback({ recordId: historyId, feedback: feedbackType })
  }

  static async clear(): Promise<void> {
    await endpoints.history.clear()
  }
}
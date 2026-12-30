import { endpoints } from '@/api/endpoints'
import type { Preference } from '@/types/domain'

export class PreferenceService {
  static async get(): Promise<Preference> {
    const response = await endpoints.preference.get()
    return response.data
  }

  static async update(preferences: Partial<Preference>): Promise<Preference> {
    const response = await endpoints.preference.update({
      defaultDistance: preferences.defaultDistance,
      defaultBudget: preferences.defaultBudget,
      defaultCategory: preferences.defaultCategory,
      theme: preferences.theme,
      enableNotification: preferences.enableNotification,
      weightMap: preferences.weightMap
    })
    return response.data
  }
}
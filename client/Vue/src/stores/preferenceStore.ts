import { defineStore } from 'pinia'
import { ref } from 'vue'
import type { Preference } from '@/types/domain'
import type { UpdatePreferenceRequest } from '@/types/dto'
import { endpoints } from '@/api/endpoints'

const defaultPreference: Preference = {
  userId: 'default',
  defaultDistance: 500,
  defaultBudget: 100,
  defaultCategory: '',
  weightMap: {},
  theme: 'dark',
  enableNotification: true,
  enableLunchReminder: true,
  enableDinnerReminder: true
}

export const usePreferenceStore = defineStore('preference', () => {
  const preference = ref<Preference>(defaultPreference)
  const isDirty = ref(false)

  async function loadPreference() {
    try {
      const response = await endpoints.preference.get()
      if (response.code === 0) {
        preference.value = response.data
      }
      return response
    } catch (error) {
      console.error('Load preference failed:', error)
      throw error
    }
  }

  async function savePreference(data: UpdatePreferenceRequest) {
    try {
      const response = await endpoints.preference.update(data)
      if (response.code === 0) {
        preference.value = response.data
        isDirty.value = false
      }
      return response
    } catch (error) {
      console.error('Save preference failed:', error)
      throw error
    }
  }

  function updateLocal<K extends keyof Preference>(key: K, value: Preference[K]) {
    preference.value[key] = value
    isDirty.value = true
  }

  return {
    preference,
    isDirty,
    loadPreference,
    savePreference,
    updateLocal
  }
})
import { defineStore } from 'pinia'
import { ref } from 'vue'
import type { HistoryRecord, Feedback } from '@/types/domain'
import { endpoints } from '@/api/endpoints'

export const useHistoryStore = defineStore('history', () => {
  const historyList = ref<HistoryRecord[]>([])
  const isLoading = ref(false)

  async function loadHistory() {
    isLoading.value = true
    try {
      const response = await endpoints.history.getAll()
      if (response.code === 0) {
        historyList.value = response.data
      }
      return response
    } catch (error) {
      console.error('Load history failed:', error)
      throw error
    } finally {
      isLoading.value = false
    }
  }

  async function submitFeedback(recordId: string, feedback: Feedback) {
    try {
      const response = await endpoints.history.feedback({ recordId, feedback })
      if (response.code === 0) {
        const record = historyList.value.find(r => r.id === recordId)
        if (record) {
          record.feedback = feedback
        }
      }
      return response
    } catch (error) {
      console.error('Submit feedback failed:', error)
      throw error
    }
  }

  function clearHistory() {
    historyList.value = []
  }

  return {
    historyList,
    isLoading,
    loadHistory,
    submitFeedback,
    clearHistory
  }
})
import { ref, onMounted } from 'vue'
import { useHistoryStore } from '@/stores/historyStore'
import type { Feedback } from '@/types/domain'

export function useHistory() {
  const store = useHistoryStore()
  const isLoading = ref(false)

  const loadHistory = async () => {
    isLoading.value = true
    try {
      await store.loadHistory()
    } catch (e) {
      console.error('加载历史失败:', e)
    } finally {
      isLoading.value = false
    }
  }

  const submitFeedback = async (historyId: string, feedbackType: Feedback) => {
    try {
      await store.submitFeedback(historyId, feedbackType)
    } catch (e) {
      console.error('提交反馈失败:', e)
    }
  }

  const clearHistory = async () => {
    try {
      await store.clearHistory()
    } catch (e) {
      console.error('清空历史失败:', e)
    }
  }

  onMounted(() => {
    loadHistory()
  })

  return {
    historyList: store.historyList,
    isLoading,
    loadHistory,
    submitFeedback,
    clearHistory
  }
}
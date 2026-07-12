<script setup lang="ts">
import { ref, onMounted } from 'vue'
import { useHistoryStore } from '@/stores/historyStore'
import type { Feedback } from '@/types/domain'
import NavigationBar from '@/components/common/NavigationBar.vue'

const historyStore = useHistoryStore()
const selectedRecordId = ref<string | null>(null)

const feedbackOptions: { value: Feedback; label: string; emoji: string; color: string }[] = [
  { value: 'SATISFIED', label: '满意', emoji: '😊', color: 'var(--success)' },
  { value: 'NEUTRAL', label: '一般', emoji: '😐', color: 'var(--warning)' },
  { value: 'UNSATISFIED', label: '不满意', emoji: '😞', color: 'var(--danger)' }
]

function getFeedbackInfo(feedback?: Feedback) {
  if (!feedback) return null
  return feedbackOptions.find(opt => opt.value === feedback)
}

function openFeedback(recordId: string) {
  selectedRecordId.value = recordId
}

function closeFeedback() {
  selectedRecordId.value = null
}

async function submitFeedback(feedback: Feedback) {
  if (!selectedRecordId.value) return
  try {
    await historyStore.submitFeedback(selectedRecordId.value, feedback)
    closeFeedback()
  } catch (error) {
    console.error('Submit feedback failed:', error)
  }
}

onMounted(() => {
  historyStore.loadHistory()
})
</script>

<template>
  <div class="history-page">
    <NavigationBar />
    
    <div class="page-container">
      <h2 class="page-title">📋 历史记录</h2>
      
      <div v-if="historyStore.isLoading" class="loading-state">
        <span class="loading-spinner"></span>
        <p>加载中...</p>
      </div>

      <div v-else-if="historyStore.historyList.length === 0" class="empty-state">
        <div class="empty-icon">📝</div>
        <h3>暂无历史记录</h3>
        <p>开始您的第一次决策吧！</p>
      </div>

      <div v-else class="history-list">
        <div
          v-for="record in historyStore.historyList"
          :key="record.id"
          class="history-item card"
        >
          <div class="history-header">
            <span class="history-date">{{ record.chooseTime }}</span>
          </div>
          
          <div class="history-content">
            <h3 class="poi-name">{{ record.poiName }}</h3>
            <p class="poi-category">{{ record.poiCategory }}</p>
          </div>

          <div class="history-footer">
            <button
              class="btn btn-secondary feedback-btn"
              @click="openFeedback(record.id)"
            >
              {{ getFeedbackInfo(record.feedback)?.emoji || '评价' }}
              {{ getFeedbackInfo(record.feedback)?.label || '' }}
            </button>
          </div>
        </div>

        <p class="history-count">
          共 {{ historyStore.historyList.length }} 条记录 / 最多保存 20 条
        </p>
      </div>
    </div>

    <div v-if="selectedRecordId" class="feedback-modal" @click.self="closeFeedback">
      <div class="feedback-content">
        <h3>用餐体验反馈</h3>
        <p>您觉得这次用餐体验如何？</p>
        
        <div class="feedback-options">
          <button
            v-for="opt in feedbackOptions"
            :key="opt.value"
            class="feedback-option"
            :style="{ '--feedback-color': opt.color }"
            @click="submitFeedback(opt.value)"
          >
            <span class="feedback-emoji">{{ opt.emoji }}</span>
            <span class="feedback-label">{{ opt.label }}</span>
          </button>
        </div>
      </div>
    </div>
  </div>
</template>

<style scoped>
.history-page {
  min-height: 100vh;
}

.page-title {
  font-size: 24px;
  font-weight: bold;
  color: var(--text-primary);
  margin-bottom: var(--spacing-xl);
}

.loading-state {
  text-align: center;
  padding: var(--spacing-xxl);
}

.empty-state {
  text-align: center;
  padding: var(--spacing-xxl);
}

.empty-icon {
  font-size: 64px;
  margin-bottom: var(--spacing-l);
}

.empty-state h3 {
  font-size: 24px;
  color: var(--text-primary);
  margin-bottom: var(--spacing-s);
}

.empty-state p {
  color: var(--text-secondary);
}

.history-list {
  display: flex;
  flex-direction: column;
  gap: var(--spacing-m);
}

.history-item {
  cursor: pointer;
  transition: transform 0.2s ease;
}

.history-item:hover {
  transform: translateX(4px);
}

.history-header {
  margin-bottom: var(--spacing-s);
}

.history-date {
  font-size: 12px;
  color: var(--text-hint);
}

.history-content {
  margin-bottom: var(--spacing-s);
}

.poi-name {
  font-size: 18px;
  font-weight: bold;
  color: var(--text-primary);
  margin-bottom: var(--spacing-xs);
}

.poi-category {
  font-size: 14px;
  color: var(--text-secondary);
}

.history-footer {
  display: flex;
  justify-content: flex-end;
}

.feedback-btn {
  padding: var(--spacing-xs) var(--spacing-m);
  font-size: 14px;
}

.history-count {
  text-align: center;
  color: var(--text-hint);
  font-size: 14px;
  margin-top: var(--spacing-xl);
}

.feedback-modal {
  position: fixed;
  top: 0;
  left: 0;
  right: 0;
  bottom: 0;
  background: rgba(0, 0, 0, 0.6);
  display: flex;
  align-items: center;
  justify-content: center;
  z-index: 1000;
}

.feedback-content {
  background: var(--surface);
  border-radius: var(--radius-xl);
  padding: var(--spacing-xl);
  width: 90%;
  max-width: 400px;
  text-align: center;
}

.feedback-content h3 {
  font-size: 20px;
  color: var(--text-primary);
  margin-bottom: var(--spacing-s);
}

.feedback-content p {
  color: var(--text-secondary);
  margin-bottom: var(--spacing-xl);
}

.feedback-options {
  display: flex;
  flex-direction: column;
  gap: var(--spacing-m);
}

.feedback-option {
  background: transparent;
  border: 2px solid var(--divider);
  border-radius: var(--radius-m);
  padding: var(--spacing-m);
  display: flex;
  align-items: center;
  justify-content: center;
  gap: var(--spacing-m);
  cursor: pointer;
  transition: all 0.2s ease;
}

.feedback-option:hover {
  border-color: var(--primary);
  background: rgba(255, 107, 53, 0.1);
}

.feedback-emoji {
  font-size: 28px;
}

.feedback-label {
  font-size: 16px;
  color: var(--text-primary);
}
</style>
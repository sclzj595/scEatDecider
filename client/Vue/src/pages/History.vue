<script setup lang="ts">
import { useHistory } from '@/composables/useHistory'
import type { Feedback } from '@/types/domain'
import NavigationBar from '@/components/common/NavigationBar.vue'
import HistoryItem from '@/components/history/HistoryItem.vue'

const { historyList, isLoading, submitFeedback } = useHistory()

function handleItemFeedback(recordId: string, feedbackType: Feedback) {
  submitFeedback(recordId, feedbackType)
}
</script>

<template>
  <div class="history-page">
    <NavigationBar />
    
    <div class="page-container">
      <h2 class="page-title">📋 历史记录</h2>
      
      <div v-if="isLoading" class="loading-state">
        <span class="loading-spinner"></span>
        <p>加载中...</p>
      </div>

      <div v-else-if="historyList.length === 0" class="empty-state">
        <div class="empty-icon">📝</div>
        <h3>暂无历史记录</h3>
        <p>开始您的第一次决策吧！</p>
      </div>

      <div v-else class="history-list">
        <HistoryItem
          v-for="record in historyList"
          :key="record.id"
          :record="record"
          @feedback="handleItemFeedback"
        />

        <p class="history-count">
          共 {{ historyList.length }} 条记录 / 最多保存 20 条
        </p>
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

.history-count {
  text-align: center;
  color: var(--text-hint);
  font-size: 14px;
  margin-top: var(--spacing-xl);
}
</style>
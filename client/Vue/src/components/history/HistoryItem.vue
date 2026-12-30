<template>
  <div class="history-item card">
    <div class="item-header">
      <h3 class="item-name">{{ record.poiName }}</h3>
      <span class="item-time">{{ formatTime(record.createTime || record.chooseTime) }}</span>
    </div>
    <div v-if="record.tags?.length" class="item-tags">
      <span v-for="tag in record.tags" :key="tag" class="tag">{{ tag }}</span>
    </div>
    <div class="item-meta">
      <span v-if="record.rating" class="meta-item">⭐ {{ record.rating }}</span>
      <span v-if="record.distance" class="meta-item">📍 {{ record.distance }}m</span>
      <span v-if="record.price" class="meta-item">💰 ￥{{ record.price }}/人</span>
    </div>
    <div class="item-category">
      <span class="category-text">{{ record.poiCategory }}</span>
    </div>
    <div class="item-feedback">
      <button 
        class="feedback-btn" 
        :class="{ active: record.feedback === 'SATISFIED' }"
        @click="handleFeedback('SATISFIED')"
      >
        <span class="btn-icon">😊</span>
        <span>满意</span>
      </button>
      <button 
        class="feedback-btn" 
        :class="{ active: record.feedback === 'NEUTRAL' }"
        @click="handleFeedback('NEUTRAL')"
      >
        <span class="btn-icon">😐</span>
        <span>一般</span>
      </button>
      <button 
        class="feedback-btn" 
        :class="{ active: record.feedback === 'UNSATISFIED' }"
        @click="handleFeedback('UNSATISFIED')"
      >
        <span class="btn-icon">😞</span>
        <span>不满意</span>
      </button>
    </div>
  </div>
</template>

<script setup lang="ts">
import type { HistoryRecord, Feedback } from '@/types/domain'

const props = defineProps<{
  record: HistoryRecord
}>()

const emit = defineEmits<{
  feedback: [id: string, type: Feedback]
}>()

const handleFeedback = (type: Feedback) => {
  emit('feedback', props.record.id, type)
}

const formatTime = (timestamp: string | number | undefined) => {
  if (!timestamp) return ''
  const date = new Date(timestamp)
  return date.toLocaleString('zh-CN', {
    month: '2-digit',
    day: '2-digit',
    hour: '2-digit',
    minute: '2-digit'
  })
}
</script>

<style scoped>
.history-item {
  cursor: pointer;
  transition: transform 0.2s ease;
}

.history-item:hover {
  transform: translateX(4px);
}

.item-header {
  display: flex;
  justify-content: space-between;
  align-items: flex-start;
  margin-bottom: var(--spacing-s);
}

.item-name {
  font-size: 18px;
  font-weight: bold;
  color: var(--text-primary);
  margin: 0;
}

.item-time {
  font-size: 12px;
  color: var(--text-hint);
}

.item-tags {
  margin-bottom: var(--spacing-s);
}

.tag {
  display: inline-block;
  padding: var(--spacing-xs) var(--spacing-m);
  background-color: rgba(255, 107, 53, 0.2);
  color: var(--primary);
  border-radius: var(--radius-s);
  font-size: 12px;
  margin-right: var(--spacing-s);
  margin-bottom: var(--spacing-xs);
}

.item-meta {
  display: flex;
  gap: var(--spacing-l);
  margin-bottom: var(--spacing-s);
}

.meta-item {
  font-size: 14px;
  color: var(--text-secondary);
}

.item-category {
  margin-bottom: var(--spacing-m);
}

.category-text {
  font-size: 14px;
  color: var(--text-secondary);
}

.item-feedback {
  display: flex;
  gap: var(--spacing-s);
}

.feedback-btn {
  flex: 1;
  display: flex;
  align-items: center;
  justify-content: center;
  gap: var(--spacing-xs);
  padding: var(--spacing-s);
  background: transparent;
  border: 1px solid var(--divider);
  border-radius: var(--radius-m);
  color: var(--text-secondary);
  font-size: 14px;
  cursor: pointer;
  transition: all 0.2s ease;
}

.feedback-btn:hover {
  border-color: var(--primary);
  background: rgba(255, 107, 53, 0.1);
}

.feedback-btn.active {
  border-color: var(--primary);
  background: rgba(255, 107, 53, 0.1);
  color: var(--primary);
}

.feedback-btn.active:nth-child(1) {
  border-color: var(--success);
  background: rgba(76, 175, 80, 0.1);
  color: var(--success);
}

.feedback-btn.active:nth-child(2) {
  border-color: var(--warning);
  background: rgba(255, 193, 7, 0.1);
  color: var(--warning);
}

.feedback-btn.active:nth-child(3) {
  border-color: var(--danger);
  background: rgba(244, 67, 54, 0.1);
  color: var(--danger);
}

.btn-icon {
  font-size: 16px;
}

@media (max-width: 768px) {
  .item-feedback {
    gap: var(--spacing-xs);
  }
  
  .feedback-btn {
    padding: var(--spacing-xs) var(--spacing-s);
    font-size: 12px;
  }
}
</style>
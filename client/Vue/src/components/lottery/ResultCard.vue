<script setup lang="ts">
import type { Poi } from '@/types/domain'

defineProps<{
  poi: Poi
}>()

const emit = defineEmits<{
  (e: 'navigate'): void
  (e: 'redraw'): void
}>()

function getStarRating(rating: number): string {
  const fullStars = Math.floor(rating)
  const halfStar = rating % 1 >= 0.5 ? '☆' : ''
  const emptyStars = 5 - fullStars - (halfStar ? 1 : 0)
  return '★'.repeat(fullStars) + halfStar + '☆'.repeat(emptyStars)
}
</script>

<template>
  <div class="result-card fade-in">
    <div class="result-header">
      <span class="result-badge">🏆 恭喜！今天吃：</span>
    </div>
    
    <div class="poi-info">
      <h2 class="poi-name">{{ poi.name }}</h2>
      <div class="poi-details">
        <span class="rating">{{ getStarRating(poi.rating) }} {{ poi.rating }}分</span>
        <span class="distance">📍 {{ poi.distance }}m</span>
        <span class="price">💰 ￥{{ poi.price }}/人</span>
      </div>
      <div class="poi-tags">
        <span
          v-for="tag in poi.tags.slice(0, 3)"
          :key="tag"
          class="tag"
        >
          {{ tag }}
        </span>
      </div>
    </div>
    
    <div class="poi-actions">
      <button class="btn btn-primary" @click="emit('navigate')">
        🚩 去这里
      </button>
      <button class="btn btn-secondary" @click="emit('redraw')">
        🔄 换一家
      </button>
    </div>
  </div>
</template>

<style scoped>
.result-card {
  background: var(--surface);
  border-radius: var(--radius-xl);
  padding: var(--spacing-xl);
  text-align: center;
  box-shadow: var(--shadow-l);
}

.result-header {
  margin-bottom: var(--spacing-l);
}

.result-badge {
  background: var(--primary);
  color: var(--text-primary);
  padding: var(--spacing-xs) var(--spacing-m);
  border-radius: var(--radius-full);
  font-size: 14px;
}

.poi-info {
  margin-bottom: var(--spacing-xl);
}

.poi-name {
  font-size: 32px;
  font-weight: bold;
  color: var(--text-primary);
  margin-bottom: var(--spacing-m);
}

.poi-details {
  display: flex;
  justify-content: center;
  gap: var(--spacing-l);
  margin-bottom: var(--spacing-m);
}

.rating,
.distance,
.price {
  font-size: 16px;
  color: var(--text-secondary);
}

.poi-tags {
  display: flex;
  justify-content: center;
  gap: var(--spacing-s);
}

.tag {
  background: rgba(255, 107, 53, 0.1);
  color: var(--primary);
  padding: var(--spacing-xs) var(--spacing-s);
  border-radius: var(--radius-s);
  font-size: 12px;
}

.poi-actions {
  display: flex;
  gap: var(--spacing-m);
  justify-content: center;
}

.poi-actions .btn {
  padding: var(--spacing-m) var(--spacing-xl);
  font-size: 16px;
}

@media (max-width: 768px) {
  .result-card {
    padding: var(--spacing-l);
  }
  
  .poi-name {
    font-size: 24px;
  }
  
  .poi-details {
    flex-wrap: wrap;
    gap: var(--spacing-s);
  }
  
  .poi-actions {
    flex-direction: column;
  }
}
</style>
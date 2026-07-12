<script setup lang="ts">
import { computed } from 'vue'
import type { Filter } from '@/types/domain'

const props = defineProps<{
  filter: Filter
}>()

const emit = defineEmits<{
  (e: 'update', filter: Filter): void
}>()

const distanceOptions = [
  { value: 0, label: '不限' },
  { value: 500, label: '500m' },
  { value: 1000, label: '1km' },
  { value: 2000, label: '2km' },
  { value: 5000, label: '5km' }
]

const budgetOptions = [
  { value: 0, label: '不限' },
  { value: 50, label: '50元' },
  { value: 100, label: '100元' },
  { value: 200, label: '200元' }
]

const categoryOptions = [
  { value: '', label: '全部' },
  { value: '川菜', label: '川菜' },
  { value: '粤菜', label: '粤菜' },
  { value: '日料', label: '日料' },
  { value: '西餐', label: '西餐' },
  { value: '火锅', label: '火锅' },
  { value: '快餐', label: '快餐' },
  { value: '面食', label: '面食' },
  { value: '饮品', label: '饮品' }
]

const currentDistance = computed({
  get: () => props.filter.maxDistance,
  set: (val: number) => emit('update', { ...props.filter, maxDistance: val })
})

const currentBudget = computed({
  get: () => props.filter.maxPrice,
  set: (val: number) => emit('update', { ...props.filter, maxPrice: val })
})

const currentCategory = computed({
  get: () => props.filter.category,
  set: (val: string) => emit('update', { ...props.filter, category: val })
})
</script>

<template>
  <div class="filter-panel">
    <div class="filter-section">
      <span class="filter-label">📍 距离</span>
      <div class="filter-options">
        <button
          v-for="opt in distanceOptions"
          :key="opt.value"
          class="filter-option"
          :class="{ active: currentDistance === opt.value }"
          @click="currentDistance = opt.value"
        >
          {{ opt.label }}
        </button>
      </div>
    </div>

    <div class="filter-section">
      <span class="filter-label">💰 预算</span>
      <div class="filter-options">
        <button
          v-for="opt in budgetOptions"
          :key="opt.value"
          class="filter-option"
          :class="{ active: currentBudget === opt.value }"
          @click="currentBudget = opt.value"
        >
          {{ opt.label }}
        </button>
      </div>
    </div>

    <div class="filter-section">
      <span class="filter-label">🍲 菜系</span>
      <div class="filter-options">
        <button
          v-for="opt in categoryOptions"
          :key="opt.value"
          class="filter-option"
          :class="{ active: currentCategory === opt.value }"
          @click="currentCategory = opt.value"
        >
          {{ opt.label }}
        </button>
      </div>
    </div>
  </div>
</template>

<style scoped>
.filter-panel {
  display: flex;
  flex-direction: column;
  gap: var(--spacing-l);
}

.filter-section {
  display: flex;
  flex-direction: column;
  gap: var(--spacing-s);
}

.filter-label {
  font-size: 14px;
  color: var(--text-secondary);
}

.filter-options {
  display: flex;
  flex-wrap: wrap;
  gap: var(--spacing-s);
}

.filter-option {
  background: var(--surface);
  border: 1px solid var(--divider);
  color: var(--text-secondary);
  padding: var(--spacing-xs) var(--spacing-m);
  border-radius: var(--radius-full);
  font-size: 14px;
  cursor: pointer;
  transition: all 0.2s ease;
}

.filter-option:hover {
  border-color: var(--primary);
  color: var(--text-primary);
}

.filter-option.active {
  background: var(--primary);
  border-color: var(--primary);
  color: var(--text-primary);
}

@media (max-width: 768px) {
  .filter-options {
    gap: var(--spacing-xs);
  }
  
  .filter-option {
    padding: var(--spacing-xs) var(--spacing-s);
    font-size: 13px;
  }
}
</style>
<script setup lang="ts">
import { ref, inject } from 'vue'
import { useRouter } from 'vue-router'
import { useLotteryStore } from '@/stores/lotteryStore'
import { useLocation } from '@/composables/useLocation'
import NavigationBar from '@/components/common/NavigationBar.vue'
import FilterPanel from '@/components/lottery/FilterPanel.vue'
import type { Filter } from '@/types/domain'

const router = useRouter()
const lotteryStore = useLotteryStore()
const { location, locationName, isLoading: isLocating } = useLocation()

const toast = inject<{ showToast: (message: string, type?: 'error' | 'success' | 'warning' | 'info') => void }>('toast')

const isLoading = ref(false)

async function startLottery() {
  if (!location.value || isLoading.value) return
  isLoading.value = true
  try {
    await lotteryStore.createSession(location.value.lat, location.value.lng)
    await lotteryStore.draw()
    router.push(`/lottery/${lotteryStore.currentSessionId}`)
  } catch (err: unknown) {
    console.error('Start lottery failed:', err)
    const message = err instanceof Error ? err.message : '抽奖失败，请稍后重试'
    toast?.showToast(message, 'error')
  } finally {
    isLoading.value = false
  }
}

function handleFilterUpdate(filter: Filter) {
  lotteryStore.filter = filter
}
</script>

<template>
  <div class="home-page">
    <NavigationBar />
    
    <div class="page-container">
      <div class="hero-section">
        <h1 class="hero-title">🍽️ EatDecider</h1>
        <p class="hero-subtitle">今天吃什么？</p>
        
        <div class="location-status">
          <span v-if="isLocating" class="locating">
            <span class="loading-spinner small"></span>
            定位中...
          </span>
          <span v-else-if="location" class="located">
            📍 已定位
            <span v-if="locationName" class="location-name">{{ locationName }}</span>
          </span>
          <span v-else class="not-located">
            📍 定位失败，请检查权限
          </span>
        </div>
      </div>

      <div class="card filter-card">
        <FilterPanel :filter="lotteryStore.filter" @update="handleFilterUpdate" />
      </div>

      <div class="action-section">
        <button class="btn btn-primary btn-large" :disabled="isLoading || !location" @click="startLottery">
          <span v-if="isLoading" class="loading-spinner"></span>
          <span>{{ isLoading ? '正在准备...' : '🎯 开始抽奖' }}</span>
        </button>
        
        <p class="pool-info">
          决策池：{{ lotteryStore.remainingCount || '加载中' }}家候选门店
        </p>
      </div>
    </div>
  </div>
</template>

<style scoped>
.home-page {
  min-height: 100vh;
}

.hero-section {
  text-align: center;
  margin-bottom: var(--spacing-xxl);
}

.hero-title {
  font-size: 48px;
  font-weight: bold;
  color: var(--text-primary);
  margin-bottom: var(--spacing-s);
}

.hero-subtitle {
  font-size: 24px;
  color: var(--text-secondary);
  margin-bottom: var(--spacing-xl);
}

.location-status {
  font-size: 16px;
}

.locating {
  color: var(--text-secondary);
  display: flex;
  align-items: center;
  justify-content: center;
  gap: var(--spacing-s);
}

.located {
  color: var(--success);
  display: flex;
  align-items: center;
  justify-content: center;
  gap: var(--spacing-xs);
}

.location-name {
  font-size: 14px;
  color: var(--text-secondary);
}

.not-located {
  color: var(--danger);
}

.loading-spinner.small {
  width: 16px;
  height: 16px;
  border-width: 2px;
}

.filter-card {
  margin-bottom: var(--spacing-xl);
}

.action-section {
  text-align: center;
}

.btn-large {
  padding: var(--spacing-l) var(--spacing-xxl);
  font-size: 20px;
  font-weight: bold;
}

.pool-info {
  margin-top: var(--spacing-m);
  color: var(--text-hint);
  font-size: 14px;
}

@media (max-width: 768px) {
  .hero-title {
    font-size: 32px;
  }
  
  .hero-subtitle {
    font-size: 18px;
  }
  
  .btn-large {
    padding: var(--spacing-m) var(--spacing-xl);
    font-size: 18px;
  }
}
</style>
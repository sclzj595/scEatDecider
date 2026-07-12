<script setup lang="ts">
import { ref, onMounted } from 'vue'
import { useRouter } from 'vue-router'
import { useLotteryStore } from '@/stores/lotteryStore'
import NavigationBar from '@/components/common/NavigationBar.vue'
import FilterPanel from '@/components/lottery/FilterPanel.vue'
import type { Filter } from '@/types/domain'

const router = useRouter()
const lotteryStore = useLotteryStore()

const isLocating = ref(false)
const isLoading = ref(false)
const location = ref<{ lat: number; lng: number } | null>(null)

async function getLocation() {
  isLocating.value = true
  try {
    const response = await new Promise<GeolocationPosition>((resolve, reject) => {
      navigator.geolocation.getCurrentPosition(resolve, reject, {
        enableHighAccuracy: true,
        timeout: 10000
      })
    })
    location.value = {
      lat: response.coords.latitude,
      lng: response.coords.longitude
    }
  } catch {
    location.value = { lat: 30.5728, lng: 104.0668 }
  } finally {
    isLocating.value = false
  }
}

async function startLottery() {
  if (!location.value || isLoading.value) return
  isLoading.value = true
  try {
    await lotteryStore.createSession(location.value.lat, location.value.lng)
    await lotteryStore.draw()
    router.push(`/lottery/${lotteryStore.currentSessionId}`)
  } catch (error) {
    console.error('Start lottery failed:', error)
  } finally {
    isLoading.value = false
  }
}

function handleFilterUpdate(filter: Filter) {
  lotteryStore.filter = filter
}

onMounted(() => {
  getLocation()
})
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
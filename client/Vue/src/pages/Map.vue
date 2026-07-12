<script setup lang="ts">
import { onMounted } from 'vue'
import { useRouter, useRoute } from 'vue-router'
import { useLotteryStore } from '@/stores/lotteryStore'
import NavigationBar from '@/components/common/NavigationBar.vue'

const router = useRouter()
const route = useRoute()
const lotteryStore = useLotteryStore()

function openNavigation() {
  const poi = lotteryStore.currentPoi
  if (!poi) return
  
  const url = `https://uri.amap.com/marker?position=${poi.location.lng},${poi.location.lat}&name=${encodeURIComponent(poi.name)}&coordinate=gaode&callnative=1`
  window.open(url, '_blank')
}

function callPhone() {
  alert('暂未提供电话功能')
}

function handleBack() {
  router.push(`/lottery/${lotteryStore.currentSessionId}`)
}

onMounted(() => {
  const sessionId = route.params.sessionId as string
  if (!sessionId || !lotteryStore.currentPoi) {
    router.push('/')
  }
})
</script>

<template>
  <div class="map-page">
    <NavigationBar />
    
    <div class="page-container">
      <div class="map-header">
        <button class="btn btn-outline" @click="handleBack">
          ◀ 返回
        </button>
        <h2 class="page-title">🗺️ 地图</h2>
        <div class="spacer"></div>
      </div>

      <div v-if="lotteryStore.currentPoi" class="map-content">
        <div class="map-placeholder">
          <div class="map-marker">📍 您的位置</div>
          <div class="map-line"></div>
          <div class="map-marker destination">🚩 {{ lotteryStore.currentPoi.name }}</div>
          <div class="map-distance">{{ lotteryStore.currentPoi.distance }}m</div>
        </div>

        <div class="poi-detail-card">
          <h3 class="poi-name">{{ lotteryStore.currentPoi.name }}</h3>
          <p class="poi-address">{{ lotteryStore.currentPoi.address }}</p>
          <div class="poi-meta">
            <span class="meta-item">★★★★☆ {{ lotteryStore.currentPoi.rating }}分</span>
            <span class="meta-item">💰 ￥{{ lotteryStore.currentPoi.price }}/人</span>
          </div>

          <div class="map-actions">
            <button class="btn btn-primary" @click="openNavigation">
              🚗 导航
            </button>
            <button class="btn btn-secondary" @click="callPhone">
              📞 电话
            </button>
          </div>
        </div>
      </div>

      <div v-else class="empty-state">
        <div class="empty-icon">🗺️</div>
        <h3>暂无位置信息</h3>
        <button class="btn btn-primary" @click="router.push('/')">
          返回首页
        </button>
      </div>
    </div>
  </div>
</template>

<style scoped>
.map-page {
  min-height: 100vh;
}

.map-header {
  display: flex;
  align-items: center;
  justify-content: space-between;
  margin-bottom: var(--spacing-xl);
}

.page-title {
  font-size: 24px;
  font-weight: bold;
  color: var(--text-primary);
}

.spacer {
  width: 60px;
}

.map-content {
  display: flex;
  flex-direction: column;
  gap: var(--spacing-l);
}

.map-placeholder {
  background: var(--surface);
  border-radius: var(--radius-l);
  padding: var(--spacing-xl);
  height: 300px;
  display: flex;
  flex-direction: column;
  align-items: center;
  justify-content: center;
  position: relative;
}

.map-marker {
  font-size: 18px;
  color: var(--text-primary);
}

.map-marker.destination {
  color: var(--primary);
}

.map-line {
  width: 2px;
  height: 80px;
  background: var(--divider);
  margin: var(--spacing-m) 0;
  position: relative;
}

.map-line::after {
  content: '⬇';
  position: absolute;
  top: 0;
  left: 50%;
  transform: translateX(-50%);
  color: var(--primary);
}

.map-distance {
  color: var(--text-hint);
  font-size: 14px;
  margin-top: var(--spacing-s);
}

.poi-detail-card {
  background: var(--surface);
  border-radius: var(--radius-l);
  padding: var(--spacing-l);
}

.poi-name {
  font-size: 24px;
  font-weight: bold;
  color: var(--text-primary);
  margin-bottom: var(--spacing-s);
}

.poi-address {
  color: var(--text-secondary);
  margin-bottom: var(--spacing-m);
}

.poi-meta {
  display: flex;
  gap: var(--spacing-l);
  margin-bottom: var(--spacing-l);
}

.meta-item {
  font-size: 14px;
  color: var(--text-secondary);
}

.map-actions {
  display: flex;
  gap: var(--spacing-m);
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
  margin-bottom: var(--spacing-xl);
}

@media (max-width: 768px) {
  .map-actions {
    flex-direction: column;
  }
}
</style>
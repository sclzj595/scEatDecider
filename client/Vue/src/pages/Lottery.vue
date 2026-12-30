<script setup lang="ts">
import { ref, onMounted, computed, inject } from 'vue'
import { useRouter, useRoute } from 'vue-router'
import { useLotteryStore } from '@/stores/lotteryStore'
import NavigationBar from '@/components/common/NavigationBar.vue'
import ResultCard from '@/components/lottery/ResultCard.vue'
import LotteryWheel from '@/components/lottery/LotteryWheel.vue'

const router = useRouter()
const route = useRoute()
const lotteryStore = useLotteryStore()

const toast = inject<{ showToast: (message: string, type?: 'error' | 'success' | 'warning' | 'info') => void }>('toast')

const showResult = ref(false)
const showEmpty = ref(false)

const isSpinning = computed(() => lotteryStore.isSpinning)
const hasResult = computed(() => lotteryStore.currentPoi !== null)

async function handleRedraw() {
  showResult.value = false
  showEmpty.value = false
  
  try {
    await lotteryStore.redraw()
    
    if (!lotteryStore.currentPoi || lotteryStore.remainingCount === 0) {
      showResult.value = false
      showEmpty.value = true
    } else {
      showResult.value = true
    }
  } catch (err: unknown) {
    console.error('Redraw failed:', err)
    const message = err instanceof Error ? err.message : '换一家失败'
    toast?.showToast(message, 'error')
    showEmpty.value = true
  }
}

function handleNavigate() {
  router.push(`/map/${lotteryStore.currentSessionId}`)
}

function handleBack() {
  lotteryStore.reset()
  router.push('/')
}

async function handleFinish() {
  try {
    await lotteryStore.finish()
    toast?.showToast('决策完成！', 'success')
    handleBack()
  } catch (err: unknown) {
    console.error('Finish failed:', err)
    const message = err instanceof Error ? err.message : '完成失败'
    toast?.showToast(message, 'error')
    handleBack()
  }
}

onMounted(() => {
  const sessionId = route.params.sessionId as string
  if (!sessionId || !lotteryStore.currentSessionId) {
    router.push('/')
    return
  }
  
  if (lotteryStore.currentPoi && !lotteryStore.isSpinning) {
    showResult.value = true
  }
})
</script>

<template>
  <div class="lottery-page">
    <NavigationBar />
    
    <div class="page-container">
      <div class="lottery-header">
        <button class="btn btn-outline" @click="handleBack">
          ◀ 返回
        </button>
        <h2 class="page-title">🎰 抽奖</h2>
        <div class="spacer"></div>
      </div>

      <div v-if="showEmpty" class="empty-state">
        <div class="empty-icon">📭</div>
        <h3>决策池已空</h3>
        <p>已没有更多可选餐厅</p>
        <button class="btn btn-primary" @click="handleBack">
          返回首页重新刷新
        </button>
      </div>

      <div v-else-if="!showResult" class="spinning-area">
        <LotteryWheel
          :is-spinning="isSpinning"
          :has-result="hasResult"
          :remaining-count="lotteryStore.remainingCount"
        />
      </div>

      <div v-else-if="lotteryStore.currentPoi" class="result-area">
        <ResultCard
          :poi="lotteryStore.currentPoi"
          @navigate="handleNavigate"
          @redraw="handleRedraw"
        />
        
        <div class="pool-status">
          剩余候选：{{ lotteryStore.remainingCount }}家 / 已抽：{{ lotteryStore.drawCount }}次
        </div>
        
        <button class="btn btn-secondary finish-btn" @click="handleFinish">
          ✓ 完成
        </button>
      </div>
    </div>
  </div>
</template>

<style scoped>
.lottery-page {
  min-height: 100vh;
}

.lottery-header {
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
  margin-bottom: var(--spacing-xl);
}

.spinning-area {
  display: flex;
  justify-content: center;
  padding: var(--spacing-xl) 0;
}

.result-area {
  display: flex;
  flex-direction: column;
  align-items: center;
  gap: var(--spacing-l);
}

.pool-status {
  color: var(--text-hint);
  font-size: 14px;
}

.finish-btn {
  margin-top: var(--spacing-m);
}

@media (max-width: 768px) {
  .spinning-area {
    padding: var(--spacing-l) 0;
  }
}
</style>
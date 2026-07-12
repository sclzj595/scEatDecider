<script setup lang="ts">
import { ref, onMounted } from 'vue'
import { useRouter, useRoute } from 'vue-router'
import { useLotteryStore } from '@/stores/lotteryStore'
import NavigationBar from '@/components/common/NavigationBar.vue'
import ResultCard from '@/components/lottery/ResultCard.vue'

const router = useRouter()
const route = useRoute()
const lotteryStore = useLotteryStore()

const showResult = ref(false)
const showEmpty = ref(false)
const spinningItems = ref<string[]>([])

const mockNames = ['重庆小面', '麦当劳', '海底捞', '黄焖鸡米饭', '真功夫', '星巴克']

function startSpinningAnimation() {
  spinningItems.value = []
  let count = 0
  const interval = setInterval(() => {
    if (count >= 15) {
      clearInterval(interval)
      showResult.value = true
      return
    }
    const randomName = mockNames[Math.floor(Math.random() * mockNames.length)]
    spinningItems.value.push(randomName)
    if (spinningItems.value.length > 5) {
      spinningItems.value.shift()
    }
    count++
  }, 100)
}

async function handleRedraw() {
  showResult.value = false
  showEmpty.value = false
  startSpinningAnimation()
  
  try {
    await lotteryStore.redraw()
    if (!lotteryStore.currentPoi || lotteryStore.remainingCount === 0) {
      showResult.value = false
      showEmpty.value = true
    }
  } catch (error) {
    console.error('Redraw failed:', error)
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
    handleBack()
  } catch (error) {
    console.error('Finish failed:', error)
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
  } else {
    startSpinningAnimation()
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
        <div class="spinning-container">
          <div class="spinning-label">正在为您挑选美味...</div>
          <div class="spinning-names">
            <div
              v-for="(name, index) in spinningItems"
              :key="index"
              class="spinning-name"
              :style="{ opacity: (index + 1) / spinningItems.length }"
            >
              {{ name }}
            </div>
          </div>
        </div>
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
  text-align: center;
  padding: var(--spacing-xxl);
}

.spinning-container {
  background: var(--surface);
  border-radius: var(--radius-xl);
  padding: var(--spacing-xl);
  box-shadow: var(--shadow-l);
}

.spinning-label {
  color: var(--text-secondary);
  margin-bottom: var(--spacing-xl);
  font-size: 16px;
}

.spinning-names {
  min-height: 120px;
  display: flex;
  flex-direction: column;
  align-items: center;
  justify-content: center;
  gap: var(--spacing-s);
}

.spinning-name {
  font-size: 28px;
  font-weight: bold;
  color: var(--primary);
  transition: opacity 0.1s ease;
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
  .spinning-name {
    font-size: 20px;
  }
}
</style>
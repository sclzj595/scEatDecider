import { computed } from 'vue'
import { useLotteryStore } from '@/stores/lotteryStore'

export function useLottery() {
  const store = useLotteryStore()

  const isReady = computed(() => !!store.currentSessionId)
  const hasResult = computed(() => !!store.currentPoi)

  const startLottery = async (lat: number, lng: number) => {
    await store.createSession(lat, lng)
    await store.draw()
  }

  const handleRedraw = async () => {
    await store.redraw()
  }

  const handleFinish = async () => {
    if (store.currentPoi) {
      await store.finish()
    }
  }

  const handleReset = () => {
    store.reset()
  }

  return {
    currentPoi: computed(() => store.currentPoi),
    isSpinning: computed(() => store.isSpinning),
    remainingCount: computed(() => store.remainingCount),
    drawCount: computed(() => store.drawCount),
    filter: computed(() => store.filter),
    isReady,
    hasResult,
    startLottery,
    handleRedraw,
    handleFinish,
    handleReset,
    setFilter: (filter: Partial<typeof store.filter>) => {
      store.filter = { ...store.filter, ...filter }
    }
  }
}
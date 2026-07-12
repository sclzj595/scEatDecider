import { defineStore } from 'pinia'
import { ref } from 'vue'
import type { Poi, Filter } from '@/types/domain'
import type { SessionResponse, DrawResponse } from '@/types/dto'
import { endpoints } from '@/api/endpoints'

export const useLotteryStore = defineStore('lottery', () => {
  const currentSessionId = ref<string>('')
  const currentPoi = ref<Poi | null>(null)
  const isSpinning = ref(false)
  const remainingCount = ref(0)
  const drawCount = ref(0)
  const filter = ref<Filter>({
    maxDistance: 0,
    maxPrice: 0,
    category: '',
    onlyOpenNow: false
  })

  async function createSession(lat: number, lng: number) {
    try {
      const response = await endpoints.session.create({
        location: { lat, lng },
        filter: {
          maxDistance: filter.value.maxDistance || undefined,
          maxPrice: filter.value.maxPrice || undefined,
          category: filter.value.category || undefined
        }
      })
      if (response.code === 0) {
        currentSessionId.value = response.data.sessionId
        remainingCount.value = response.data.remainingCount
        drawCount.value = response.data.drawCount
      }
      return response
    } catch (error) {
      console.error('Create session failed:', error)
      throw error
    }
  }

  async function draw() {
    if (!currentSessionId.value || isSpinning.value) return
    isSpinning.value = true
    try {
      const response = await endpoints.session.draw(currentSessionId.value)
      if (response.code === 0) {
        currentPoi.value = response.data.poi
        remainingCount.value = response.data.remainingCount
        drawCount.value = response.data.drawCount
      }
      return response
    } catch (error) {
      console.error('Draw failed:', error)
      throw error
    } finally {
      isSpinning.value = false
    }
  }

  async function redraw() {
    if (!currentSessionId.value || isSpinning.value) return
    isSpinning.value = true
    try {
      const response = await endpoints.session.redraw(currentSessionId.value)
      if (response.code === 0) {
        currentPoi.value = response.data.poi
        remainingCount.value = response.data.remainingCount
        drawCount.value = response.data.drawCount
      }
      return response
    } catch (error) {
      console.error('Redraw failed:', error)
      throw error
    } finally {
      isSpinning.value = false
    }
  }

  async function finish() {
    if (!currentSessionId.value) return
    try {
      return await endpoints.session.finish(currentSessionId.value)
    } catch (error) {
      console.error('Finish session failed:', error)
      throw error
    }
  }

  function reset() {
    currentSessionId.value = ''
    currentPoi.value = null
    isSpinning.value = false
    remainingCount.value = 0
    drawCount.value = 0
  }

  return {
    currentSessionId,
    currentPoi,
    isSpinning,
    remainingCount,
    drawCount,
    filter,
    createSession,
    draw,
    redraw,
    finish,
    reset
  }
})
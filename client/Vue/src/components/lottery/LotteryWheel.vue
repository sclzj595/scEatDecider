<template>
  <div class="lottery-wheel-container">
    <div class="wheel-wrapper" :style="{ transform: `rotate(${rotation}deg)` }">
      <div class="wheel">
        <div class="wheel-center">
          <span class="center-icon">🎲</span>
        </div>
        <div class="wheel-sectors">
          <div 
            v-for="(sector, index) in sectors" 
            :key="index"
            class="sector"
            :style="getSectorStyle(index)"
          >
            <span class="sector-text">{{ sector }}</span>
          </div>
        </div>
      </div>
      <div class="pointer"></div>
    </div>
    <div class="wheel-status">
      <span v-if="isSpinning" class="status-text animate-pulse">正在挑选美味...</span>
      <span v-else-if="hasResult" class="status-text success">🎉 决定了！</span>
      <span v-else class="status-text">点击开始</span>
    </div>
    <div class="pool-info">
      <span>剩余候选：{{ remainingCount }}家</span>
    </div>
  </div>
</template>

<script setup lang="ts">
import { ref, watch } from 'vue'

const props = defineProps<{
  isSpinning: boolean
  hasResult: boolean
  remainingCount: number
}>()

const sectors = ['🍜', '🍲', '🍔', '🍕', '🍣', '🍱', '🌮', '🌭']
const rotation = ref(0)
const isAnimating = ref(false)



const getSectorStyle = (index: number) => {
  const angle = (index / sectors.length) * 360
  return {
    transform: `rotate(${angle}deg)`
  }
}

watch(() => props.isSpinning, (spinning) => {
  if (spinning && !isAnimating.value) {
    isAnimating.value = true
    const targetRotation = rotation.value + 360 * 5 + Math.random() * 360
    
    const startRotation = rotation.value
    const diff = targetRotation - startRotation
    const duration = 2500
    const startTime = performance.now()
    
    const stiffness = 150
    const damping = 25
    
    const animate = (currentTime: number) => {
      const elapsed = currentTime - startTime
      const progress = Math.min(elapsed / duration, 1)
      
      const springProgress = springEase(progress, stiffness, damping)
      rotation.value = startRotation + diff * springProgress
      
      if (progress < 1) {
        requestAnimationFrame(animate)
      } else {
        rotation.value = targetRotation
        isAnimating.value = false
      }
    }
    
    requestAnimationFrame(animate)
  }
})

const springEase = (t: number, stiffness: number, damping: number): number => {
  const damped = damping / (2 * Math.sqrt(stiffness))
  if (damped < 1) {
    const omega = Math.sqrt(stiffness)
    const sin = Math.sin(omega * Math.sqrt(1 - damped * damped) * t)
    const exp = Math.exp(-damped * omega * t)
    return 1 - exp * (Math.cos(omega * Math.sqrt(1 - damped * damped) * t) + (damped / Math.sqrt(1 - damped * damped)) * sin)
  } else {
    const r = -stiffness / 2
    return 1 - (1 + r * t) * Math.exp(r * t)
  }
}
</script>

<style scoped>
.lottery-wheel-container {
  display: flex;
  flex-direction: column;
  align-items: center;
  gap: var(--spacing-l);
}

.wheel-wrapper {
  position: relative;
  width: 280px;
  height: 280px;
  transition: none;
}

.wheel {
  width: 100%;
  height: 100%;
  border-radius: 50%;
  background: linear-gradient(135deg, var(--surface) 0%, #252B3C 100%);
  border: 4px solid var(--primary);
  position: relative;
  overflow: hidden;
  box-shadow: var(--glow);
}

.wheel-center {
  position: absolute;
  top: 50%;
  left: 50%;
  transform: translate(-50%, -50%);
  width: 56px;
  height: 56px;
  background: linear-gradient(135deg, var(--primary) 0%, var(--primary-light) 100%);
  border-radius: 50%;
  display: flex;
  align-items: center;
  justify-content: center;
  z-index: 10;
  box-shadow: 0 4px 16px rgba(255, 107, 53, 0.5);
}

.center-icon {
  font-size: 24px;
}

.wheel-sectors {
  position: absolute;
  top: 0;
  left: 0;
  width: 100%;
  height: 100%;
}

.sector {
  position: absolute;
  top: 50%;
  left: 50%;
  width: 50%;
  height: 50%;
  transform-origin: 0% 0%;
  clip-path: polygon(0 0, 100% 0, 100% 100%);
  display: flex;
  align-items: flex-start;
  justify-content: center;
  padding-top: 16px;
}

.sector:nth-child(odd) {
  background: rgba(255, 107, 53, 0.15);
}

.sector:nth-child(even) {
  background: rgba(255, 107, 53, 0.05);
}

.sector-text {
  font-size: 22px;
  transform: rotate(22.5deg);
}

.pointer {
  position: absolute;
  top: -8px;
  left: 50%;
  transform: translateX(-50%);
  width: 0;
  height: 0;
  border-left: 14px solid transparent;
  border-right: 14px solid transparent;
  border-top: 28px solid var(--primary);
  z-index: 20;
}

.wheel-status {
  text-align: center;
}

.status-text {
  font-size: 18px;
  color: var(--text-secondary);
}

.status-text.success {
  color: var(--success);
  font-weight: 600;
  animation: bounce-in 0.5s ease-out;
}

.pool-info {
  color: var(--text-hint);
  font-size: 14px;
}

@keyframes bounce-in {
  0% {
    transform: scale(0.8);
    opacity: 0;
  }
  50% {
    transform: scale(1.1);
  }
  100% {
    transform: scale(1);
    opacity: 1;
  }
}

.animate-pulse {
  animation: pulse 1.5s ease-in-out infinite;
}

@keyframes pulse {
  0%, 100% {
    opacity: 1;
  }
  50% {
    opacity: 0.5;
  }
}

@media (max-width: 768px) {
  .wheel-wrapper {
    width: 220px;
    height: 220px;
  }
  
  .wheel-center {
    width: 44px;
    height: 44px;
  }
  
  .center-icon {
    font-size: 20px;
  }
  
  .sector-text {
    font-size: 18px;
    padding-top: 12px;
  }
}
</style>
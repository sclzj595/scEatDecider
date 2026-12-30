<template>
  <Transition name="toast">
    <div v-if="visible" class="error-toast" :class="{ 'error': type === 'error', 'success': type === 'success', 'warning': type === 'warning' }">
      <span class="toast-icon">{{ icon }}</span>
      <span class="toast-message">{{ message }}</span>
      <button class="toast-close" @click="close">✕</button>
    </div>
  </Transition>
</template>

<script setup lang="ts">
import { computed, watch, ref } from 'vue'

const props = defineProps<{
  visible: boolean
  message: string
  type?: 'error' | 'success' | 'warning' | 'info'
  duration?: number
}>()

const emit = defineEmits<{
  close: []
}>()

const show = ref(props.visible)

const icon = computed(() => {
  switch (props.type) {
    case 'success': return '✓'
    case 'warning': return '⚠'
    case 'error': return '✕'
    default: return 'ℹ'
  }
})

watch(() => props.visible, (val) => {
  show.value = val
  if (val && props.duration && props.duration > 0) {
    setTimeout(() => {
      emit('close')
    }, props.duration)
  }
})

function close() {
  emit('close')
}
</script>

<style scoped>
.error-toast {
  position: fixed;
  top: var(--spacing-xl);
  right: var(--spacing-xl);
  display: flex;
  align-items: center;
  gap: var(--spacing-s);
  padding: var(--spacing-m);
  border-radius: var(--radius-m);
  box-shadow: var(--shadow-l);
  z-index: 1000;
  animation: slide-in 0.3s ease-out;
}

.error-toast.error {
  background: rgba(244, 67, 54, 0.9);
  color: white;
}

.error-toast.success {
  background: rgba(76, 175, 80, 0.9);
  color: white;
}

.error-toast.warning {
  background: rgba(255, 193, 7, 0.9);
  color: #1A1F2E;
}

.error-toast.info {
  background: rgba(255, 107, 53, 0.9);
  color: white;
}

.toast-icon {
  font-size: 18px;
  font-weight: bold;
}

.toast-message {
  font-size: 14px;
  flex: 1;
}

.toast-close {
  background: transparent;
  border: none;
  color: inherit;
  font-size: 16px;
  cursor: pointer;
  padding: 0;
  width: 20px;
  height: 20px;
  display: flex;
  align-items: center;
  justify-content: center;
}

.toast-enter-active,
.toast-leave-active {
  transition: all 0.3s ease;
}

.toast-enter-from {
  opacity: 0;
  transform: translateX(100px);
}

.toast-leave-to {
  opacity: 0;
  transform: translateX(100px);
}

@keyframes slide-in {
  from {
    opacity: 0;
    transform: translateX(100px);
  }
  to {
    opacity: 1;
    transform: translateX(0);
  }
}

@media (max-width: 768px) {
  .error-toast {
    left: var(--spacing-m);
    right: var(--spacing-m);
    top: var(--spacing-l);
  }
}
</style>
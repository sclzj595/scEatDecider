<script setup lang="ts">
import { ref, provide } from 'vue'
import { RouterView } from 'vue-router'
import ErrorToast from '@/components/common/ErrorToast.vue'

const toastVisible = ref(false)
const toastMessage = ref('')
const toastType = ref<'error' | 'success' | 'warning' | 'info'>('error')

const showToast = (message: string, type: 'error' | 'success' | 'warning' | 'info' = 'error') => {
  toastMessage.value = message
  toastType.value = type
  toastVisible.value = true
}

const hideToast = () => {
  toastVisible.value = false
}

provide('toast', { showToast })
</script>

<template>
  <div class="app-container">
    <Transition name="page" mode="out-in">
      <RouterView v-slot="{ Component }">
        <div class="page-wrapper" :key="$route.fullPath">
          <component :is="Component" />
        </div>
      </RouterView>
    </Transition>
    
    <ErrorToast
      :visible="toastVisible"
      :message="toastMessage"
      :type="toastType"
      :duration="3000"
      @close="hideToast"
    />
  </div>
</template>

<style scoped>
.app-container {
  min-height: 100vh;
  background-color: var(--background);
}

.page-wrapper {
  min-height: 100vh;
}

.page-enter-active,
.page-leave-active {
  transition: all 0.3s ease;
}

.page-enter-from {
  opacity: 0;
  transform: translateX(20px);
}

.page-leave-to {
  opacity: 0;
  transform: translateX(-20px);
}

@media (prefers-reduced-motion: reduce) {
  .page-enter-active,
  .page-leave-active {
    transition: none;
  }
  
  .page-enter-from,
  .page-leave-to {
    opacity: 0;
    transform: none;
  }
}
</style>
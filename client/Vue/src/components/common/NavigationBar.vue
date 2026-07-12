<script setup lang="ts">
import { useRouter, useRoute } from 'vue-router'

const router = useRouter()
const route = useRoute()

const navItems = [
  { path: '/', label: '🏠 首页', icon: 'home' },
  { path: '/history', label: '📋 历史', icon: 'history' },
  { path: '/settings', label: '⚙️ 设置', icon: 'settings' }
]
</script>

<template>
  <nav class="navbar">
    <div class="navbar-content">
      <div class="navbar-brand" @click="router.push('/')">
        <span class="brand-icon">🍽️</span>
        <span class="brand-name">EatDecider</span>
      </div>
      <div class="navbar-nav">
        <button
          v-for="item in navItems"
          :key="item.path"
          class="nav-item"
          :class="{ active: route.path === item.path }"
          @click="router.push(item.path)"
        >
          {{ item.label }}
        </button>
      </div>
    </div>
  </nav>
</template>

<style scoped>
.navbar {
  background: var(--surface);
  border-bottom: 1px solid var(--divider);
  padding: var(--spacing-s) var(--spacing-xl);
  position: sticky;
  top: 0;
  z-index: 100;
}

.navbar-content {
  max-width: 1200px;
  margin: 0 auto;
  display: flex;
  align-items: center;
  justify-content: space-between;
}

.navbar-brand {
  display: flex;
  align-items: center;
  gap: var(--spacing-s);
  cursor: pointer;
}

.brand-icon {
  font-size: 24px;
}

.brand-name {
  font-size: 20px;
  font-weight: bold;
  color: var(--text-primary);
}

.navbar-nav {
  display: flex;
  gap: var(--spacing-m);
}

.nav-item {
  background: transparent;
  border: none;
  color: var(--text-secondary);
  font-size: 16px;
  cursor: pointer;
  padding: var(--spacing-s) var(--spacing-m);
  border-radius: var(--radius-s);
  transition: all 0.2s ease;
}

.nav-item:hover {
  color: var(--text-primary);
  background: var(--surface-hover);
}

.nav-item.active {
  color: var(--primary);
  background: rgba(255, 107, 53, 0.1);
}

@media (max-width: 768px) {
  .navbar {
    padding: var(--spacing-s) var(--spacing-m);
  }
  
  .brand-name {
    display: none;
  }
  
  .nav-item {
    font-size: 14px;
    padding: var(--spacing-xs) var(--spacing-s);
  }
}
</style>
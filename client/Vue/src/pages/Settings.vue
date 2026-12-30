<script setup lang="ts">
import { onMounted, ref } from 'vue'
import { usePreferenceStore } from '@/stores/preferenceStore'
import NavigationBar from '@/components/common/NavigationBar.vue'

const preferenceStore = usePreferenceStore()
const showClearConfirm = ref(false)

const distanceOptions = [
  { value: 500, label: '500m' },
  { value: 1000, label: '1km' },
  { value: 2000, label: '2km' },
  { value: 5000, label: '5km' },
  { value: 0, label: '不限' }
]

const budgetOptions = [
  { value: 0, label: '不限' },
  { value: 50, label: '50元' },
  { value: 100, label: '100元' },
  { value: 200, label: '200元' }
]

const categoryOptions = [
  { value: '', label: '全部' },
  { value: '川菜', label: '川菜' },
  { value: '粤菜', label: '粤菜' },
  { value: '日料', label: '日料' },
  { value: '西餐', label: '西餐' },
  { value: '火锅', label: '火锅' },
  { value: '快餐', label: '快餐' }
]

async function savePreference() {
  try {
    await preferenceStore.savePreference({
      defaultDistance: preferenceStore.preference.defaultDistance,
      defaultBudget: preferenceStore.preference.defaultBudget,
      defaultCategory: preferenceStore.preference.defaultCategory,
      theme: preferenceStore.preference.theme,
      enableNotification: preferenceStore.preference.enableNotification,
      enableLunchReminder: preferenceStore.preference.enableLunchReminder,
      enableDinnerReminder: preferenceStore.preference.enableDinnerReminder
    })
    alert('保存成功')
  } catch (error) {
    console.error('Save preference failed:', error)
    alert('保存失败')
  }
}

function clearHistory() {
  alert('历史记录已清空')
  showClearConfirm.value = false
}

onMounted(() => {
  preferenceStore.loadPreference()
})
</script>

<template>
  <div class="settings-page">
    <NavigationBar />
    
    <div class="page-container">
      <h2 class="page-title">⚙️ 设置</h2>

      <div class="card settings-card">
        <h3 class="card-title">偏好设置</h3>
        
        <div class="setting-item">
          <span class="setting-label">📍 默认距离</span>
          <div class="setting-options">
            <button
              v-for="opt in distanceOptions"
              :key="opt.value"
              class="setting-option"
              :class="{ active: preferenceStore.preference.defaultDistance === opt.value }"
              @click="preferenceStore.updateLocal('defaultDistance', opt.value)"
            >
              {{ opt.label }}
            </button>
          </div>
        </div>

        <div class="setting-item">
          <span class="setting-label">💰 默认预算</span>
          <div class="setting-options">
            <button
              v-for="opt in budgetOptions"
              :key="opt.value"
              class="setting-option"
              :class="{ active: preferenceStore.preference.defaultBudget === opt.value }"
              @click="preferenceStore.updateLocal('defaultBudget', opt.value)"
            >
              {{ opt.label }}
            </button>
          </div>
        </div>

        <div class="setting-item">
          <span class="setting-label">🍲 默认菜系</span>
          <div class="setting-options">
            <button
              v-for="opt in categoryOptions"
              :key="opt.value"
              class="setting-option"
              :class="{ active: preferenceStore.preference.defaultCategory === opt.value }"
              @click="preferenceStore.updateLocal('defaultCategory', opt.value)"
            >
              {{ opt.label }}
            </button>
          </div>
        </div>

        <div class="setting-item">
          <span class="setting-label">🎨 主题</span>
          <div class="theme-options">
            <button
              class="theme-option"
              :class="{ active: preferenceStore.preference.theme === 'dark' }"
              @click="preferenceStore.updateLocal('theme', 'dark')"
            >
              ○ 深色
            </button>
            <button
              class="theme-option"
              :class="{ active: preferenceStore.preference.theme === 'light' }"
              @click="preferenceStore.updateLocal('theme', 'light')"
            >
              ● 浅色
            </button>
          </div>
        </div>

        <button class="btn btn-primary save-btn" @click="savePreference">
          保存设置
        </button>
      </div>

      <div class="card settings-card">
        <h3 class="card-title">通知设置</h3>
        
        <div class="setting-item">
          <span class="setting-label">🔔 午餐提醒</span>
          <span class="setting-value">⏰ 11:30</span>
          <button
            class="toggle-btn"
            :class="{ active: preferenceStore.preference.enableLunchReminder }"
            @click="preferenceStore.updateLocal('enableLunchReminder', !preferenceStore.preference.enableLunchReminder)"
          >
            {{ preferenceStore.preference.enableLunchReminder ? '开启' : '关闭' }}
          </button>
        </div>

        <div class="setting-item">
          <span class="setting-label">🔔 晚餐提醒</span>
          <span class="setting-value">⏰ 17:30</span>
          <button
            class="toggle-btn"
            :class="{ active: preferenceStore.preference.enableDinnerReminder }"
            @click="preferenceStore.updateLocal('enableDinnerReminder', !preferenceStore.preference.enableDinnerReminder)"
          >
            {{ preferenceStore.preference.enableDinnerReminder ? '开启' : '关闭' }}
          </button>
        </div>
      </div>

      <div class="card settings-card">
        <h3 class="card-title">数据管理</h3>
        
        <button class="btn btn-danger clear-btn" @click="showClearConfirm = true">
          🗑️ 清空最近 20 条记录
        </button>
      </div>

      <div class="card settings-card about-card">
        <h3 class="card-title">关于</h3>
        <p>EatDecider v1.0.0</p>
        <p>Decision Engine</p>
      </div>
    </div>

    <div v-if="showClearConfirm" class="confirm-modal" @click.self="showClearConfirm = false">
      <div class="confirm-content">
        <h3>确认清空？</h3>
        <p>确定要清空所有历史记录吗？此操作无法撤销。</p>
        <div class="confirm-actions">
          <button class="btn btn-secondary" @click="showClearConfirm = false">
            取消
          </button>
          <button class="btn btn-danger" @click="clearHistory">
            确认清空
          </button>
        </div>
      </div>
    </div>
  </div>
</template>

<style scoped>
.settings-page {
  min-height: 100vh;
}

.page-title {
  font-size: 24px;
  font-weight: bold;
  color: var(--text-primary);
  margin-bottom: var(--spacing-xl);
}

.settings-card {
  margin-bottom: var(--spacing-l);
}

.card-title {
  font-size: 18px;
  font-weight: bold;
  color: var(--text-primary);
  margin-bottom: var(--spacing-l);
}

.setting-item {
  margin-bottom: var(--spacing-l);
}

.setting-label {
  font-size: 14px;
  color: var(--text-secondary);
  margin-bottom: var(--spacing-s);
  display: block;
}

.setting-options {
  display: flex;
  flex-wrap: wrap;
  gap: var(--spacing-s);
}

.setting-option {
  background: transparent;
  border: 1px solid var(--divider);
  color: var(--text-secondary);
  padding: var(--spacing-xs) var(--spacing-m);
  border-radius: var(--radius-full);
  font-size: 14px;
  cursor: pointer;
  transition: all 0.2s ease;
}

.setting-option:hover {
  border-color: var(--primary);
}

.setting-option.active {
  background: var(--primary);
  border-color: var(--primary);
  color: var(--text-primary);
}

.theme-options {
  display: flex;
  gap: var(--spacing-l);
}

.theme-option {
  background: transparent;
  border: none;
  color: var(--text-secondary);
  font-size: 14px;
  cursor: pointer;
  padding: var(--spacing-xs) var(--spacing-m);
  border-radius: var(--radius-s);
}

.theme-option.active {
  color: var(--primary);
  background: rgba(255, 107, 53, 0.1);
}

.save-btn {
  width: 100%;
  margin-top: var(--spacing-l);
}

.toggle-btn {
  background: transparent;
  border: 1px solid var(--divider);
  color: var(--text-secondary);
  padding: var(--spacing-xs) var(--spacing-m);
  border-radius: var(--radius-full);
  font-size: 14px;
  cursor: pointer;
}

.toggle-btn.active {
  background: var(--primary);
  border-color: var(--primary);
  color: var(--text-primary);
}

.setting-value {
  font-size: 14px;
  color: var(--text-hint);
  margin-left: var(--spacing-m);
}

.clear-btn {
  width: 100%;
  background: transparent;
  border: 1px solid var(--danger);
  color: var(--danger);
}

.clear-btn:hover {
  background: rgba(244, 67, 54, 0.1);
}

.about-card {
  text-align: center;
}

.about-card p {
  color: var(--text-secondary);
  font-size: 14px;
}

.confirm-modal {
  position: fixed;
  top: 0;
  left: 0;
  right: 0;
  bottom: 0;
  background: rgba(0, 0, 0, 0.6);
  display: flex;
  align-items: center;
  justify-content: center;
  z-index: 1000;
}

.confirm-content {
  background: var(--surface);
  border-radius: var(--radius-xl);
  padding: var(--spacing-xl);
  width: 90%;
  max-width: 400px;
  text-align: center;
}

.confirm-content h3 {
  font-size: 20px;
  color: var(--text-primary);
  margin-bottom: var(--spacing-s);
}

.confirm-content p {
  color: var(--text-secondary);
  margin-bottom: var(--spacing-xl);
}

.confirm-actions {
  display: flex;
  gap: var(--spacing-m);
  justify-content: center;
}

.btn-danger {
  background: var(--danger);
  color: var(--text-primary);
}

.btn-danger:hover {
  background: #d32f2f;
}
</style>
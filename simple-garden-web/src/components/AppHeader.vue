<script setup>
import { ref, computed, onMounted } from 'vue'
import { useRoute } from 'vue-router'

const emit = defineEmits(['toggle-menu'])

const route = useRoute()
const autoWater = ref(false)

const pageTitle = computed(() => {
  return route.path === '/schedule' ? 'расписание' : 'главная'
})

function onMenuClick() {
  emit('toggle-menu')
}

async function fetchAutopilot() {
  try {
    const res = await fetch('/api/autopilot')
    if (res.ok) {
      const data = await res.json()
      autoWater.value = data.enabled
    }
  } catch (e) {
    console.error('Ошибка загрузки автопилота:', e)
  }
}

async function toggleAutopilot() {
  autoWater.value = !autoWater.value
  try {
    const res = await fetch('/api/autopilot', {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ enabled: autoWater.value })
    })
    if (!res.ok) throw new Error(`HTTP ${res.status}`)
  } catch (e) {
    autoWater.value = !autoWater.value
    console.error('Ошибка сохранения автопилота:', e)
  }
}

onMounted(fetchAutopilot)
</script>

<template>
  <header class="app-header">
    <div class="header-top">
      <button class="menu-btn" aria-label="Меню" @click="onMenuClick">
        <svg width="15" height="17" viewBox="0 0 15 17" fill="none" xmlns="http://www.w3.org/2000/svg">
          <path d="M9.24912 6.219V6.2189M9.24912 6.2189V4C9.24912 3.07174 9.61784 2.1815 10.2741 1.52513C10.9305 0.868749 11.8206 0.5 12.7488 0.5H14.0611C14.1772 0.5 14.2884 0.546094 14.3705 0.628141C14.4525 0.710188 14.4986 0.821468 14.4986 0.9375V2.25C14.4986 3.17826 14.1299 4.0685 13.4736 4.72487C12.8173 5.38125 11.9271 5.75 10.999 5.75C10.3793 5.75 9.77661 5.91435 9.24912 6.2189ZM9.24912 6.2189C8.98648 6.37054 8.74248 6.55694 8.52432 6.77513C7.86801 7.4315 7.4993 8.32174 7.4993 9.25M7.4993 9.25C7.4993 11 8.37421 11.875 8.37421 13.625C8.37421 14.5716 8.06721 15.4927 7.4993 16.25M7.4993 9.25C7.4993 8.43751 7.27307 7.64107 6.84596 6.94993C6.41885 6.25878 5.80774 5.70024 5.0811 5.33688C4.35446 4.97353 3.541 4.81971 2.73188 4.89268C1.92275 4.96565 1.14993 5.26251 0.5 5.75C0.5 6.56249 0.726229 7.35893 1.15334 8.05008C1.58045 8.74122 2.19156 9.29976 2.9182 9.66312C3.64484 10.0265 4.4583 10.1803 5.26742 10.1073C6.07655 10.0344 6.84937 9.73749 7.4993 9.25ZM7.4993 16.25H1.37491M7.4993 16.25H13.6237" stroke-linecap="round" stroke="white"/>
        </svg>
      </button>

      <div class="header-titles">
        <div class="header-title">{{ pageTitle }}</div>
        <div class="header-subtitle">
          {{ route.path === '/schedule'
              ? 'Настройте удобное расписание полива'
              : 'Управление садом в ваших руках' }}
        </div>
      </div>

      <div class="auto-water">
        <div class="auto-water-label">Автополив</div>
        <div
          class="custom-toggle"
          :class="{ 'is-active': autoWater }"
          @click="toggleAutopilot"
        >
          <svg width="30" height="18" viewBox="0 0 30 18" fill="none" xmlns="http://www.w3.org/2000/svg">
            <rect width="30" height="18" rx="9" :fill="autoWater ? '#245C42' : '#E0E0E0'"/>
            <circle :cx="autoWater ? 21 : 9" cy="9" r="6" fill="white"/>
          </svg>
        </div>
      </div>
    </div>
  </header>
</template>

<style scoped lang="scss">
.app-header { width: 100%; }

.header-top {
  display: flex;
  align-items: flex-start;
  gap: 5px;
  position: relative;
  margin-bottom: 16px;
}

.menu-btn {
  width: 33px;
  height: 36px;
  background: $sg-green;
  border-radius: 16px 4px;
  border: none;
  display: flex;
  align-items: center;
  justify-content: center;
  cursor: pointer;
  flex-shrink: 0;
}

.header-titles {
  display: flex;
  flex-direction: column;
  gap: 4px;
  margin-left: 6px;
  flex: 1;
}

.header-title {
  font-size: 25px;
  line-height: 30px;
  letter-spacing: -1px;
  color: $sg-green;
  font-weight: 400;
}

.header-subtitle {
  font-size: 11px;
  line-height: 13px;
  color: $sg-text-secondary;
}

.auto-water {
  display: flex;
  flex-direction: column;
  align-items: flex-end;
  gap: 4px;
  flex-shrink: 0;
}

.auto-water-label {
  font-size: 11px;
  line-height: 13px;
  color: $sg-text-secondary;
}

.custom-toggle {
  cursor: pointer;
  display: inline-flex;
}
</style>
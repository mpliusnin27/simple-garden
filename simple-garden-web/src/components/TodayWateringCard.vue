<script setup>
import { ref, onMounted, onUnmounted, computed } from 'vue'
import { useSchedule } from '@/composables/useSchedule'

const { todayDay } = useSchedule()

const stats = ref(null)
const scheduleToday = ref([])
const error = ref(null)
let timer = null

async function fetchStats() {
  try {
    const res = await fetch('/api/stats')
    if (!res.ok) throw new Error(`HTTP ${res.status}`)
    stats.value = await res.json()
  } catch (e) {
    error.value = e.message
  }
}

async function fetchTodaySchedule() {
  try {
    const day = todayDay()
    const res = await fetch(`/api/schedule?day=${day}`)
    if (!res.ok) throw new Error(`HTTP ${res.status}`)
    scheduleToday.value = await res.json()
  } catch (e) {
    console.error('Ошибка загрузки расписания:', e)
  }
}

function formatMinutes(minutes) {
  if (minutes < 60) return `${minutes} мин`
  const h = Math.floor(minutes / 60)
  const m = minutes % 60
  return `${h} ч ${m} мин`
}

const plannedMinutes = computed(() => {
  return scheduleToday.value
    .filter(e => e.type === 'open' && e.enabled)
    .reduce((sum, e) => sum + (e.duration || 0), 0)
})

const nextWatering = computed(() => {
  if (!scheduleToday.value.length) return 'Нет запланированных поливов'
  const now = new Date()
  const currentMinutes = now.getHours() * 60 + now.getMinutes()
  const upcoming = scheduleToday.value
    .filter(e => e.type === 'open' && e.enabled)
    .map(e => e.hour * 60 + e.minute)
    .filter(mins => mins > currentMinutes)
    .sort((a, b) => a - b)
  if (!upcoming.length) return 'На сегодня поливов больше нет'
  const nextMin = upcoming[0]
  const h = Math.floor(nextMin / 60)
  const m = nextMin % 60
  return `Следующий полив в ${String(h).padStart(2, '0')}:${String(m).padStart(2, '0')}`
})

onMounted(() => {
  fetchStats()
  fetchTodaySchedule()
  timer = setInterval(() => {
    fetchStats()
    fetchTodaySchedule()
  }, 10000)
})

onUnmounted(() => {
  if (timer) clearInterval(timer)
})
</script>

<template>
  <div class="today-card">
    <div class="today-card__info">
      <div class="today-card__label">Время полива сегодня</div>

      <div v-if="error" class="today-card__error">{{ error }}</div>

      <div v-else-if="stats" class="today-card__value">
        <span class="done">{{ formatMinutes(stats.todayMinutes) }}</span>
        <span v-if="plannedMinutes > 0" class="planned">/ {{ formatMinutes(plannedMinutes) }}</span>
      </div>
      <div v-else class="today-card__value">Загрузка…</div>

      <div class="today-card__next">{{ nextWatering }}</div>
    </div>

    <div class="today-card__icon">
      <svg width="15" height="15" viewBox="0 0 15 15" fill="none" xmlns="http://www.w3.org/2000/svg">
        <path d="M7.66988 2.7871C8.1857 1.96294 8.55136 1.05388 8.74988 0.102097C9.12488 1.9771 10.2499 3.7771 11.7499 4.9771C13.2499 6.1771 13.9999 7.6021 13.9999 9.1021C14.0042 10.1388 13.7005 11.1535 13.1275 12.0174C12.5544 12.8814 11.7377 13.5557 10.781 13.955C9.82422 14.3542 8.77045 14.4604 7.75326 14.2601C6.73608 14.0597 5.80128 13.5618 5.06738 12.8296M3.5 10.0623C5.15 10.0623 6.5 8.6898 6.5 7.0248C6.5 6.1548 6.0725 5.3298 5.2175 4.6323C4.3625 3.9348 3.7175 2.8998 3.5 1.8123C3.2825 2.8998 2.645 3.9423 1.7825 4.6323C0.92 5.3223 0.5 6.1623 0.5 7.0248C0.5 8.6898 1.85 10.0623 3.5 10.0623Z" stroke-linecap="round" stroke="#D9E9B6"/>
      </svg>
    </div>
  </div>
</template>

<style scoped lang="scss">
.today-card {
  display: flex;
  align-items: flex-start;
  gap: 14px;
  background: $sg-green;
  border: 1px solid $sg-green;
  border-radius: $sg-radius-card;
  padding: 35px 20px 20px;
  color: $sg-text-on-green;
  width: 100%;
}
.today-card__info { display: flex; flex-direction: column; gap: 10px; flex: 1; }
.today-card__label { font-size: 12px; line-height: 15px; color: #D8E8DC; }
.today-card__value { display: flex; align-items: baseline; gap: 7px; }
.done { font-size: 30px; line-height: 36px; letter-spacing: -1px; color: $sg-text-on-green; }
.planned { font-size: 17px; line-height: 21px; color: $sg-text-on-green-soft; }
.today-card__next { font-size: 11px; line-height: 13px; color: #D8E8DC; }
.today-card__icon {
  width: 34px;
  height: 34px;
  background: rgba(255, 255, 255, 0.08);
  border-radius: 10px;
  display: flex;
  align-items: center;
  justify-content: center;
  flex-shrink: 0;
}
.today-card__error { font-size: 12px; color: #ffcccc; }
</style>

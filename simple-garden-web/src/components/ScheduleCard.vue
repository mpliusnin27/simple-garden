<script setup>
import { ref, onMounted } from 'vue'

const schedule = ref([])
const loading = ref(false)
const error = ref(null)

// Поля формы добавления
const newTime = ref('08:00')
const newDuration = ref(45)
const newName = ref('Утренний полив')
const newMode = ref(2) // 0-low, 1-medium, 2-high

async function fetchSchedule() {
  loading.value = true
  error.value = null
  try {
    const res = await fetch('/api/schedule')
    if (!res.ok) throw new Error(`HTTP ${res.status}`)
    schedule.value = await res.json()
  } catch (e) {
    error.value = e.message
  } finally {
    loading.value = false
  }
}

async function addEvent() {
  const [h, m] = newTime.value.split(':').map(Number)
  if (Number.isNaN(h) || Number.isNaN(m)) return

  loading.value = true
  error.value = null
  try {
    const res = await fetch('/api/schedule', {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({
        hour: h,
        minute: m,
        duration: parseInt(newDuration.value),
        name: newName.value,
        mode: parseInt(newMode.value),
        type: 'open' // Всегда открываем по расписанию
      }),
    })
    if (!res.ok) {
      const body = await res.json().catch(() => ({}))
      throw new Error(body.error || `HTTP ${res.status}`)
    }
    schedule.value = await res.json()
  } catch (e) {
    error.value = e.message
  } finally {
    loading.value = false
  }
}

async function deleteEvent(id) {
  loading.value = true
  error.value = null
  try {
    const res = await fetch(`/api/schedule/${id}`, { method: 'DELETE' })
    if (!res.ok) throw new Error(`HTTP ${res.status}`)
    schedule.value = await res.json()
  } catch (e) {
    error.value = e.message
  } finally {
    loading.value = false
  }
}

function pad(n) { return String(n).padStart(2, '0') }

// Время окончания теперь вычисляется на основе duration, которое приходит с бэкенда!
function getEndTime(startHour, startMinute, duration) {
  let total = startHour * 60 + startMinute + duration
  let h = Math.floor(total / 60) % 24
  let m = total % 60
  return `${pad(h)}:${pad(m)}`
}

function getModeText(mode) {
  if (mode === 0) return 'Слабый напор'
  if (mode === 1) return 'Средний напор'
  return 'Сильный напор'
}

onMounted(fetchSchedule)
</script>

<template>
  <div class="schedule-wrapper">
    <div class="schedule-header-row">
      <h3 class="section-title">Расписание на неделю</h3>
      <span class="section-subtitle">Понедельник ⌄</span>
    </div>

    <div v-if="loading" class="hint">Загрузка…</div>
    <div v-else-if="error" class="error-msg">{{ error }}</div>

    <div class="schedule-list">
      <div v-if="schedule.length === 0" class="empty-state">
        Нет событий
      </div>

      <!-- Карточки событий -->
      <div v-for="item in schedule" :key="item.id" class="schedule-card">
        <div class="card-left">
          <div class="number-box">{{ item.id }}</div>
          <div class="info">
            <div class="name">{{ item.name || 'Утренний основной' }}</div>
            <div class="mode">{{ getModeText(item.mode) }}</div>
          </div>
        </div>
        
        <div class="card-right">
          <!-- Время выводится с учетом duration, которое мы добавили в БД -->
          <div class="time">
            {{ pad(item.hour) }}:{{ pad(item.minute) }}–{{ getEndTime(item.hour, item.minute, item.duration) }}
          </div>
          <button class="delete-btn" @click="deleteEvent(item.id)">
            <span class="icon-trash">🗑</span> Удалить
          </button>
        </div>
      </div>

      <!-- Кнопка "Добавить полив" -->
      <div class="add-card" @click.prevent>
        <div class="add-icon">+</div>
        <div class="add-text">Добавить полив</div>
      </div>
    </div>

    <!-- Форма добавления (теперь с полями для имени, длительности и режима) -->
    <div class="schedule-form">
      <div class="form-row">
        <input type="time" v-model="newTime" />
        <input type="number" v-model="newDuration" placeholder="Мин." min="1" max="120" />
      </div>
      <div class="form-row">
        <input type="text" v-model="newName" placeholder="Название (Утренний полив)" />
        <select v-model="newMode">
          <option :value="0">Слабый</option>
          <option :value="1">Средний</option>
          <option :value="2">Сильный</option>
        </select>
      </div>
      <button class="btn btn--primary" @click="addEvent" :disabled="loading">
        Сохранить изменения
      </button>
    </div>
    
    <button class="btn btn--clear" @click="schedule = []">Очистить</button>
  </div>
</template>

<style scoped lang="scss">
/* Стили оставляем как были, только добавляем стили для новых полей формы */
.schedule-wrapper {
  display: flex;
  flex-direction: column;
  gap: 16px;
  width: 100%;
}

.schedule-header-row {
  display: flex;
  justify-content: space-between;
  align-items: baseline;
  margin-bottom: 8px;
}

.section-title {
  font-size: 15px;
  font-weight: 600;
  color: $sg-text;
  margin: 0;
}

.section-subtitle {
  font-size: 11px;
  color: $sg-text-muted;
}

.hint, .empty-state {
  text-align: center;
  padding: 24px;
  font-size: 12px;
  color: $sg-text-muted;
}

.error-msg {
  text-align: center;
  padding: 16px;
  font-size: 12px;
  color: #c0392b;
}

.schedule-list {
  display: flex;
  flex-direction: column;
  gap: 8px;
}

.schedule-card {
  display: flex;
  justify-content: space-between;
  align-items: center;
  background: $sg-card;
  border: 1px solid $sg-border;
  border-radius: $sg-radius-card;
  padding: 12px 16px;
}

.card-left {
  display: flex;
  align-items: center;
  gap: 12px;
}

.number-box {
  width: 24px;
  height: 24px;
  background: $sg-green-light;
  color: $sg-green;
  border-radius: 6px;
  display: flex;
  align-items: center;
  justify-content: center;
  font-size: 10px;
  font-weight: 600;
}

.info {
  display: flex;
  flex-direction: column;
  gap: 2px;
}

.name {
  font-size: 11px;
  color: $sg-text;
  font-weight: 500;
}

.mode {
  font-size: 9px;
  color: $sg-text-muted;
}

.card-right {
  display: flex;
  align-items: center;
  gap: 16px;
}

.time {
  font-size: 10px;
  color: $sg-text-secondary;
}

.delete-btn {
  background: transparent;
  border: none;
  font-size: 9px;
  color: $sg-text-muted;
  cursor: pointer;
  display: flex;
  align-items: center;
  gap: 4px;
}

.delete-btn:hover {
  color: #c0392b;
}

.add-card {
  display: flex;
  align-items: center;
  gap: 12px;
  background: $sg-card;
  border: 1px dashed $sg-border;
  border-radius: $sg-radius-card;
  padding: 12px 16px;
  cursor: pointer;
}

.add-icon {
  width: 24px;
  height: 24px;
  background: $sg-green;
  color: white;
  border-radius: 6px;
  display: flex;
  align-items: center;
  justify-content: center;
  font-size: 14px;
  font-weight: bold;
}

.add-text {
  font-size: 11px;
  color: $sg-text-muted;
}

/* Обновленная форма */
.schedule-form {
  display: flex;
  flex-direction: column;
  gap: 8px;
  margin-top: 12px;
}

.form-row {
  display: flex;
  gap: 8px;
}

.schedule-form input,
.schedule-form select {
  flex: 1;
  padding: 8px 12px;
  border-radius: $sg-radius-btn;
  border: 1px solid $sg-border;
  background: $sg-card;
  color: $sg-text;
  font-size: 12px;
}

.btn {
  border: none;
  padding: 12px 20px;
  border-radius: $sg-radius-btn;
  font-size: 12px;
  cursor: pointer;
  text-align: center;
}

.btn--primary {
  background: $sg-green;
  color: white;
  width: 100%;
}

.btn--primary:disabled {
  opacity: 0.5;
  cursor: not-allowed;
}

.btn--clear {
  background: transparent;
  color: $sg-text;
  border: 1px solid $sg-border;
  width: 100%;
}
</style>
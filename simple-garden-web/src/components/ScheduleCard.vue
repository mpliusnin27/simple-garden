<script setup>
import { ref, onMounted } from 'vue'

const schedule = ref([])
const loading = ref(false)
const error = ref(null)

const newTime = ref('08:00')
const newAction = ref('open')

// Дни недели — пока статичны (не связаны с API)
const days = ref([
  { short: 'ПН', date: 10 },
  { short: 'ВТ', date: 11 },
  { short: 'СР', date: 12, active: true },
  { short: 'ЧТ', date: 13 },
  { short: 'ПТ', date: 14 },
  { short: 'СБ', date: 15 },
  { short: 'ВС', date: 16 },
])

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
      body: JSON.stringify({ hour: h, minute: m, type: newAction.value }),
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
function typeLabel(t) { return t === 'open' ? 'Открытие' : 'Закрытие' }
function typeStatus(t) {
  return t === 'open'
    ? { status: 'active', statusText: 'Открытие' }
    : { status: 'done', statusText: 'Закрытие' }
}

onMounted(fetchSchedule)
</script>

<template>
  <div class="schedule-card">
    <div class="schedule-card__title">Расписание</div>

    <div class="week">
      <div
        v-for="d in days"
        :key="d.short"
        class="week-day"
        :class="{ 'week-day--active': d.active }"
      >
        <div class="week-day__short">{{ d.short }}</div>
        <div class="week-day__date">{{ d.date }}</div>
      </div>
    </div>

    <div v-if="loading" class="schedule-card__hint">Загрузка…</div>
    <div v-else-if="error" class="schedule-card__error">{{ error }}</div>

    <div class="schedule-table">
      <div class="schedule-table__head">
        <div class="col col--name">Полив</div>
        <div class="col col--time">Время</div>
        <div class="col col--status">Состояние</div>
        <div class="col col--actions"></div>
      </div>

      <div v-if="!loading && schedule.length === 0" class="empty-state">
        Нет событий
      </div>

      <div
        v-for="item in schedule"
        :key="item.id"
        class="schedule-row"
        :class="{ 'schedule-row--active': item.type === 'open' }"
      >
        <div class="col col--name row-name">
          <div
            class="row-name__num"
            :class="{ 'row-name__num--active': item.type === 'open' }"
          >
            {{ item.id }}
          </div>
          <div class="row-name__text">
            <div class="row-name__title">{{ typeLabel(item.type) }}</div>
            <div class="row-name__type">{{ item.enabled ? 'Активно' : 'Выкл' }}</div>
          </div>
        </div>

        <div class="col col--time">{{ pad(item.hour) }}:{{ pad(item.minute) }}</div>

        <div class="col col--status row-status">
          <span
            class="status-dot"
            :class="{
              'status-dot--done': item.type === 'close',
              'status-dot--active': item.type === 'open',
            }"
          />
          <span class="status-text">{{ typeStatus(item.type).statusText }}</span>
        </div>

        <div class="col col--actions">
          <button class="del-btn" @click="deleteEvent(item.id)">✕</button>
        </div>
      </div>
    </div>

    <div class="schedule-form">
      <input type="time" v-model="newTime" />
      <select v-model="newAction">
        <option value="open">Открыть</option>
        <option value="close">Закрыть</option>
      </select>
      <button class="btn btn--primary" @click="addEvent" :disabled="loading">
        Добавить
      </button>
    </div>
  </div>
</template>

<style scoped lang="scss">
.schedule-card {
  width: 100%;
  background: $sg-card;
  border: 1px solid $sg-border;
  border-radius: $sg-radius-card;
  overflow: hidden;
}

.schedule-card__title {
  padding: 12px 20px;
  font-size: 15px;
  font-weight: 600;
  color: $sg-text;
}

.schedule-card__hint {
  padding: 8px 20px;
  font-size: 12px;
  color: $sg-text-muted;
}

.schedule-card__error {
  padding: 8px 20px;
  font-size: 12px;
  color: #c0392b;
}

.week {
  display: flex;
  justify-content: space-between;
  padding: 5px 20px;
  margin-bottom: 8px;
}

.week-day {
  width: 39px;
  height: 51px;
  display: flex;
  flex-direction: column;
  align-items: center;
  gap: 7px;
  padding-top: 7px;
  border-radius: $sg-radius-chip;
}

.week-day--active {
  background: $sg-green;
}

.week-day__short {
  font-size: 9px;
  line-height: 11px;
  color: $sg-text-muted;
}

.week-day--active .week-day__short {
  color: #d6e4d6;
}

.week-day__date {
  font-size: 12px;
  line-height: 15px;
  color: $sg-text;
}

.week-day--active .week-day__date {
  color: $sg-text-on-green;
}

.schedule-table {
  display: flex;
  flex-direction: column;
}

.schedule-table__head {
  display: flex;
  align-items: center;
  padding: 0 10px;
  height: 33px;
  background: $sg-row-even;
}

.col {
  font-size: 10px;
}
.col--name {
  flex: 0 0 150px;
  display: flex;
  align-items: center;
  gap: 10px;
}
.col--time {
  flex: 0 0 75px;
  color: $sg-text-secondary;
}
.col--status {
  flex: 1;
  display: flex;
  align-items: center;
  gap: 5px;
}
.col--actions {
  flex: 0 0 36px;
  display: flex;
  justify-content: flex-end;
}

.schedule-table__head .col {
  font-size: 9px;
  letter-spacing: 0.8px;
  color: $sg-text-muted;
  text-transform: uppercase;
}

.schedule-row {
  display: flex;
  align-items: center;
  height: 60px;
  padding: 0 10px;
  border-top: 1px solid $sg-border;
  background: $sg-card;
}

.schedule-row--active {
  background: $sg-row-active;
}

.row-name__num {
  width: 28px;
  height: 28px;
  background: $sg-green-light;
  border-radius: $sg-radius-chip;
  display: flex;
  align-items: center;
  justify-content: center;
  font-size: 11px;
  font-weight: 600;
  color: $sg-green;
  flex-shrink: 0;
}

.row-name__num--active {
  background: $sg-green;
  color: $sg-text-on-green;
}

.row-name__text {
  display: flex;
  flex-direction: column;
  gap: 4px;
}
.row-name__title {
  font-size: 10px;
  line-height: 12px;
  color: $sg-text;
}
.row-name__type {
  font-size: 8px;
  line-height: 10px;
  color: $sg-text-muted;
}

.status-dot {
  width: 5px;
  height: 5px;
  border-radius: 50%;
  flex-shrink: 0;
}

.status-dot--done {
  background: $sg-text-muted;
}
.status-dot--active {
  background: $sg-green-soft;
}
.status-dot--pending {
  background: $sg-border;
}

.status-text {
  font-size: 8px;
  line-height: 10px;
  color: $sg-text-muted;
}
.schedule-row--active .status-text {
  color: $sg-green;
}

.del-btn {
  background: transparent;
  border: none;
  cursor: pointer;
  color: $sg-text-muted;
  font-size: 14px;
  padding: 4px 6px;
  border-radius: 6px;
  transition: color 0.2s, background 0.2s;
}
.del-btn:hover {
  color: #c0392b;
  background: rgba(192, 57, 43, 0.08);
}

.schedule-form {
  display: flex;
  gap: 8px;
  padding: 12px 20px;
  border-top: 1px solid $sg-border;
}
.schedule-form input,
.schedule-form select {
  flex: 1;
  padding: 6px 8px;
  border-radius: 8px;
  border: 1px solid $sg-border;
  background: $sg-card;
  color: $sg-text;
  font-size: 12px;
}
.schedule-form .btn--primary {
  flex: 0 0 auto;
  padding: 6px 12px;
  border-radius: 8px;
  background: $sg-green;
  color: $sg-text-on-green;
  border: none;
  cursor: pointer;
  font-size: 12px;
}
.schedule-form .btn--primary:disabled {
  opacity: 0.5;
  cursor: not-allowed;
}

.empty-state {
  text-align: center;
  padding: 24px;
  color: $sg-text-muted;
  font-size: 12px;
}
</style>
<script setup>
import { ref, onMounted, computed } from 'vue'

const schedule = ref([])
const loading = ref(false)
const error = ref(null)

const newTime = ref('08:00')
const newAction = ref('open')
const newDuration = ref(10)

const days = ref([])
const weekDays = ['ПН', 'ВТ', 'СР', 'ЧТ', 'ПТ', 'СБ', 'ВС']
const selectedDayIndex = ref(0)

function generateDays() {
  const today = new Date()
  const result = []
  for (let i = -7; i <= 7; i++) {
    const d = new Date(today)
    d.setDate(today.getDate() + i)
    let dayOfWeek = d.getDay() - 1
    if (dayOfWeek < 0) dayOfWeek = 6
    result.push({
      short: weekDays[dayOfWeek],
      date: d.getDate(),
      fullDate: d,
      dayOfWeek: dayOfWeek,
      isToday: i === 0,
      isPast: i < 0,
      index: i
    })
  }
  days.value = result
  selectedDayIndex.value = result.findIndex(d => d.isToday)
}

const selectedDay = computed(() => days.value[selectedDayIndex.value] || null)

async function fetchSchedule() {
  if (!selectedDay.value) return
  loading.value = true
  error.value = null
  try {
    const res = await fetch(`/api/schedule?day=${selectedDay.value.dayOfWeek}`)
    if (!res.ok) throw new Error(`HTTP ${res.status}`)
    schedule.value = await res.json()
  } catch (e) {
    error.value = e.message
  } finally {
    loading.value = false
  }
}

async function addEvent() {
  if (!selectedDay.value) return
  const [h, m] = newTime.value.split(':').map(Number)
  if (Number.isNaN(h) || Number.isNaN(m)) return

  if (selectedDay.value.isToday) {
    const now = new Date()
    const eventDate = new Date()
    eventDate.setHours(h, m, 0, 0)
    if (eventDate - now < 60000) {
      error.value = 'Нельзя добавить событие менее чем за 1 минуту до начала'
      return
    }
  }

  loading.value = true
  error.value = null
  try {
    const res = await fetch('/api/schedule', {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({
        day: selectedDay.value.dayOfWeek,
        hour: h,
        minute: m,
        type: newAction.value,
        duration: newAction.value === 'open' ? (parseInt(newDuration.value) || 0) : 0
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

function selectDay(index) {
  selectedDayIndex.value = index
  fetchSchedule()
}

function pad(n) { return String(n).padStart(2, '0') }
function typeLabel(t) { return t === 'open' ? 'Открытие' : 'Закрытие' }

function getEventStatus(item) {
  if (!item.enabled) {
    return { text: 'Выключено', class: 'is-disabled' }
  }
  if (selectedDay.value && !selectedDay.value.isToday) {
    return { text: 'Активно', class: 'is-pending' }
  }
  const nowDate = new Date()
  const eventDate = new Date()
  eventDate.setHours(item.hour, item.minute, 0, 0)
  const diffMs = eventDate - nowDate
  const diffMins = Math.floor(Math.abs(diffMs) / 60000)
  const hours = Math.floor(diffMins / 60)
  const mins = diffMins % 60
  let timeStr = ''
  if (hours > 0) timeStr += `${hours} ч `
  timeStr += `${mins} мин`
  if (diffMs > 0) {
    return { text: `Начнётся через ${timeStr}`, class: 'is-pending' }
  } else {
    return { text: `Завершено ${timeStr} назад`, class: 'is-done' }
  }
}

onMounted(() => {
  generateDays()
  fetchSchedule()
})
</script>

<template>
  <div class="schedule-card">
    <div class="schedule-card__title">
      Расписание
      <span v-if="selectedDay" style="font-weight: normal; font-size: 12px; color: #888;">
        ({{ selectedDay.short }}, {{ selectedDay.date }})
      </span>
    </div>

    <div class="week-scroll">
      <div class="week">
        <div
          v-for="(d, index) in days"
          :key="index"
          class="week-day"
          :class="{
            'week-day--active': index === selectedDayIndex,
            'week-day--past': d.isPast
          }"
          @click="selectDay(index)"
        >
          <div class="week-day__short">{{ d.short }}</div>
          <div class="week-day__date">{{ d.date }}</div>
        </div>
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
        Нет событий на этот день
      </div>

      <div
        v-for="item in schedule"
        :key="item.id"
        class="schedule-row"
        :class="getEventStatus(item).class"
      >
        <div class="col col--name row-name">
          <div class="row-name__num" :class="getEventStatus(item).class">
            {{ item.id }}
          </div>
          <div class="row-name__text">
            <div class="row-name__title">
              {{ typeLabel(item.type) }}
              <span v-if="item.duration" class="duration-badge">{{ item.duration }} мин</span>
            </div>
            <div class="row-name__type">{{ item.enabled ? 'Активно' : 'Выкл' }}</div>
          </div>
        </div>

        <div class="col col--time">{{ pad(item.hour) }}:{{ pad(item.minute) }}</div>

        <div class="col col--status row-status">
          <span class="status-dot" :class="getEventStatus(item).class" />
          <span class="status-text">{{ getEventStatus(item).text }}</span>
        </div>

        <div class="col col--actions">
          <button class="del-btn" @click="deleteEvent(item.id)">✕</button>
        </div>
      </div>
    </div>

    <div class="schedule-form" v-if="selectedDay && !selectedDay.isPast">
      <input type="time" v-model="newTime" />
      <select v-model="newAction">
        <option value="open">Открыть</option>
        <option value="close">Закрыть</option>
      </select>
      <input
        v-if="newAction === 'open'"
        type="number"
        v-model="newDuration"
        placeholder="мин"
        min="1"
        max="120"
        class="duration-input"
      />
      <button class="btn btn--primary" @click="addEvent" :disabled="loading">
        Добавить
      </button>
    </div>
    <div v-else-if="selectedDay && selectedDay.isPast" class="past-hint">
      Этот день уже прошёл. Нельзя добавить событие.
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

.week-scroll {
  overflow-x: auto;
  white-space: nowrap;
  padding: 0 20px;
  scrollbar-width: none;
  &::-webkit-scrollbar { display: none; }
}

.week {
  display: flex;
  gap: 8px;
  padding: 5px 0;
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
  cursor: pointer;
  flex-shrink: 0;
  transition: background 0.2s;
}

.week-day--active {
  background: $sg-green;
}

.week-day--past {
  opacity: 0.5;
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
  transition: background 0.3s ease;
}

.schedule-row.is-pending {
  background: $sg-row-active;
}

.schedule-row.is-done,
.schedule-row.is-disabled {
  background: #f5f5f5;
  opacity: 0.7;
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

.row-name__num.is-pending {
  background: $sg-green;
  color: $sg-text-on-green;
}

.row-name__num.is-done,
.row-name__num.is-disabled {
  background: #e0e0e0;
  color: #9e9e9e;
}

.duration-badge {
  font-size: 9px;
  color: $sg-text-muted;
  margin-left: 4px;
}

.status-dot {
  width: 6px;
  height: 6px;
  border-radius: 50%;
  flex-shrink: 0;
}

.status-dot.is-pending { background: $sg-green-soft; }
.status-dot.is-done { background: #9e9e9e; }
.status-dot.is-disabled { background: #e0e0e0; }

.status-text {
  font-size: 9px;
  line-height: 11px;
  color: $sg-text-muted;
}

.schedule-row.is-pending .status-text {
  color: $sg-green;
}

.schedule-row.is-done .status-text,
.schedule-row.is-disabled .status-text {
  color: #9e9e9e;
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

.schedule-form .duration-input {
  flex: 0 0 60px;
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

.past-hint {
  padding: 12px 20px;
  text-align: center;
  font-size: 12px;
  color: $sg-text-muted;
  border-top: 1px solid $sg-border;
}
</style>

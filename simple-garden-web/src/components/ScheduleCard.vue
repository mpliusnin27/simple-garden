<script setup>
import { ref, onMounted } from 'vue'
import { useSchedule } from '@/composables/useSchedule'

const {
  schedule, selectedDate, loading, error,
  fetchSchedule, eventsForSelectedDate, todayDateKey, weekDays, formatDateKey
} = useSchedule()

const newTime = ref('08:00')
const newAction = ref('open')
const newDuration = ref(10)
const newName = ref('Утренний полив')
const newMode = ref(2)

const days = ref([])

function generateDays() {
  const today = new Date()
  const result = []
  for (let i = -7; i <= 7; i++) {
    const d = new Date(today)
    d.setDate(today.getDate() + i)
    const dow = (d.getDay() === 0 ? 6 : d.getDay() - 1)
    result.push({
      short: weekDays[dow],
      date: d.getDate(),
      key: formatDateKey(d),
      isToday: i === 0,
      isPast: i < 0
    })
  }
  days.value = result
  if (!selectedDate.value) selectedDate.value = todayDateKey()
}

function selectWeekDay(key) {
  selectedDate.value = key
  fetchSchedule(key)
}

async function addEvent() {
  const [h, m] = newTime.value.split(':').map(Number)
  if (Number.isNaN(h) || Number.isNaN(m) || !selectedDate.value) return

  loading.value = true
  error.value = null
  try {
    const res = await fetch('/api/schedule', {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({
        date: selectedDate.value,
        hour: h,
        minute: m,
        duration: newAction.value === 'open' ? (parseInt(newDuration.value) || 0) : 0,
        name: newName.value,
        mode: parseInt(newMode.value),
        type: newAction.value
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
  const res = await fetch(`/api/schedule/${id}`, { method: 'DELETE' })
  if (res.ok) schedule.value = await res.json()
}

function pad(n) { return String(n).padStart(2, '0') }
function getEndTime(sh, sm, dur) {
  const total = sh * 60 + sm + dur
  return `${pad(Math.floor(total / 60) % 24)}:${pad(total % 60)}`
}
function getModeText(mode) { return mode === 0 ? 'Слабый' : mode === 1 ? 'Средний' : 'Сильный' }
function typeLabel(t) { return t === 'open' ? 'Открытие' : 'Закрытие' }

onMounted(() => {
  generateDays()
  fetchSchedule(selectedDate.value || todayDateKey())
})
</script>

<template>
  <div class="schedule-card">
    <div class="schedule-card__title">Расписание</div>

    <div class="week-scroll">
      <div class="week">
        <div
          v-for="(d, i) in days"
          :key="i"
          class="week-day"
          :class="{ 'week-day--active': d.key === selectedDate, 'week-day--past': d.isPast }"
          @click="selectWeekDay(d.key)"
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

      <div v-if="!loading && eventsForSelectedDate.length === 0" class="empty-state">
        Нет событий
      </div>

      <div v-for="item in eventsForSelectedDate" :key="item.id" class="schedule-row">
        <div class="col col--name row-name">
          <div class="row-name__num">{{ item.id }}</div>
          <div class="row-name__text">
            <div class="row-name__title">
              {{ item.name }}
              <span v-if="item.duration" class="duration-badge">{{ item.duration }} мин</span>
            </div>
            <div class="row-name__type">{{ typeLabel(item.type) }} · {{ getModeText(item.mode) }}</div>
          </div>
        </div>

        <div class="col col--time">
          {{ pad(item.hour) }}:{{ pad(item.minute) }}–{{ getEndTime(item.hour, item.minute, item.duration) }}
        </div>

        <div class="col col--status row-status">
          <span class="status-dot" />
          <span class="status-text">{{ item.enabled ? 'Активно' : 'Выкл' }}</span>
        </div>

        <div class="col col--actions">
          <button class="del-btn" @click="deleteEvent(item.id)">✕</button>
        </div>
      </div>
    </div>

    <div class="schedule-form">
      <div class="form-row">
        <input type="time" v-model="newTime" />
        <select v-model="newAction">
          <option value="open">Открыть</option>
          <option value="close">Закрыть</option>
        </select>
        <input v-if="newAction === 'open'" type="number" v-model="newDuration" min="1" max="120" class="duration-input" />
      </div>
      <div class="form-row">
        <input type="text" v-model="newName" placeholder="Название" maxlength="31" />
        <select v-model="newMode">
          <option :value="0">Слабый</option>
          <option :value="1">Средний</option>
          <option :value="2">Сильный</option>
        </select>
      </div>
      <button class="btn btn--primary" @click="addEvent" :disabled="loading">Добавить</button>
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

/* Прокрутка недели */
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
.week-day--active { background: $sg-green; }
.week-day--past { opacity: 0.5; }
.week-day__short {
  font-size: 9px;
  line-height: 11px;
  color: $sg-text-muted;
}
.week-day--active .week-day__short { color: #d6e4d6; }
.week-day__date {
  font-size: 12px;
  line-height: 15px;
  color: $sg-text;
}
.week-day--active .week-day__date { color: $sg-text-on-green; }

.schedule-table { display: flex; flex-direction: column; }
.schedule-table__head {
  display: flex;
  align-items: center;
  padding: 0 10px;
  height: 33px;
  background: $sg-row-even;
}
.col { font-size: 10px; }
.col--name { flex: 0 0 150px; display: flex; align-items: center; gap: 10px; }
.col--time { flex: 0 0 95px; color: $sg-text-secondary; }
.col--status { flex: 1; display: flex; align-items: center; gap: 5px; }
.col--actions { flex: 0 0 36px; display: flex; justify-content: flex-end; }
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
.duration-badge { font-size: 9px; color: $sg-text-muted; margin-left: 4px; }
.status-dot { width: 6px; height: 6px; border-radius: 50%; flex-shrink: 0; background: $sg-green-soft; }
.status-text { font-size: 9px; line-height: 11px; color: $sg-text-muted; }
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
.del-btn:hover { color: #c0392b; background: rgba(192, 57, 43, 0.08); }
.schedule-form {
  display: flex;
  flex-direction: column;
  gap: 8px;
  padding: 12px 20px;
  border-top: 1px solid $sg-border;
}
.form-row { display: flex; gap: 8px; }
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
.schedule-form .duration-input { flex: 0 0 60px; }
.btn {
  border: none;
  padding: 12px 20px;
  border-radius: $sg-radius-btn;
  font-size: 12px;
  cursor: pointer;
  text-align: center;
}
.btn--primary { background: $sg-green; color: white; width: 100%; }
.btn--primary:disabled { opacity: 0.5; cursor: not-allowed; }
.empty-state {
  text-align: center;
  padding: 24px;
  color: $sg-text-muted;
  font-size: 12px;
}
</style>
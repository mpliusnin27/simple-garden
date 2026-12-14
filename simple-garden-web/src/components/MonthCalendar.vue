<script setup>
import { ref, computed } from 'vue'
import { useSchedule } from '@/composables/useSchedule'

const { selectedDate, selectDate, formatDateKey, weekDays, todayDateKey } = useSchedule()

const today = new Date()
const viewYear = ref(today.getFullYear())
const viewMonth = ref(today.getMonth())

const monthNames = ['Январь','Февраль','Март','Апрель','Май','Июнь',
                    'Июль','Август','Сентябрь','Октябрь','Ноябрь','Декабрь']
const monthLabel = computed(() => `${monthNames[viewMonth.value]} ${viewYear.value}`)

const cells = computed(() => {
  const first = new Date(viewYear.value, viewMonth.value, 1)
  let startDow = first.getDay() - 1
  if (startDow < 0) startDow = 6
  const daysInMonth = new Date(viewYear.value, viewMonth.value + 1, 0).getDate()
  const arr = []
  for (let i = 0; i < startDow; i++) arr.push(null)
  for (let d = 1; d <= daysInMonth; d++) {
    const date = new Date(viewYear.value, viewMonth.value, d)
    arr.push({ d, date, key: formatDateKey(date) })
  }
  return arr
})

function prevMonth() {
  if (viewMonth.value === 0) { viewMonth.value = 11; viewYear.value-- }
  else viewMonth.value--
}
function nextMonth() {
  if (viewMonth.value === 11) { viewMonth.value = 0; viewYear.value++ }
  else viewMonth.value++
}
function isToday(cell) {
  return cell && cell.key === todayDateKey()
}
function isSelected(cell) {
  return cell && cell.key === selectedDate.value
}
</script>

<template>
  <div class="month-cal">
    <div class="month-cal__head">
      <button @click="prevMonth">‹</button>
      <div class="month-cal__label">{{ monthLabel }}</div>
      <button @click="nextMonth">›</button>
    </div>
    <div class="month-cal__grid">
      <div v-for="w in weekDays" :key="w" class="month-cal__dow">{{ w }}</div>
      <div
        v-for="(c, i) in cells"
        :key="i"
        class="month-cal__cell"
        :class="{ 'is-empty': !c, 'is-today': isToday(c), 'is-selected': isSelected(c) }"
        @click="c && selectDate(c.key)"
      >
        <span v-if="c">{{ c.d }}</span>
      </div>
    </div>
  </div>
</template>

<style scoped lang="scss">
.month-cal {
  background: $sg-card;
  border: 1px solid $sg-border;
  border-radius: $sg-radius-card;
  padding: 12px;
}
.month-cal__head {
  display: flex; align-items: center; justify-content: space-between; margin-bottom: 8px;
  button { background: transparent; border: none; font-size: 18px; cursor: pointer; color: $sg-green; }
  .month-cal__label { font-size: 13px; font-weight: 600; color: $sg-text; }
}
.month-cal__grid {
  display: grid;
  grid-template-columns: repeat(7, 1fr);
  gap: 4px;
}
.month-cal__dow {
  font-size: 9px; color: $sg-text-muted; text-align: center; padding: 4px 0;
}
.month-cal__cell {
  height: 36px;
  width: 100%;
  display: flex; align-items: center; justify-content: center;
  font-size: 11px; color: $sg-text; border-radius: $sg-radius-chip;
  cursor: pointer;
  &.is-empty { visibility: hidden; cursor: default; }
  &.is-today { border: 1px solid $sg-green; }
  &.is-selected { background: $sg-green; color: $sg-text-on-green; font-weight: 600; }
}
</style>
import { ref, computed } from 'vue'

const schedule = ref([])
const selectedDate = ref(null) // YYYYMMDD число
const loading = ref(false)
const error = ref(null)

const weekDays = ['ПН', 'ВТ', 'СР', 'ЧТ', 'ПТ', 'СБ', 'ВС']

function formatDateKey(d) {
  const y = d.getFullYear()
  const m = String(d.getMonth() + 1).padStart(2, '0')
  const day = String(d.getDate()).padStart(2, '0')
  return parseInt(`${y}${m}${day}`, 10)
}

function todayDateKey() {
  return formatDateKey(new Date())
}

async function fetchSchedule(date = selectedDate.value) {
  loading.value = true
  error.value = null
  try {
    const url = date ? `/api/schedule?date=${date}` : '/api/schedule'
    const res = await fetch(url)
    if (!res.ok) throw new Error(`HTTP ${res.status}`)
    schedule.value = await res.json()
  } catch (e) {
    error.value = e.message
  } finally {
    loading.value = false
  }
}

function selectDate(date) {
  selectedDate.value = date
  fetchSchedule(date)
}

const eventsForSelectedDate = computed(() =>
  !selectedDate.value ? schedule.value : schedule.value.filter(e => e.date === selectedDate.value)
)

export function useSchedule() {
  return {
    schedule, selectedDate, loading, error, weekDays,
    formatDateKey, todayDateKey, fetchSchedule, selectDate, eventsForSelectedDate
  }
}
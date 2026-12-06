<script setup>
import { ref, onMounted } from 'vue'

const isWatering = ref(false)
const loading = ref(false)
const error = ref(null)

async function fetchStatus() {
  try {
    const res = await fetch('/api/servo/status')
    if (!res.ok) throw new Error(`HTTP ${res.status}`)
    const data = await res.json()
    isWatering.value = data.status === 'open'
    error.value = null
  } catch (e) {
    error.value = e.message
  }
}

async function startWatering() {
  loading.value = true
  error.value = null
  try {
    const res = await fetch('/api/servo/open')
    if (!res.ok) throw new Error(`HTTP ${res.status}`)
    isWatering.value = true
  } catch (e) {
    error.value = e.message
  } finally {
    loading.value = false
  }
}

async function stopWatering() {
  loading.value = true
  error.value = null
  try {
    const res = await fetch('/api/servo/close')
    if (!res.ok) throw new Error(`HTTP ${res.status}`)
    isWatering.value = false
  } catch (e) {
    error.value = e.message
  } finally {
    loading.value = false
  }
}

onMounted(fetchStatus)
</script>

<template>
  <div class="watering-controls">
    <button
      class="btn btn--primary"
      :disabled="isWatering || loading"
      @click="startWatering"
    >
      <svg width="16" height="16" viewBox="0 0 16 16" fill="none" xmlns="http://www.w3.org/2000/svg">
        <path d="M3.33279 3.33364C3.33272 3.09905 3.39457 2.8686 3.51207 2.66554C3.62958 2.46249 3.79859 2.29404 4.00204 2.17718C4.2055 2.06033 4.43619 1.99921 4.67082 2.00001C4.90545 2.0008 5.13572 2.06348 5.33837 2.18172L13.3374 6.84674C13.5392 6.96385 13.7068 7.13189 13.8234 7.33405C13.9399 7.53621 14.0014 7.76541 14.0016 7.99876C14.0018 8.2321 13.9407 8.46142 13.8245 8.66378C13.7083 8.86614 13.541 9.03446 13.3394 9.15192L5.33837 13.8183C5.13572 13.9365 4.90545 13.9992 4.67082 14C4.43619 14.0008 4.2055 13.9397 4.00204 13.8228C3.79859 13.706 3.62958 13.5375 3.51207 13.3345C3.39457 13.1314 3.33272 12.9009 3.33279 12.6664V3.33364Z" stroke-linecap="round" stroke="white"/>
      </svg>
      <span>Начать полив без расписания</span>
    </button>

    <button
      class="btn btn--secondary"
      :disabled="!isWatering || loading"
      @click="stopWatering"
    >
      <svg width="16" height="16" viewBox="0 0 16 16" fill="none" xmlns="http://www.w3.org/2000/svg">
        <path d="M10.0002 2H12.0005C12.3687 2 12.6672 2.29848 12.6672 2.66667V13.3333C12.6672 13.7015 12.3687 14 12.0005 14H10.0002C9.63199 14 9.33348 13.7015 9.33348 13.3333V2.66667C9.33348 2.29848 9.63199 2 10.0002 2ZM3.99954 2H5.99977C6.368 2 6.66651 2.29848 6.66651 2.66667V13.3333C6.66651 13.7015 6.368 14 5.99977 14H3.99954C3.63131 14 3.33279 13.7015 3.33279 13.3333V2.66667C3.33279 2.29848 3.63131 2 3.99954 2Z" stroke-linecap="round" stroke="#245C42"/>
      </svg>
      <span>Остановить полив</span>
    </button>

    <div v-if="error" class="error">{{ error }}</div>
  </div>
</template>

<style scoped lang="scss">
.watering-controls {
  display: flex;
  flex-direction: column;
  gap: 12px;
  width: 100%;
}

/* Общие стили для кнопок */
.btn {
  box-sizing: border-box;
  display: flex;
  flex-direction: row;
  justify-content: center;
  align-items: center;
  padding: 0px 16px;
  gap: 8px;
  width: 100%;
  height: 40px;
  border-radius: 10px;
  font-family: 'Inter', sans-serif;
  font-style: normal;
  font-weight: 400;
  font-size: 13px;
  line-height: 16px;
  cursor: pointer;
  transition: opacity 0.2s;
}

.btn:disabled {
  opacity: 0.6;
  cursor: not-allowed;
}

/* Кнопка "Начать полив" */
.btn--primary {
  background: #245C42;
  color: #FFFFFF;
  border: 1px solid #245C42;
}

/* Кнопка "Остановить полив" */
.btn--secondary {
  background: transparent;
  color: #245C42;
  border: 1px solid #245C42;
}

.error {
  color: #c0392b;
  font-size: 12px;
  margin-top: 8px;
}
</style>

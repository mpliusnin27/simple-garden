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
      <q-icon name="play_arrow" size="16px" />
      <span>Начать полив</span>
    </button>

    <button
      class="btn btn--secondary"
      :disabled="!isWatering || loading"
      @click="stopWatering"
    >
      <q-icon name="pause" size="16px" color="primary" />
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

.btn {
  display: flex;
  align-items: center;
  justify-content: center;
  gap: 8px;
  height: 40px;
  border-radius: $sg-radius-btn;
  font-size: 13px;
  font-family: $sg-font;
  cursor: pointer;
  transition: opacity 0.2s;
}

.btn:disabled { opacity: 0.5; cursor: not-allowed; }

.btn--primary {
  background: $sg-green;
  color: $sg-text-on-green;
  border: 1px solid $sg-green;
}

.btn--secondary {
  background: $sg-card;
  color: $sg-text;
  border: 1px solid $sg-border;
}

.error {
  color: #c0392b;
  font-size: 12px;
  margin-top: 8px;
}
</style>

<script setup>
import { ref, onMounted } from 'vue'

const status = ref('—')
const angle = ref(null)
const loading = ref(false)
const error = ref(null)

async function fetchStatus() {
  try {
    const res = await fetch('/api/servo/status')
    if (!res.ok) throw new Error(`HTTP ${res.status}`)
    const data = await res.json()
    angle.value = data.angle
    status.value = data.angle === 0 ? 'Закрыто' : 'Открыто'
    error.value = null
  } catch (e) {
    error.value = e.message
  }
}

async function sendCommand(action) {
  loading.value = true
  error.value = null
  try {
    const res = await fetch(`/api/servo/${action}`)
    if (!res.ok) throw new Error(`HTTP ${res.status}`)
    const data = await res.json()
    status.value = data.status === 'open' ? 'Открыто' : 'Закрыто'
    angle.value = data.angle
  } catch (e) {
    error.value = e.message
  } finally {
    loading.value = false
  }
}

onMounted(fetchStatus)
</script>

<template>
  <q-card class="q-pa-md" style="max-width: 400px; margin: 40px auto">
    <q-card-section>
      <div class="text-h5">Simple Garden</div>
      <div class="text-subtitle2 text-grey-7">Управление сервоприводом</div>
    </q-card-section>

    <q-card-section class="q-gutter-sm">
      <q-btn
        color="positive"
        label="Открыть"
        :loading="loading"
        :disable="loading"
        @click="sendCommand('open')"
      />
      <q-btn
        color="negative"
        label="Закрыть"
        :loading="loading"
        :disable="loading"
        @click="sendCommand('close')"
      />
    </q-card-section>

    <q-card-section>
      <div>Статус: <strong>{{ status }}</strong></div>
      <div v-if="angle !== null">Угол: {{ angle }}°</div>
      <q-banner v-if="error" class="bg-negative text-white q-mt-sm">
        {{ error }}
      </q-banner>
    </q-card-section>
  </q-card>
</template>

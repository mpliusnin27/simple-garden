<script setup>
import { ref, onMounted, onUnmounted } from 'vue'

const status = ref(null)
const error = ref(null)
let timer = null

async function fetchStatus() {
  try {
    const res = await fetch('/api/status')
    if (!res.ok) throw new Error(`HTTP ${res.status}`)
    status.value = await res.json()
    error.value = null
  } catch (e) {
    error.value = e.message
    status.value = null
  }
}

onMounted(() => {
  fetchStatus()
  timer = setInterval(fetchStatus, 5000)
})

onUnmounted(() => {
  if (timer) clearInterval(timer)
})
</script>

<template>
  <q-card class="q-pa-md">
    <q-card-section>
      <div class="text-h6">Статус устройства</div>
    </q-card-section>

    <q-card-section v-if="status">
      <q-list dense>
        <q-item>
          <q-item-section>Устройство</q-item-section>
          <q-item-section side>{{ status.device ?? '—' }}</q-item-section>
        </q-item>
        <q-item>
          <q-item-section>IP</q-item-section>
          <q-item-section side>{{ status.ip ?? '—' }}</q-item-section>
        </q-item>
        <q-item>
          <q-item-section>RSSI</q-item-section>
          <q-item-section side>{{ status.rssi ?? '—' }} dBm</q-item-section>
        </q-item>
        <q-item>
          <q-item-section>Uptime</q-item-section>
          <q-item-section side>{{ status.uptime ?? '—' }} с</q-item-section>
        </q-item>
      </q-list>
    </q-card-section>

    <q-card-section v-else-if="error">
      <q-banner class="bg-negative text-white">
        ESP32 недоступен: {{ error }}
      </q-banner>
    </q-card-section>

    <q-card-section v-else>
      <q-spinner color="primary" size="2em" />
    </q-card-section>
  </q-card>
</template>

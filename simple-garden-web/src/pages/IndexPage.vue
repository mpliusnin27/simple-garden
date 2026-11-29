<script setup>
import AppHeader from '@/components/AppHeader.vue'
import WateringControls from '@/components/WateringControls.vue'
import TodayWateringCard from '@/components/TodayWateringCard.vue'
import ScheduleCard from '@/components/ScheduleCard.vue'
import SyncFooter from '@/components/SyncFooter.vue'
</script>

<template>
  <q-page class="sg-page">
    <div class="sg-container">
      <AppHeader />
      <WateringControls />
      <TodayWateringCard />
      <ScheduleCard />
      <SyncFooter />
    </div>
  </q-page>
</template>

<style scoped lang="scss">
.sg-page {
  background: $sg-bg;
  min-height: 100vh;
  padding: 28px 32px 24px;
}

.sg-container {
  display: flex;
  flex-direction: column;
  gap: 24px;
  max-width: 412px;
  margin: 0 auto;
}
</style>

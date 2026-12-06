<script setup>
import { ref } from 'vue'
import AppHeader from '@/components/AppHeader.vue'
import WateringControls from '@/components/WateringControls.vue'
import TodayWateringCard from '@/components/TodayWateringCard.vue'
import ScheduleCard from '@/components/ScheduleCard.vue'
import SyncFooter from '@/components/SyncFooter.vue'

const leftDrawerOpen = ref(false)
</script>

<template>
  <q-page class="sg-page">
    <div class="sg-container">
      <AppHeader @toggle-menu="leftDrawerOpen = !leftDrawerOpen" />

      <WateringControls />
      <TodayWateringCard />
      <ScheduleCard />
      <SyncFooter />
    </div>

    <q-drawer v-model="leftDrawerOpen" side="left" bordered :width="250">
      <q-list padding>
        <q-item-label header class="text-weight-bold">Меню</q-item-label>

        <q-item clickable to="/" exact @click="leftDrawerOpen = false">
          <q-item-section avatar>
            <q-icon name="home" />
          </q-item-section>
          <q-item-section>Главная</q-item-section>
        </q-item>

        <q-item clickable to="/schedule" exact @click="leftDrawerOpen = false">
          <q-item-section avatar>
            <q-icon name="calendar_month" />
          </q-item-section>
          <q-item-section>Расписание</q-item-section>
        </q-item>
      </q-list>
    </q-drawer>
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

<script setup>
import { ref } from 'vue'

// TODO: заменить на данные с ESP32 (GET /api/watering/today)
const doneMinutes = ref(45)
const plannedMinutes = ref(90)
const nextWatering = ref('Следующий полив в 18:00')
</script>

<template>
  <div class="today-card">
    <div class="today-card__info">
      <div class="today-card__label">Время полива сегодня</div>

      <div class="today-card__value">
        <span class="done">{{ doneMinutes }} мин</span>
        <span class="planned">/ {{ plannedMinutes }} мин</span>
      </div>

      <div class="today-card__next">{{ nextWatering }}</div>
    </div>

    <div class="today-card__icon">
      <q-icon name="water_drop" size="18px" color="green-2" />
    </div>
  </div>
</template>

<style scoped lang="scss">
.today-card {
  display: flex;
  align-items: flex-start;
  gap: 14px;
  background: $sg-green;
  border: 1px solid $sg-green;
  border-radius: $sg-radius-card;
  padding: 35px 20px 20px;
  color: $sg-text-on-green;
  width: 100%;
}

.today-card__info {
  display: flex;
  flex-direction: column;
  gap: 10px;
  flex: 1;
}

.today-card__label {
  font-size: 12px;
  line-height: 15px;
  color: #D8E8DC;
}

.today-card__value {
  display: flex;
  align-items: baseline;
  gap: 7px;
}

.done {
  font-size: 30px;
  line-height: 36px;
  letter-spacing: -1px;
  color: $sg-text-on-green;
}

.planned {
  font-size: 17px;
  line-height: 21px;
  color: $sg-text-on-green-soft;
}

.today-card__next {
  font-size: 11px;
  line-height: 13px;
  color: #D8E8DC;
}

.today-card__icon {
  width: 34px;
  height: 34px;
  background: rgba(255, 255, 255, 0.08);
  border-radius: 10px;
  display: flex;
  align-items: center;
  justify-content: center;
  flex-shrink: 0;
}
</style>

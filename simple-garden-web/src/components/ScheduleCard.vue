<script setup>
import { ref } from 'vue'

// TODO: заменить на GET /api/schedule
const days = ref([
  { short: 'ПН', date: 10 },
  { short: 'ВТ', date: 11 },
  { short: 'СР', date: 12, active: true },
  { short: 'ЧТ', date: 13 },
  { short: 'ПТ', date: 14 },
  { short: 'СБ', date: 15 },
  { short: 'ВС', date: 16 },
])

const schedule = ref([
  {
    id: 1,
    name: 'Утренний',
    type: 'Автополив',
    time: '07:00',
    status: 'done',
    statusText: 'Выполнено',
  },
  {
    id: 2,
    name: 'Дневной',
    type: 'Ручной',
    time: '12:30',
    status: 'done',
    statusText: 'Выполнено',
  },
  {
    id: 3,
    name: 'Вечерний',
    type: 'Автополив',
    time: '18:00',
    status: 'active',
    statusText: 'Сейчас',
  },
  {
    id: 4,
    name: 'Ночной',
    type: 'Автополив',
    time: '23:00',
    status: 'pending',
    statusText: 'Ожидание',
  },
])
</script>

<template>
  <div class="schedule-card">
    <div class="schedule-card__title">Расписание</div>

    <div class="week">
      <div
        v-for="d in days"
        :key="d.short"
        class="week-day"
        :class="{ 'week-day--active': d.active }"
      >
        <div class="week-day__short">{{ d.short }}</div>
        <div class="week-day__date">{{ d.date }}</div>
      </div>
    </div>

    <div class="schedule-table">
      <div class="schedule-table__head">
        <div class="col col--name">Полив</div>
        <div class="col col--time">Время</div>
        <div class="col col--status">Состояние</div>
      </div>

      <div
        v-for="item in schedule"
        :key="item.id"
        class="schedule-row"
        :class="{ 'schedule-row--active': item.status === 'active' }"
      >
        <div class="col col--name row-name">
          <div class="row-name__num" :class="{ 'row-name__num--active': item.status === 'active' }">
            {{ item.id }}
          </div>
          <div class="row-name__text">
            <div class="row-name__title">{{ item.name }}</div>
            <div class="row-name__type">{{ item.type }}</div>
          </div>
        </div>

        <div class="col col--time">{{ item.time }}</div>

        <div class="col col--status row-status">
          <span
            class="status-dot"
            :class="{
              'status-dot--done': item.status === 'done',
              'status-dot--active': item.status === 'active',
              'status-dot--pending': item.status === 'pending',
            }"
          />
          <span class="status-text">{{ item.statusText }}</span>
        </div>
      </div>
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

.week {
  display: flex;
  justify-content: space-between;
  padding: 5px 20px;
  margin-bottom: 8px;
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
}

.week-day--active {
  background: $sg-green;
}

.week-day__short {
  font-size: 9px;
  line-height: 11px;
  color: $sg-text-muted;
}

.week-day--active .week-day__short {
  color: #d6e4d6;
}

.week-day__date {
  font-size: 12px;
  line-height: 15px;
  color: $sg-text;
}

.week-day--active .week-day__date {
  color: $sg-text-on-green;
}

.schedule-table {
  display: flex;
  flex-direction: column;
}

.schedule-table__head {
  display: flex;
  align-items: center;
  padding: 0 10px;
  height: 33px;
  background: $sg-row-even;
}

.col {
  font-size: 10px;
}
.col--name {
  flex: 0 0 150px;
  display: flex;
  align-items: center;
  gap: 10px;
}
.col--time {
  flex: 0 0 75px;
  color: $sg-text-secondary;
}
.col--status {
  flex: 1;
  display: flex;
  align-items: center;
  gap: 5px;
}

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

.schedule-row--active {
  background: $sg-row-active;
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

.row-name__num--active {
  background: $sg-green;
  color: $sg-text-on-green;
}

.row-name__text {
  display: flex;
  flex-direction: column;
  gap: 4px;
}
.row-name__title {
  font-size: 10px;
  line-height: 12px;
  color: $sg-text;
}
.row-name__type {
  font-size: 8px;
  line-height: 10px;
  color: $sg-text-muted;
}

.status-dot {
  width: 5px;
  height: 5px;
  border-radius: 50%;
  flex-shrink: 0;
}

.status-dot--done {
  background: $sg-text-muted;
}
.status-dot--active {
  background: $sg-green-soft;
}
.status-dot--pending {
  background: $sg-border;
}

.status-text {
  font-size: 8px;
  line-height: 10px;
  color: $sg-text-muted;
}
.schedule-row--active .status-text {
  color: $sg-green;
}
</style>

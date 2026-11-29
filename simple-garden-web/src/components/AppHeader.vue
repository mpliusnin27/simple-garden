<script setup>
import { ref } from 'vue'

const autoWater = ref(true)
</script>

<template>
  <header class="app-header">
    <div class="header-top">
      <button class="menu-btn" aria-label="Меню">
        <q-icon name="sprout" size="21px" color="white" />
      </button>

      <div class="header-titles">
        <div class="header-title">главная</div>
        <div class="header-subtitle">Управление автополивом</div>
      </div>

      <div class="auto-water">
        <div class="auto-water-label">Автополив</div>
        <q-toggle
          v-model="autoWater"
          color="primary"
          dense
          size="sm"
        />
      </div>
    </div>
  </header>
</template>

<style scoped lang="scss">
.app-header { width: 100%; }

.header-top {
  display: flex;
  align-items: flex-start;
  gap: 5px;
  position: relative;
}

.menu-btn {
  width: 33px;
  height: 36px;
  background: $sg-green;
  border-radius: 16px 4px;
  border: none;
  display: flex;
  align-items: center;
  justify-content: center;
  cursor: pointer;
  flex-shrink: 0;
}

.header-titles {
  display: flex;
  flex-direction: column;
  gap: 8px;
  margin-left: 6px;
  flex: 1;
}

.header-title {
  font-size: 25px;
  line-height: 30px;
  letter-spacing: -1px;
  color: $sg-green;
  font-weight: 400;
}

.header-subtitle {
  font-size: 11px;
  line-height: 13px;
  color: $sg-text-secondary;
}

.auto-water {
  display: flex;
  flex-direction: column;
  align-items: flex-end;
  gap: 4px;
  flex-shrink: 0;
}

.auto-water-label {
  font-size: 11px;
  line-height: 13px;
  color: $sg-text-secondary;
}
</style>

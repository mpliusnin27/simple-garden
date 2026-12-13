<script setup>
import { ref, computed } from 'vue'
import { useRoute } from 'vue-router'

const route = useRoute()
const autoWater = ref(true)

// Заголовок зависит от текущей страницы
const pageTitle = computed(() => {
  return route.path === '/schedule' ? 'расписание' : 'главная'
})
</script>

<template>
  <header class="app-header">
    <div class="header-top">
      <button class="menu-btn" aria-label="Меню">
        <q-icon name="sprout" size="21px" color="white" />
      </button>

      <div class="header-titles">
        <div class="header-title">{{ pageTitle }}</div>
        <!-- Подзаголовок меняется в зависимости от страницы -->
        <div class="header-subtitle">
          {{ route.path === '/schedule' ? 'Настройте удобное расписание полива' : 'Управление садом в ваших руках' }}
        </div>
      </div>

      <div class="auto-water">
        <div class="auto-water-label">Автополив</div>
        <q-toggle v-model="autoWater" color="primary" dense size="sm" />
      </div>
    </div>

    <!-- Временное меню для навигации (пока без красивого выпадающего списка) -->
    <div class="nav-links">
      <router-link to="/" class="nav-link">Главная</router-link>
      <router-link to="/schedule" class="nav-link">Расписание</router-link>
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
  margin-bottom: 16px;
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
  gap: 4px;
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

/* Стили для меню */
.nav-links {
  display: flex;
  gap: 16px;
  padding-bottom: 12px;
  border-bottom: 1px solid $sg-border;
}

.nav-link {
  font-size: 13px;
  color: $sg-text-secondary;
  text-decoration: none;
  transition: color 0.2s;
}

.nav-link:hover {
  color: $sg-green;
}

.nav-link.router-link-active {
  color: $sg-green;
  font-weight: 600;
}
</style>
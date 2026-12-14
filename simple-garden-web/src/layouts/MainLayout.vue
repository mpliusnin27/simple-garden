<script setup>
import { ref, provide } from 'vue'

const leftDrawerOpen = ref(false)
provide('leftDrawerOpen', leftDrawerOpen)
</script>

<template>
  <q-layout view="lHh Lpr lFf">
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

    <q-page-container>
      <router-view />
    </q-page-container>
  </q-layout>
</template>
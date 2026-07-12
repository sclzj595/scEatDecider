import { createRouter, createWebHistory } from 'vue-router'
import Home from '@/pages/Home.vue'
import Lottery from '@/pages/Lottery.vue'
import Map from '@/pages/Map.vue'
import History from '@/pages/History.vue'
import Settings from '@/pages/Settings.vue'

const router = createRouter({
  history: createWebHistory(),
  routes: [
    {
      path: '/',
      name: 'Home',
      component: Home
    },
    {
      path: '/lottery/:sessionId',
      name: 'Lottery',
      component: Lottery
    },
    {
      path: '/map/:sessionId',
      name: 'Map',
      component: Map
    },
    {
      path: '/history',
      name: 'History',
      component: History
    },
    {
      path: '/settings',
      name: 'Settings',
      component: Settings
    }
  ]
})

export default router
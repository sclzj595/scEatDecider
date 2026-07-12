const app = getApp()

Page({
  data: {
    locationName: '',
    locationStr: '',
    currentPoi: null,
    remainingCount: 0,
    drawCount: 0,
    isSpinning: false,
    preferences: {
      maxDistance: 2000,
      maxPrice: 100,
      category: ''
    },
    distanceOptions: [
      { label: '500m', value: 500 },
      { label: '1km', value: 1000 },
      { label: '2km', value: 2000 },
      { label: '5km', value: 5000 }
    ],
    budgetOptions: [
      { label: '50元内', value: 50 },
      { label: '100元内', value: 100 },
      { label: '200元内', value: 200 },
      { label: '不限', value: 0 }
    ],
    categoryOptions: ['全部', '川菜', '粤菜', '湘菜', '江浙菜', '火锅', '烧烤', '快餐', '西餐', '日料', '韩餐']
  },

  onLoad() {
    this.updateLocation()
    this.setData({ preferences: app.globalData.preferences })
  },

  onShow() {
    this.updateLocation()
    if (app.globalData.currentPoi) {
      this.setData({
        currentPoi: app.globalData.currentPoi,
        remainingCount: app.globalData.remainingCount,
        drawCount: app.globalData.drawCount
      })
    }
  },

  updateLocation() {
    const loc = app.globalData.location
    if (loc) {
      this.setData({
        locationStr: `${loc.lat.toFixed(4)}, ${loc.lng.toFixed(4)}`
      })
      if (app.globalData.locationName) {
        this.setData({ locationName: app.globalData.locationName })
      }
    }
  },

  refreshLocation() {
    app.initLocation()
    setTimeout(() => this.updateLocation(), 1000)
  },

  setDistance(e) {
    const value = e.currentTarget.dataset.value
    this.setData({ 'preferences.maxDistance': value })
    app.savePreferences({ maxDistance: value })
  },

  setBudget(e) {
    const value = e.currentTarget.dataset.value
    this.setData({ 'preferences.maxPrice': value })
    app.savePreferences({ maxPrice: value })
  },

  onCategoryChange(e) {
    const index = e.detail.value
    const category = index === 0 ? '' : this.data.categoryOptions[index]
    this.setData({ 'preferences.category': category })
    app.savePreferences({ category })
  },

  async startLottery() {
    if (this.data.isSpinning) return
    if (!app.globalData.location) {
      wx.showToast({ title: '请等待定位完成', icon: 'none' })
      return
    }

    this.setData({ isSpinning: true })

    try {
      const loc = app.globalData.location
      const prefs = this.data.preferences

      const createRes = await this.request('/session', {
        method: 'POST',
        data: {
          location: { lat: loc.lat, lng: loc.lng },
          filter: {
            maxDistance: prefs.maxDistance || undefined,
            maxPrice: prefs.maxPrice || undefined,
            category: prefs.category || undefined
          }
        }
      })

      if (createRes.code !== 0) {
        wx.showToast({ title: createRes.message || '创建会话失败', icon: 'none' })
        return
      }

      app.setSession(createRes.data.sessionId, createRes.data.remainingCount, createRes.data.drawCount)

      const drawRes = await this.request(`/session/${createRes.data.sessionId}/draw`, { method: 'POST' })

      if (drawRes.code !== 0) {
        wx.showToast({ title: drawRes.message || '抽奖失败', icon: 'none' })
        return
      }

      app.setCurrentPoi(drawRes.data.poi)
      app.setSession(createRes.data.sessionId, drawRes.data.remainingCount, drawRes.data.drawCount)

      this.setData({
        currentPoi: drawRes.data.poi,
        remainingCount: drawRes.data.remainingCount,
        drawCount: drawRes.data.drawCount
      })

      wx.showToast({ title: '抽奖完成！', icon: 'success' })
    } catch (err) {
      console.error('抽奖失败:', err)
      wx.showToast({ title: '网络错误，请重试', icon: 'none' })
    } finally {
      this.setData({ isSpinning: false })
    }
  },

  async redraw() {
    if (!app.globalData.currentSessionId) return

    this.setData({ isSpinning: true })

    try {
      const res = await this.request(`/session/${app.globalData.currentSessionId}/redraw`, { method: 'POST' })

      if (res.code !== 0) {
        wx.showToast({ title: res.message || '重抽失败', icon: 'none' })
        return
      }

      app.setCurrentPoi(res.data.poi)
      app.setSession(app.globalData.currentSessionId, res.data.remainingCount, res.data.drawCount)

      this.setData({
        currentPoi: res.data.poi,
        remainingCount: res.data.remainingCount,
        drawCount: res.data.drawCount
      })
    } catch (err) {
      console.error('重抽失败:', err)
      wx.showToast({ title: '网络错误，请重试', icon: 'none' })
    } finally {
      this.setData({ isSpinning: false })
    }
  },

  navigate() {
    if (!this.data.currentPoi) return

    const poi = this.data.currentPoi
    wx.openLocation({
      latitude: poi.location.lat,
      longitude: poi.location.lng,
      name: poi.name,
      address: poi.address,
      scale: 18
    })
  },

  request(url, options = {}) {
    return new Promise((resolve, reject) => {
      wx.request({
        url: `http://localhost:8080/api/v1${url}`,
        method: options.method || 'GET',
        data: options.data || {},
        header: {
          'Content-Type': 'application/json',
          'X-Client': 'MiniProgram'
        },
        success: (res) => {
          if (res.statusCode === 200) {
            resolve(res.data)
          } else {
            reject(new Error(`HTTP ${res.statusCode}`))
          }
        },
        fail: reject
      })
    })
  },

  onShareAppMessage() {
    const poi = this.data.currentPoi
    return {
      title: poi ? `今天吃：${poi.name}` : '今天吃什么？',
      path: '/pages/index/index',
      imageUrl: ''
    }
  }
})
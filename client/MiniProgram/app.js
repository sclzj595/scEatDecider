App({
  onLaunch() {
    this.initLocation()
    this.loadPreferences()
  },

  globalData: {
    location: null,
    preferences: {
      maxDistance: 2000,
      maxPrice: 100,
      category: '',
      theme: 'dark'
    },
    currentSessionId: '',
    currentPoi: null,
    remainingCount: 0,
    drawCount: 0
  },

  initLocation() {
    wx.getLocation({
      type: 'gcj02',
      success: (res) => {
        this.globalData.location = {
          lat: res.latitude,
          lng: res.longitude
        }
        this.getLocationName(res.latitude, res.longitude)
      },
      fail: (err) => {
        console.error('获取位置失败:', err)
        wx.showToast({
          title: '请开启定位权限',
          icon: 'none'
        })
        this.globalData.location = { lat: 39.9042, lng: 116.4074 }
      }
    })
  },

  getLocationName(lat, lng) {
    wx.request({
      url: `https://apis.map.qq.com/ws/geocoder/v1/?location=${lat},${lng}&key=YOUR_TENCENT_MAP_KEY`,
      success: (res) => {
        if (res.data.status === 0) {
          this.globalData.locationName = res.data.result.address_component.city
        }
      }
    })
  },

  loadPreferences() {
    try {
      const saved = wx.getStorageSync('preferences')
      if (saved) {
        this.globalData.preferences = { ...this.globalData.preferences, ...saved }
      }
    } catch (e) {
      console.error('加载偏好设置失败:', e)
    }
  },

  savePreferences(prefs) {
    this.globalData.preferences = { ...this.globalData.preferences, ...prefs }
    try {
      wx.setStorageSync('preferences', this.globalData.preferences)
    } catch (e) {
      console.error('保存偏好设置失败:', e)
    }
  },

  setSession(sessionId, remainingCount, drawCount) {
    this.globalData.currentSessionId = sessionId
    this.globalData.remainingCount = remainingCount
    this.globalData.drawCount = drawCount
  },

  setCurrentPoi(poi) {
    this.globalData.currentPoi = poi
  },

  clearSession() {
    this.globalData.currentSessionId = ''
    this.globalData.currentPoi = null
    this.globalData.remainingCount = 0
    this.globalData.drawCount = 0
  }
})
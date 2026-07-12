const app = getApp()

Page({
  data: {
    version: '1.0.0',
    distanceLabels: ['500m', '1km', '2km', '5km'],
    distanceValues: [500, 1000, 2000, 5000],
    distanceIndex: 2,
    budgetLabels: ['50元内', '100元内', '200元内', '不限'],
    budgetValues: [50, 100, 200, 0],
    budgetIndex: 1,
    categoryOptions: ['全部', '川菜', '粤菜', '湘菜', '江浙菜', '火锅', '烧烤', '快餐', '西餐', '日料', '韩餐'],
    categoryIndex: 0
  },

  onLoad() {
    this.loadPreferences()
  },

  loadPreferences() {
    const prefs = app.globalData.preferences
    
    const distIdx = this.data.distanceValues.indexOf(prefs.maxDistance)
    this.setData({ distanceIndex: distIdx >= 0 ? distIdx : 2 })

    const budgetIdx = this.data.budgetValues.indexOf(prefs.maxPrice)
    this.setData({ budgetIndex: budgetIdx >= 0 ? budgetIdx : 1 })

    const catIdx = this.data.categoryOptions.indexOf(prefs.category)
    this.setData({ categoryIndex: catIdx >= 0 ? catIdx : 0 })
  },

  onDistanceChange(e) {
    const index = e.detail.value
    const value = this.data.distanceValues[index]
    this.setData({ distanceIndex: index })
    app.savePreferences({ maxDistance: value })
  },

  onBudgetChange(e) {
    const index = e.detail.value
    const value = this.data.budgetValues[index]
    this.setData({ budgetIndex: index })
    app.savePreferences({ maxPrice: value })
  },

  onCategoryChange(e) {
    const index = e.detail.value
    const value = index === 0 ? '' : this.data.categoryOptions[index]
    this.setData({ categoryIndex: index })
    app.savePreferences({ category: value })
  },

  checkUpdate() {
    wx.showToast({ title: '当前已是最新版本', icon: 'none' })
  },

  showAbout() {
    wx.showModal({
      title: '关于 EatDecider',
      content: 'EatDecider 是一款帮助你决定今天吃什么的小程序。\n\n基于 Spring Boot + Vue + Qt 三端架构开发。\n\n版本：1.0.0',
      showCancel: false
    })
  },

  clearCache() {
    wx.showModal({
      title: '确认清除',
      content: '确定要清除所有缓存数据吗？',
      success: (res) => {
        if (res.confirm) {
          wx.clearStorageSync()
          app.clearSession()
          wx.showToast({ title: '已清除', icon: 'success' })
          this.loadPreferences()
        }
      }
    })
  },

  exportData() {
    wx.showToast({ title: '功能开发中', icon: 'none' })
  }
})
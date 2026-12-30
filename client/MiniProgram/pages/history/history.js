const app = getApp()
const { endpoints } = require('../../utils/api.js')

Page({
  data: {
    historyList: []
  },

  onLoad() {
    this.loadHistory()
  },

  onShow() {
    this.loadHistory()
  },

  async loadHistory() {
    try {
      const res = await endpoints.history.getAll()
      if (res.code === 0) {
        this.setData({ historyList: res.data || [] })
      }
    } catch (err) {
      console.error('加载历史失败:', err)
    }
  },

  async submitFeedback(e) {
    const id = e.currentTarget.dataset.id
    const type = e.currentTarget.dataset.type

    try {
      const res = await endpoints.history.feedback({
        recordId: id,
        feedback: type
      })

      if (res.code === 0) {
        wx.showToast({ title: type === 'LIKE' ? '👍 感谢好评' : '👎 已记录', icon: 'none' })
        this.loadHistory()
      } else {
        wx.showToast({ title: res.message || '提交失败', icon: 'none' })
      }
    } catch (err) {
      console.error('提交反馈失败:', err)
      wx.showToast({ title: '网络错误', icon: 'none' })
    }
  },

  clearHistory() {
    wx.showModal({
      title: '确认清空',
      content: '确定要清空所有历史记录吗？',
      success: async (res) => {
        if (res.confirm) {
          try {
            const result = await endpoints.history.clear()
            if (result.code === 0) {
              this.setData({ historyList: [] })
              wx.showToast({ title: '已清空', icon: 'success' })
            }
          } catch (err) {
            console.error('清空历史失败:', err)
            wx.showToast({ title: '清空失败', icon: 'none' })
          }
        }
      }
    })
  }
})
const ENV = 'development'

const BASE_URLS = {
  development: 'http://localhost:8080/api/v1',
  production: 'https://api.eatdecider.com/api/v1'
}

const BASE_URL = BASE_URLS[ENV]

function request(url, options) {
  options = options || {}
  return new Promise(function(resolve, reject) {
    wx.request({
      url: BASE_URL + url,
      method: options.method || 'GET',
      data: options.data || {},
      header: {
        'Content-Type': 'application/json',
        'X-Client': 'MiniProgram'
      },
      success: function(res) {
        if (res.statusCode === 200) {
          resolve(res.data)
        } else {
          reject(new Error('HTTP ' + res.statusCode))
        }
      },
      fail: reject
    })
  })
}

module.exports = {
  BASE_URL: BASE_URL,
  request: request,
  endpoints: {
    session: {
      create: function(data) { return request('/session', { method: 'POST', data: data }) },
      draw: function(sessionId) { return request('/session/' + sessionId + '/draw', { method: 'POST' }) },
      redraw: function(sessionId) { return request('/session/' + sessionId + '/redraw', { method: 'POST' }) },
      finish: function(sessionId, data) { return request('/session/' + sessionId + '/finish', { method: 'POST', data: data }) },
      get: function(sessionId) { return request('/session/' + sessionId) }
    },
    history: {
      getAll: function() { return request('/history') },
      feedback: function(data) { return request('/history/feedback', { method: 'POST', data: data }) },
      clear: function() { return request('/history', { method: 'DELETE' }) }
    },
    preference: {
      get: function() { return request('/preference') },
      update: function(data) { return request('/preference', { method: 'PUT', data: data }) }
    }
  }
}

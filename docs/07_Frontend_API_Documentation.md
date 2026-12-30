# EatDecider 前端 API 对接文档

文档版本：V1.0  
最后更新：2026-07-14  
状态：✅ 设计定稿  
依赖文档：03_Backend_Design.md

---

## 一、基础信息

### 1.1 接口基础路径

```
所有接口基础路径：/api/v1
```

### 1.2 请求协议

| 协议 | 说明 |
|------|------|
| HTTP 方法 | POST / GET / PUT / DELETE |
| 内容类型 | application/json |
| 字符编码 | UTF-8 |
| 超时时间 | 10 秒 |

### 1.3 请求头（Headers）

| Header | 值 | 说明 |
|--------|-----|------|
| Content-Type | application/json | 请求类型 |
| Accept | application/json | 响应类型 |
| X-Client | Vue | 客户端类型标识 |
| X-Client-Version | 1.0.0 | 客户端版本号 |
| X-TraceId | UUID | 链路追踪 ID（自动生成） |

### 1.4 统一响应格式

```json
{
    "code": 0,
    "message": "success",
    "timestamp": 1700000000000,
    "data": {}
}
```

| 字段 | 类型 | 说明 |
|------|------|------|
| code | number | 错误码，0 表示成功 |
| message | string | 提示信息 |
| timestamp | number | 响应时间戳（毫秒） |
| data | object/array | 业务数据 |

### 1.5 错误码规范

| Code | 含义 | HTTP Status |
|------|------|-------------|
| 0 | 成功 | 200 |
| 1001 | 参数错误 | 400 |
| 1002 | 资源不存在 | 404 |
| 1003 | 决策池已空 | 400 |
| 2001 | Provider 不可用 | 503 |
| 2002 | 定位失败 | 400 |
| 5000 | 系统内部错误 | 500 |

**说明**：所有接口统一返回 HTTP 200 或对应状态码，业务错误通过 `code` 字段区分。后端应确保 HTTP 状态码与上表一致。

### 1.6 CORS / 网络配置

**开发环境代理**：
- 前端开发环境使用 Vite 代理，将 `/api/v1` 请求转发到后端
- 代理目标：`http://localhost:8080`

**生产环境 CORS**：
- 后端需配置 CORS 响应头，允许前端域名跨域访问
- 允许的 Origin：根据部署环境配置（如 `https://eatdecider.com`）
- 允许的 Methods：`GET, POST, PUT, DELETE, OPTIONS`
- 允许的 Headers：`Content-Type, Accept, X-Client, X-Client-Version, X-TraceId`

### 1.7 数据类型说明

**weightMap 类型**：
- TypeScript 定义：`Record<string, number>`
- JSON 格式：`{"川菜": 120, "粤菜": 80, "日料": 100}`
- 键：菜系名称（字符串）
- 值：权重（整数，默认 100，范围 0-200）

---

## 二、领域模型定义

### 2.1 Location（位置）

```typescript
interface Location {
  lat: number      // 纬度
  lng: number      // 经度
}
```

### 2.2 Poi（门店信息）

```typescript
interface Poi {
  id: string              // 门店ID
  name: string            // 门店名称
  address: string         // 门店地址
  distance: number        // 距离（米）
  price: number           // 人均价格（元）
  rating: number          // 评分（1-5）
  category: string        // 菜系分类
  tags: string[]          // 标签列表
  location: Location      // 经纬度坐标
}
```

### 2.3 Filter（过滤条件）

```typescript
interface Filter {
  maxDistance: number     // 最大距离（米），0 表示不限
  maxPrice: number        // 最大预算（元），0 表示不限
  category: string        // 菜系，空字符串表示全部
  onlyOpenNow: boolean    // 是否只显示营业中
}
```

### 2.4 SessionStatus（会话状态）

```typescript
type SessionStatus = 'ACTIVE' | 'FINISHED' | 'CANCELLED'
```

### 2.5 Feedback（反馈类型）

```typescript
type Feedback = 'SATISFIED' | 'NEUTRAL' | 'UNSATISFIED'
```

### 2.6 Preference（用户偏好）

```typescript
interface Preference {
  userId: string                          // 用户ID
  defaultDistance: number                 // 默认距离（米）
  defaultBudget: number                   // 默认预算（元）
  defaultCategory: string                 // 默认菜系
  weightMap: Record<string, number>       // 菜系权重映射
  theme: 'dark' | 'light'                 // 主题
  enableNotification: boolean             // 通知总开关
  enableLunchReminder: boolean            // 午餐提醒开关
  enableDinnerReminder: boolean           // 晚餐提醒开关
}
```

### 2.7 HistoryRecord（历史记录）

```typescript
interface HistoryRecord {
  id: string              // 记录ID
  sessionId: string       // 会话ID
  poiId: string           // POI ID
  poiName: string         // POI 名称
  poiCategory: string     // 菜系分类
  chooseTime: string      // 选择时间（ISO 8601格式）
  createTime?: string     // 创建时间
  tags?: string[]         // 标签列表
  rating?: number         // 评分
  distance?: number       // 距离
  price?: number          // 价格
  feedback?: Feedback     // 反馈类型
}
```

---

## 三、决策会话 API

### 3.1 创建决策会话

**接口路径**：`POST /api/v1/session`

**功能说明**：创建一个新的决策会话，获取附近餐厅并初始化决策池

**请求体**：

```json
{
    "location": {
        "lat": 30.5728,
        "lng": 104.0668
    },
    "filter": {
        "maxDistance": 500,
        "maxPrice": 100,
        "category": "川菜"
    }
}
```

| 字段 | 类型 | 必填 | 说明 |
|------|------|------|------|
| location.lat | number | 是 | 纬度 |
| location.lng | number | 是 | 经度 |
| filter.maxDistance | number | 否 | 最大距离，不传或 0 表示不限 |
| filter.maxPrice | number | 否 | 最大预算，不传或 0 表示不限 |
| filter.category | string | 否 | 菜系，不传或空字符串表示全部 |

**成功响应**（code = 0）：

```json
{
    "code": 0,
    "message": "success",
    "timestamp": 1700000000000,
    "data": {
        "sessionId": "abc123-def456",
        "location": {
            "lat": 30.5728,
            "lng": 104.0668
        },
        "filter": {
            "maxDistance": 500,
            "maxPrice": 100,
            "category": "川菜",
            "onlyOpenNow": false
        },
        "remainingCount": 15,
        "drawCount": 0,
        "status": "ACTIVE"
    }
}
```

| 字段 | 类型 | 说明 |
|------|------|------|
| sessionId | string | 会话唯一标识 |
| location | Location | 请求的位置 |
| filter | Filter | 应用的过滤条件 |
| remainingCount | number | 决策池中剩余候选数量 |
| drawCount | number | 已抽奖次数 |
| status | SessionStatus | 会话状态 |

**错误响应**：

| Code | Message | 说明 |
|------|---------|------|
| 1001 | 参数错误 | location 或 filter 参数无效 |
| 2001 | Provider 不可用 | 无法获取附近门店数据 |
| 5000 | 系统内部错误 | 服务端异常 |

---

### 3.2 获取决策池状态

**接口路径**：`GET /api/v1/session/{sessionId}/pool`

**功能说明**：获取指定会话的决策池当前状态

**路径参数**：

| 参数 | 类型 | 说明 |
|------|------|------|
| sessionId | string | 会话ID |

**成功响应**（code = 0）：

```json
{
    "code": 0,
    "message": "success",
    "timestamp": 1700000000000,
    "data": {
        "sessionId": "abc123-def456",
        "location": {
            "lat": 30.5728,
            "lng": 104.0668
        },
        "filter": {
            "maxDistance": 500,
            "maxPrice": 100,
            "category": "川菜",
            "onlyOpenNow": false
        },
        "remainingCount": 12,
        "drawCount": 3,
        "status": "ACTIVE"
    }
}
```

**错误响应**：

| Code | Message | 说明 |
|------|---------|------|
| 1002 | 资源不存在 | sessionId 无效或会话已过期 |
| 5000 | 系统内部错误 | 服务端异常 |

---

### 3.3 抽奖

**接口路径**：`POST /api/v1/session/{sessionId}/draw`

**功能说明**：从决策池中随机抽取一家餐厅

**路径参数**：

| 参数 | 类型 | 说明 |
|------|------|------|
| sessionId | string | 会话ID |

**成功响应**（code = 0）：

```json
{
    "code": 0,
    "message": "success",
    "timestamp": 1700000000000,
    "data": {
        "poi": {
            "id": "poi-001",
            "name": "重庆小面",
            "address": "软件园一期A栋1楼",
            "distance": 580,
            "price": 28,
            "rating": 4.5,
            "category": "川菜",
            "tags": ["辣味", "快餐"],
            "location": {
                "lat": 30.5730,
                "lng": 104.0670
            }
        },
        "remainingCount": 14,
        "drawCount": 1
    }
}
```

| 字段 | 类型 | 说明 |
|------|------|------|
| poi | Poi | 抽中的门店信息 |
| remainingCount | number | 剩余候选数量（已移除本次抽中的门店） |
| drawCount | number | 当前已抽奖次数 |

**错误响应**：

| Code | Message | 说明 |
|------|---------|------|
| 1002 | 资源不存在 | sessionId 无效 |
| 1003 | 决策池已空 | 没有更多可选餐厅 |
| 5000 | 系统内部错误 | 服务端异常 |

---

### 3.4 换一家（重抽）

**接口路径**：`POST /api/v1/session/{sessionId}/redraw`

**功能说明**：在同一决策池中重新抽取，排除之前已抽中的门店

**路径参数**：

| 参数 | 类型 | 说明 |
|------|------|------|
| sessionId | string | 会话ID |

**成功响应**（code = 0）：

```json
{
    "code": 0,
    "message": "success",
    "timestamp": 1700000000000,
    "data": {
        "poi": {
            "id": "poi-002",
            "name": "麦当劳",
            "address": "软件园一期B栋1楼",
            "distance": 320,
            "price": 35,
            "rating": 4.2,
            "category": "快餐",
            "tags": ["汉堡", "薯条"],
            "location": {
                "lat": 30.5725,
                "lng": 104.0680
            }
        },
        "remainingCount": 13,
        "drawCount": 2
    }
}
```

**错误响应**：

| Code | Message | 说明 |
|------|---------|------|
| 1002 | 资源不存在 | sessionId 无效 |
| 1003 | 决策池已空 | 没有更多可选餐厅 |
| 5000 | 系统内部错误 | 服务端异常 |

---

### 3.5 结束会话

**接口路径**：`POST /api/v1/session/{sessionId}/finish`

**功能说明**：结束会话，记录最终选择

**路径参数**：

| 参数 | 类型 | 说明 |
|------|------|------|
| sessionId | string | 会话ID |

**请求体**：

```json
{
    "id": "poi-001"
}
```

| 字段 | 类型 | 必填 | 说明 |
|------|------|------|------|
| id | string | 是 | 最终选择的 POI ID |

**成功响应**（code = 0）：

```json
{
    "code": 0,
    "message": "success",
    "timestamp": 1700000000000,
    "data": {
        "sessionId": "abc123-def456",
        "location": {
            "lat": 30.5728,
            "lng": 104.0668
        },
        "filter": {
            "maxDistance": 500,
            "maxPrice": 100,
            "category": "川菜",
            "onlyOpenNow": false
        },
        "remainingCount": 14,
        "drawCount": 1,
        "status": "FINISHED"
    }
}
```

**错误响应**：

| Code | Message | 说明 |
|------|---------|------|
| 1001 | 参数错误 | POI ID 无效 |
| 1002 | 资源不存在 | sessionId 无效 |
| 5000 | 系统内部错误 | 服务端异常 |

---

### 3.6 取消会话

**接口路径**：`DELETE /api/v1/session/{sessionId}`

**功能说明**：取消会话，不记录历史

**路径参数**：

| 参数 | 类型 | 说明 |
|------|------|------|
| sessionId | string | 会话ID |

**成功响应**（code = 0）：

```json
{
    "code": 0,
    "message": "success",
    "timestamp": 1700000000000,
    "data": null
}
```

**错误响应**：

| Code | Message | 说明 |
|------|---------|------|
| 1002 | 资源不存在 | sessionId 无效 |
| 5000 | 系统内部错误 | 服务端异常 |

---

## 四、历史记录 API

### 4.1 获取历史记录

**接口路径**：`GET /api/v1/history`

**功能说明**：获取最近的历史决策记录（最多 20 条）

**成功响应**（code = 0）：

```json
{
    "code": 0,
    "message": "success",
    "timestamp": 1700000000000,
    "data": [
        {
            "id": "history-001",
            "sessionId": "abc123-def456",
            "poiId": "poi-001",
            "poiName": "重庆小面",
            "poiCategory": "川菜",
            "chooseTime": "2026-07-14T12:30:00Z",
            "createTime": "2026-07-14T12:30:00Z",
            "tags": ["辣味", "快餐"],
            "rating": 4.5,
            "distance": 580,
            "price": 28,
            "feedback": "SATISFIED"
        }
    ]
}
```

**错误响应**：

| Code | Message | 说明 |
|------|---------|------|
| 5000 | 系统内部错误 | 服务端异常 |

---

### 4.2 提交反馈

**接口路径**：`POST /api/v1/history/feedback`

**功能说明**：对历史记录提交用餐反馈

**请求体**：

```json
{
    "recordId": "history-001",
    "feedback": "SATISFIED"
}
```

| 字段 | 类型 | 必填 | 说明 |
|------|------|------|------|
| recordId | string | 是 | 历史记录ID |
| feedback | Feedback | 是 | 反馈类型：SATISFIED / NEUTRAL / UNSATISFIED |

**成功响应**（code = 0）：

```json
{
    "code": 0,
    "message": "success",
    "timestamp": 1700000000000,
    "data": null
}
```

**错误响应**：

| Code | Message | 说明 |
|------|---------|------|
| 1001 | 参数错误 | recordId 或 feedback 无效 |
| 1002 | 资源不存在 | recordId 无效 |
| 5000 | 系统内部错误 | 服务端异常 |

---

### 4.3 清空历史

**接口路径**：`DELETE /api/v1/history`

**功能说明**：清空所有历史记录

**成功响应**（code = 0）：

```json
{
    "code": 0,
    "message": "success",
    "timestamp": 1700000000000,
    "data": null
}
```

**错误响应**：

| Code | Message | 说明 |
|------|---------|------|
| 5000 | 系统内部错误 | 服务端异常 |

---

## 五、用户偏好 API

### 5.1 获取用户偏好

**接口路径**：`GET /api/v1/preference`

**功能说明**：获取当前用户的偏好设置

**成功响应**（code = 0）：

```json
{
    "code": 0,
    "message": "success",
    "timestamp": 1700000000000,
    "data": {
        "userId": "user-001",
        "defaultDistance": 500,
        "defaultBudget": 100,
        "defaultCategory": "",
        "weightMap": {
            "川菜": 120,
            "粤菜": 80,
            "日料": 100
        },
        "theme": "dark",
        "enableNotification": true,
        "enableLunchReminder": true,
        "enableDinnerReminder": true
    }
}
```

**错误响应**：

| Code | Message | 说明 |
|------|---------|------|
| 5000 | 系统内部错误 | 服务端异常 |

---

### 5.2 更新用户偏好

**接口路径**：`PUT /api/v1/preference`

**功能说明**：更新用户偏好设置

**请求体**：

```json
{
    "defaultDistance": 1000,
    "defaultBudget": 150,
    "defaultCategory": "川菜",
    "weightMap": {
        "川菜": 120,
        "粤菜": 80
    },
    "theme": "dark",
    "enableNotification": true,
    "enableLunchReminder": true,
    "enableDinnerReminder": false
}
```

| 字段 | 类型 | 必填 | 说明 |
|------|------|------|------|
| defaultDistance | number | 否 | 默认距离（米） |
| defaultBudget | number | 否 | 默认预算（元） |
| defaultCategory | string | 否 | 默认菜系 |
| weightMap | Record<string, number> | 否 | 菜系权重映射 |
| theme | 'dark' \| 'light' | 否 | 主题 |
| enableNotification | boolean | 否 | 通知总开关 |
| enableLunchReminder | boolean | 否 | 午餐提醒开关 |
| enableDinnerReminder | boolean | 否 | 晚餐提醒开关 |

**成功响应**（code = 0）：

```json
{
    "code": 0,
    "message": "success",
    "timestamp": 1700000000000,
    "data": {
        "userId": "user-001",
        "defaultDistance": 1000,
        "defaultBudget": 150,
        "defaultCategory": "川菜",
        "weightMap": {
            "川菜": 120,
            "粤菜": 80
        },
        "theme": "dark",
        "enableNotification": true,
        "enableLunchReminder": true,
        "enableDinnerReminder": false
    }
}
```

**错误响应**：

| Code | Message | 说明 |
|------|---------|------|
| 1001 | 参数错误 | 参数格式或值无效 |
| 5000 | 系统内部错误 | 服务端异常 |

---

## 六、接口调用流程图

### 6.1 完整抽奖流程

```
用户点击「开始抽奖」
    │
    ▼
POST /api/v1/session          创建会话，初始化决策池
    │
    ▼
POST /api/v1/session/{id}/draw    第一次抽奖
    │
    ▼
展示结果给用户
    │
    ├──► 用户满意 ──► POST /api/v1/session/{id}/finish ──► 结束会话
    │
    └──► 用户不满意 ──► POST /api/v1/session/{id}/redraw ──► 重抽（循环）
                                │
                                └──► 决策池空 ──► 提示用户刷新
```

### 6.2 历史反馈流程

```
用户查看历史记录
    │
    ▼
GET /api/v1/history          获取历史列表
    │
    ▼
用户点击反馈按钮
    │
    ▼
POST /api/v1/history/feedback    提交反馈
```

### 6.3 偏好设置流程

```
用户进入设置页
    │
    ▼
GET /api/v1/preference       获取当前偏好
    │
    ▼
用户修改设置
    │
    ▼
PUT /api/v1/preference       保存偏好
```

---

## 七、接口清单汇总

| 序号 | Method | Endpoint | 说明 |
|------|--------|----------|------|
| 1 | POST | /api/v1/session | 创建决策会话 |
| 2 | GET | /api/v1/session/{id}/pool | 获取决策池状态 |
| 3 | POST | /api/v1/session/{id}/draw | 抽奖 |
| 4 | POST | /api/v1/session/{id}/redraw | 换一家（重抽） |
| 5 | POST | /api/v1/session/{id}/finish | 结束会话 |
| 6 | DELETE | /api/v1/session/{id} | 取消会话 |
| 7 | GET | /api/v1/history | 获取历史记录 |
| 8 | POST | /api/v1/history/feedback | 提交反馈 |
| 9 | DELETE | /api/v1/history | 清空历史 |
| 10 | GET | /api/v1/preference | 获取用户偏好 |
| 11 | PUT | /api/v1/preference | 更新用户偏好 |

---

## 八、前端调用位置参考

### 8.1 endpoints.ts（API 定义）

文件位置：`client/Vue/src/api/endpoints.ts`

| 方法 | 调用位置 |
|------|----------|
| session.create | lotteryStore.createSession() |
| session.getPool | 暂未调用（预留） |
| session.draw | lotteryStore.draw() |
| session.redraw | lotteryStore.redraw() |
| session.finish | lotteryStore.finish() |
| session.cancel | 暂未调用（预留） |
| history.getAll | historyStore.loadHistory() |
| history.feedback | historyStore.submitFeedback() |
| history.clear | historyStore.clearHistory() |
| preference.get | preferenceStore.loadPreference() |
| preference.update | preferenceStore.savePreference() |

### 8.2 Store 调用时机

| Store 方法 | 页面 | 触发时机 |
|------------|------|----------|
| createSession | Home.vue | 用户点击「开始抽奖」 |
| draw | Home.vue | 创建会话后立即调用 |
| redraw | Lottery.vue | 用户点击「换一家」 |
| finish | Lottery.vue | 用户点击「完成」 |
| loadHistory | History.vue | 页面加载时 |
| submitFeedback | HistoryItem.vue | 用户点击反馈按钮 |
| loadPreference | Settings.vue | 页面加载时 |
| savePreference | Settings.vue | 用户点击「保存设置」 |

---

## 九、注意事项

### 9.1 决策池机制

- `draw` 和 `redraw` 操作会从决策池中移除已抽中的门店
- `remainingCount` 表示剩余可抽门店数量
- 当 `remainingCount` 为 0 时，应返回错误码 1003（决策池已空）

### 9.2 会话生命周期

- 会话创建后状态为 `ACTIVE`
- `finish` 后状态变为 `FINISHED`，记录到历史
- `cancel` 后状态变为 `CANCELLED`，不记录到历史
- 会话应有超时机制（建议 10 分钟）

### 9.3 用户标识

- V1 版本不实现用户登录，使用默认用户标识
- 后续可扩展为支持多用户

### 9.4 数据缓存

- POI 数据建议缓存（TTL 1 小时）
- 用户偏好建议缓存（TTL 7 天）

### 9.5 Filter.onlyOpenNow 字段说明

- **请求侧**：`CreateSessionRequest.filter` 中**不包含** `onlyOpenNow` 字段
- **响应侧**：`SessionResponse.filter` 中**包含** `onlyOpenNow` 字段
- **行为**：后端应默认设置 `onlyOpenNow = false`，后续版本可扩展为前端可配置

### 9.6 并发与限流

- **会话限制**：同一用户（同一设备）同时只能有一个 ACTIVE 状态的会话
- **限流建议**：单用户每分钟最多创建 5 个会话，避免恶意请求
- **超时机制**：会话创建后 10 分钟内无操作自动置为 CANCELLED

---

*本接口文档为 EatDecider 前端与后端对接的唯一依据，所有接口实现必须遵循此文档定义。*
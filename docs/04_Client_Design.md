# EatDecider 客户端详细设计文档

文档版本：V1.0  
最后更新：2026-07-12  
状态：✅ 设计定稿  
依赖文档：01_Product_PRD.md | 02_System_Architecture.md | 03_Backend_Design.md

---

## 一、三端统一设计原则

### 共享原则

| 原则 | 说明 |
|------|------|
| 🎯 同一套领域模型 | Poi、Filter、DecisionPool 三端一致 |
| 🎨 同一套设计语言 | 色彩、字体、间距统一 |
| 🔌 同一套 API | 调用相同的后端接口 |
| 📱 原生体验 | 每端发挥各自平台优势 |

### 各端定位

| 平台 | 定位 | 优势 |
|------|------|------|
| Qt Desktop | 旗舰版 | 系统集成、快捷键、托盘、性能 |
| Vue PWA | 轻量版 | 跨平台、免安装、分享方便 |
| 微信小程序 | 极简版 | 社交裂变、无需下载 |

---

## 二、页面结构统一设计

### 三端页面映射

| 页面 | Qt | Vue | 小程序 |
|------|-----|-----|--------|
| 首页 | MainWindow | Home.vue | pages/index |
| 抽奖 | LotteryWidget | Lottery.vue | 内嵌于首页 |
| 地图 | MapWidget | Map.vue | 内嵌于首页 |
| 历史 | HistoryWidget | History.vue | pages/history |
| 设置 | SettingsDialog | Settings.vue | pages/settings |

### 页面导航流程

```
首页（定位 + 过滤器 + 开始抽奖）
    │
    ▼
抽奖（动画 + 结果展示 + 换一家）
    │
    ├──► 去这里 → 地图（定位 + 导航跳转）
    │
    └──► 换一家 → 重抽（决策池中移除）
```

---

## 三、Qt 客户端设计（MVC 架构）

### 技术选型

采用：
- Qt 6.5.3
- Qt Widgets
- QSS
- MVC

**不使用：**
- Qt Quick
- QML

强调：启动快、占用低、原生体验。

### 三层架构（MVC）

```
┌─────────────────────────────────────────────────────────────────┐
│                        CONTROLLER                              │
│  Pages / Widgets / Dialogs / QSS / Animations                 │
│                   只负责 UI 渲染和交互                         │
└─────────────────────────────────────────────────────────────────┘
                                │
                                ▼
┌─────────────────────────────────────────────────────────────────┐
│                           MODEL                                │
│  Service / Repository / HttpClient / Domain Objects            │
│                    数据访问和业务逻辑                           │
└─────────────────────────────────────────────────────────────────┘
```

### 目录结构

```
EatDecider-Qt/
├── src/
│   ├── presentation/                    # 表现层（Controller）
│   │   ├── pages/
│   │   │   ├── HomePage.h/cpp          # 首页
│   │   │   ├── LotteryPage.h/cpp       # 抽奖页
│   │   │   └── HistoryPage.h/cpp       # 历史页
│   │   ├── widgets/
│   │   │   ├── ResultCard.h/cpp        # 结果卡片
│   │   │   ├── FilterPanel.h/cpp       # 过滤面板
│   │   │   └── NavigationBar.h/cpp     # 导航栏
│   │   ├── dialogs/
│   │   │   └── SettingsDialog.h/cpp    # 设置对话框
│   │   └── navigation/
│   │       └── NavigationManager.h/cpp
│   │
│   ├── application/                     # 应用层
│   │   ├── services/
│   │   │   ├── DecisionService.h/cpp
│   │   │   ├── HistoryService.h/cpp
│   │   │   └── PreferenceService.h/cpp
│   │   └── ports/
│   │       ├── IDecisionService.h
│   │       └── IHistoryService.h
│   │
│   ├── domain/                          # 领域层
│   │   ├── models/
│   │   │   ├── Poi.h
│   │   │   ├── Location.h
│   │   │   ├── Filter.h
│   │   │   ├── DecisionPool.h
│   │   │   └── HistoryRecord.h
│   │   ├── engine/
│   │   │   ├── LotteryEngine.h/cpp
│   │   │   └── FilterEngine.h/cpp
│   │   └── repository/
│   │       └── IRepository.h           # 模板接口
│   │
│   ├── infrastructure/                  # 基础设施层
│   │   ├── http/
│   │   │   ├── HttpClient.h/cpp        # HTTP 客户端
│   │   │   └── ApiClient.h/cpp         # API 封装
│   │   ├── storage/
│   │   │   ├── SqliteManager.h/cpp     # SQLite 管理
│   │   │   └── CacheManager.h/cpp      # 缓存管理
│   │   ├── repository/
│   │   │   ├── HistoryRepository.h/cpp
│   │   │   └── PreferenceRepository.h/cpp
│   │   └── provider/
│   │       └── ProviderClient.h/cpp    # 调用 Node Provider
│   │
│   ├── common/                          # 公共模块
│   │   ├── utils/
│   │   │   ├── Logger.h
│   │   │   ├── ConfigManager.h
│   │   │   └── AppSettings.h
│   │   └── constants/
│   │       └── AppConstants.h
│   │
│   ├── resources/
│   │   ├── style.qss                   # 全局样式
│   │   ├── icons/                       # 图标资源
│   │   └── fonts/                       # 字体资源
│   │
│   ├── main.cpp
│   └── MainWindow.h/cpp
│
├── CMakeLists.txt
└── README.md
```

### ViewModel 设计

| ViewModel | 职责 | 核心属性 |
|-----------|------|----------|
| LotteryViewModel | 抽奖状态管理 | currentPoi, isSpinning, remainingCount, poolTotal |
| HistoryViewModel | 历史记录管理 | historyList, isLoading |
| PreferenceViewModel | 偏好设置管理 | preference, isDirty |
| FilterViewModel | 过滤条件管理 | distance, budget, category |

### 核心交互流程（从 UI 到 Data）

```
用户点击「开始抽奖」
    │
    ▼
LotteryPage 触发 ViewModel.draw()
    │
    ▼
LotteryViewModel 调用 DecisionService.draw()
    │
    ▼
DecisionService 通过 HttpClient 请求后端 API
    │
    ▼
收到响应，更新 ViewModel 状态
    │
    ▼
ViewModel 发射信号，UI 更新显示
```

### 快捷键设计

| 快捷键 | 功能 |
|--------|------|
| Space | 抽奖 / 换一家 |
| Ctrl+Shift+E | 全局热键唤起（系统级） |
| Esc | 关闭当前对话框 |
| Ctrl+H | 打开历史页面 |
| Ctrl+, | 打开设置 |
| Ctrl+Q | 退出应用 |

### 系统托盘设计

```
┌─────────────────────────────────────────┐
│  🍽️ 今天吃什么                         │
├─────────────────────────────────────────┤
│  🎯 开始抽奖                           │
│  📋 查看历史                           │
│  ⚙️ 设置                               │
│  ─────────────────                     │
│  ❌ 退出                                │
└─────────────────────────────────────────┘
```

### 桌面通知

| 场景 | 触发时机 |
|------|----------|
| 午餐提醒 | 每天 11:30（可配置） |
| 晚餐提醒 | 每天 17:30（可配置） |
| 抽奖结果 | 完成抽奖后（可开关） |

---

## 四、Vue 客户端设计

### 技术栈

| 组件 | 选型 |
|------|------|
| 框架 | Vue 3 (Composition API) |
| 构建工具 | Vite |
| 状态管理 | Pinia |
| UI 库 | Naive UI / 自定义组件 |
| 路由 | Vue Router 4 |
| HTTP | Axios |
| PWA | Vite PWA Plugin |

### 目录结构

```
eatdecider-vue/
├── src/
│   ├── pages/
│   │   ├── Home.vue
│   │   ├── Lottery.vue
│   │   ├── Map.vue
│   │   ├── History.vue
│   │   └── Settings.vue
│   ├── components/
│   │   ├── common/
│   │   │   ├── AppHeader.vue
│   │   │   ├── AppFooter.vue
│   │   │   └── LoadingSpinner.vue
│   │   ├── lottery/
│   │   │   ├── ResultCard.vue
│   │   │   ├── FilterPanel.vue
│   │   │   └── LotteryWheel.vue      # 转盘动画
│   │   └── history/
│   │       └── HistoryItem.vue
│   ├── stores/                        # Pinia Store
│   │   ├── lotteryStore.ts
│   │   ├── historyStore.ts
│   │   └── preferenceStore.ts
│   ├── services/
│   │   ├── DecisionService.ts
│   │   ├── HistoryService.ts
│   │   └── PreferenceService.ts
│   ├── api/
│   │   ├── client.ts                 # Axios 实例
│   │   └── endpoints.ts              # API 端点
│   ├── composables/                  # 组合式函数
│   │   ├── useLocation.ts
│   │   ├── useLottery.ts
│   │   └── useHistory.ts
│   ├── types/                        # TypeScript 类型
│   │   ├── domain.ts
│   │   └── dto.ts
│   ├── styles/
│   │   ├── global.scss
│   │   └── theme.ts
│   └── App.vue
├── public/
├── index.html
└── vite.config.ts
```

### Pinia Store 设计

| Store | 职责 |
|-------|------|
| lotteryStore | 抽奖状态、当前结果、决策池信息 |
| historyStore | 历史列表、反馈提交 |
| preferenceStore | 偏好设置、持久化到 LocalStorage |
| filterStore | 过滤器状态 |

### 响应式断点

| 断点 | 宽度 | 布局 |
|------|------|------|
| 手机 | < 768px | 单列，全屏卡片 |
| 平板 | 768px ~ 1024px | 双列布局 |
| 桌面 | > 1024px | 宽屏，侧边栏 |

---

## 五、微信小程序设计

### 技术栈

| 组件 | 选型 |
|------|------|
| 框架 | 原生小程序 |
| 状态管理 | 全局 App 状态 |
| UI | WeUI / 自定义 |
| 地图 | 腾讯地图 SDK |
| 云开发 | 可选，用于数据备份 |

### 页面结构

```
pages/
├── index/                             # 首页（核心）
│   ├── index.wxml
│   ├── index.wxss
│   ├── index.js
│   └── index.json
├── history/                           # 历史页
│   ├── history.wxml
│   ├── history.wxss
│   ├── history.js
│   └── history.json
└── settings/                          # 设置页
    ├── settings.wxml
    ├── settings.wxss
    ├── settings.js
    └── settings.json
```

### 极简设计：仅保留三个按钮

小程序只保留三个按钮：

| 按钮 | 功能 |
|------|------|
| **开始抽** | 开始抽奖 |
| **换一家** | 在决策池中重抽 |
| **导航** | 跳转到腾讯地图 |

**一分钟完成整个流程：** 打开 → 定位 → 点击开始抽 → 得到答案 → 导航。

### 分享设计

```
┌─────────────────────────────────────────┐
│  🎉 今天吃：重庆小面                    │
│  ★★★★☆  580m  ￥28/人                │
│                                         │
│  [ 来自 EatDecider 的推荐 ]             │
│  点击看看你吃什么？                      │
└─────────────────────────────────────────┘
```

---

## 六、UI 设计规范（统一设计系统）

### 色彩系统

| 角色 | 色值 | 说明 |
|------|------|------|
| Primary | #FF6B35 | 主色 - 代表抽奖、幸运 |
| Primary Dark | #E55A2B | 主色暗化 |
| Primary Light | #FF8A5C | 主色亮化 |
| Background | #0A0E17 | 暗色背景 |
| Surface | #1A1F2E | 卡片背景 |
| Text Primary | #FFFFFF | 主文字 |
| Text Secondary | rgba(255,255,255,0.7) | 次要文字 |
| Text Hint | rgba(255,255,255,0.4) | 提示文字 |
| Divider | rgba(255,255,255,0.08) | 分割线 |
| Success | #4CAF50 | 满意状态 |
| Warning | #FFC107 | 一般状态 |
| Danger | #F44336 | 不满意状态 |

### 字体系统

| 级别 | 字号 | 字重 | 用途 |
|------|------|------|------|
| H1 | 32px | Bold | 结果名称 |
| H2 | 24px | Bold | 页面标题 |
| H3 | 18px | Semibold | 卡片标题 |
| Body1 | 16px | Regular | 正文 |
| Body2 | 14px | Regular | 辅助信息 |
| Caption | 12px | Regular | 标签、小提示 |

### 间距系统

| Token | 值 | 用途 |
|-------|-----|------|
| Spacing XS | 4px | 图标与文字 |
| Spacing S | 8px | 元素内间距 |
| Spacing M | 16px | 元素间距 |
| Spacing L | 24px | 区块间距 |
| Spacing XL | 32px | 页面边距 |
| Spacing XXL | 48px | 大区块间距 |

### 圆角系统

| Token | 值 | 用途 |
|-------|-----|------|
| Radius S | 6px | 小按钮 |
| Radius M | 12px | 卡片 |
| Radius L | 16px | 大卡片 |
| Radius XL | 24px | 弹窗 |
| Radius Full | 9999px | 圆形按钮 |

### 阴影系统

| Token | 值 | 用途 |
|-------|-----|------|
| Shadow S | 0 2px 8px rgba(0,0,0,0.3) | 悬浮元素 |
| Shadow M | 0 4px 16px rgba(0,0,0,0.4) | 卡片 |
| Shadow L | 0 8px 32px rgba(0,0,0,0.5) | 弹窗 |
| Glow | 0 0 30px rgba(255,107,53,0.3) | 主按钮发光 |

### 组件状态

| 状态 | 表现 |
|------|------|
| Default | 正常显示 |
| Hover | 亮度变化 +5% |
| Pressed | 缩放 0.95 |
| Disabled | 透明度 0.4 |
| Loading | 旋转动画 |
| Spinning | 脉冲动画 |

---

## 七、网络层统一设计

### 三端网络层对比

| 层 | Qt | Vue | 小程序 |
|----|-----|-----|--------|
| HTTP 客户端 | QNetworkAccessManager | Axios | wx.request |
| 请求拦截 | 自定义 Interceptor | Axios Interceptor | 封装函数 |
| 响应处理 | QNetworkReply | Promise | Callback/Promise |
| 超时控制 | QTimer | Axios timeout | timeout 参数 |
| 重试机制 | RetryPolicy | Axios-retry | 手动实现 |

### 统一 API 调用流程

```
1. 构建请求参数
2. 添加公共 Header（TraceId, UserAgent）
3. 发送请求
4. 处理响应
   ├─ 成功 → 解析数据
   └─ 失败 → 错误处理（重试/降级/提示）
5. 更新状态
```

### 公共请求头

| Header | 值 | 说明 |
|--------|-----|------|
| Content-Type | application/json | 请求类型 |
| Accept | application/json | 响应类型 |
| X-Client | Qt/Vue/MiniProgram | 标识客户端类型 |
| X-TraceId | UUID | 链路追踪 ID |
| X-Client-Version | 版本号 | 客户端版本 |

---

## 八、SoulKit 基础库设计（Qt 专属）

### 定位

SoulKit 是所有 Qt 项目的基础设施层，与业务无关，跨项目复用。

### 模块结构

```
SoulKit/
├── core/                          # 核心模式
│   ├── Singleton.h               # 单例模板
│   ├── ServiceLocator.h          # 服务定位器
│   ├── Factory.h                 # 工厂模板
│   └── ObjectPool.h              # 对象池
│
├── network/                       # 网络
│   ├── HttpClient.h              # HTTP 客户端
│   ├── WebSocketClient.h
│   ├── RetryPolicy.h             # 重试策略
│   └── Interceptor.h             # 拦截器
│
├── storage/                       # 存储
│   ├── SqliteManager.h           # SQLite 管理
│   ├── JsonSerializer.h          # JSON 序列化
│   ├── SettingsManager.h         # 设置管理
│   └── CacheManager.h            # 缓存管理
│
├── async/                         # 异步
│   ├── ThreadPool.h
│   ├── Task.h
│   └── Future.h
│
├── event/                         # 事件
│   ├── EventBus.h
│   └── Observer.h
│
├── model/                         # 数据模型
│   ├── IRepository.h             # 仓库模板接口
│   ├── ISerializer.h
│   └── DTO.h
│
├── utils/                         # 工具
│   ├── Logger.h                  # spdlog 封装
│   ├── Timer.h
│   ├── UUID.h
│   └── Crypto.h
│
└── ui/                            # UI 辅助
    ├── ThemeManager.h
    ├── QSSLoader.h
    ├── IconProvider.h
    └── AnimationHelper.h
```

### 模板设计示例

**IRepository 模板：**

```cpp
template<typename T, typename ID>
class IRepository {
public:
    virtual std::vector<T> findAll() = 0;
    virtual std::optional<T> findById(ID id) = 0;
    virtual bool save(const T& entity) = 0;
    virtual bool remove(ID id) = 0;
    virtual ~IRepository() = default;
};
```

**HttpClient 模板：**

```cpp
template<typename Request, typename Response>
class HttpRequest {
public:
    HttpRequest(const QString& url, Request req);
    QFuture<Response> send();
    void setRetryPolicy(const RetryPolicy& policy);
    void setInterceptor(std::shared_ptr<Interceptor> interceptor);
};
```

---

## 九、状态管理统一设计

### 状态分层

| 层级 | Qt | Vue | 小程序 |
|------|-----|-----|--------|
| 全局状态 | ServiceLocator / Singleton | Pinia Store | App.globalData |
| 页面状态 | ViewModel 属性 | 组件局部状态 | Page.data |
| 临时状态 | 函数局部变量 | ref/reactive | 函数局部变量 |

### 状态同步流程

```
用户操作 → 更新 ViewModel/Store → 调用 Service → 
API 请求 → 响应回来 → 更新 ViewModel/Store → UI 刷新
```

---

## 十、打包与分发

### Qt 打包

| 平台 | 打包方式 |
|------|----------|
| Windows | Inno Setup / Qt Installer Framework |
| macOS | .app bundle + DMG |
| Linux | AppImage / .deb |

### Vue PWA 打包

```
npm run build
    ↓
dist/ 目录
    ↓
部署到 Nginx / Vercel / Netlify
```

### 微信小程序打包

```
微信开发者工具
    ↓
上传代码
    ↓
提交审核
    ↓
发布上线
```

---

## 十一、三端功能对照表

| 功能 | Qt | Vue | 小程序 |
|------|-----|-----|--------|
| 自动定位 | ✅ | ✅ | ✅ |
| 距离过滤 | ✅ | ✅ | ✅ |
| 预算过滤 | ✅ | ✅ | ✅ |
| 菜系过滤 | ✅ | ✅ | ✅ |
| 抽奖动画 | ✅ | ✅ | ✅ |
| 换一家 | ✅ | ✅ | ✅ |
| 决策池状态 | ✅ | ✅ | ✅ |
| 历史记录 | ✅ | ✅ | ✅ |
| 反馈 | ✅ | ✅ | ✅ |
| 偏好设置 | ✅ | ✅ | ✅ |
| 深色主题 | ✅ | ✅ | ✅ |
| 导航跳转 | ✅ | ✅ | ✅ |
| 系统托盘 | ✅ | ❌ | ❌ |
| 全局快捷键 | ✅ | ❌ | ❌ |
| 桌面通知 | ✅ | ❌ | ❌ |
| PWA 离线 | ❌ | ✅ | ❌ |
| 社交分享 | ❌ | ✅ | ✅ |
| 微信登录 | ❌ | ❌ | ✅ |

---

*本客户端设计文档为 EatDecider 客户端开发的实现基线，所有客户端开发必须以此为依据。*
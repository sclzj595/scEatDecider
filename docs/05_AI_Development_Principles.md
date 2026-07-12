# EatDecider AI 最高开发原则和底线文档

文档版本：V1.0  
最后更新：2026-07-12  
状态：✅ 原则定稿  
依赖文档：01_Product_PRD.md | 02_System_Architecture.md | 03_Backend_Design.md | 04_Client_Design.md

---

## 前言

本文档定义了 AI 在开发 EatDecider 项目时必须遵守的最高原则和底线规则。这些原则具有**强制约束力**，任何代码生成或修改都必须遵守。

---

## 最高开发原则（优先级从高到低）

### 第一原则：架构优先

任何代码修改都**不得破坏既有五层架构**。

```
┌─────────────────────────────────────────────────────────────────┐
│                      PRESENTATION LAYER                        │
│                   Qt / Vue / MiniProgram                       │
│                  只负责 UI 渲染和用户交互                       │
└─────────────────────────────────────────────────────────────────┘
                                │
                                ▼
┌─────────────────────────────────────────────────────────────────┐
│                     APPLICATION LAYER                          │
│               DecisionService / HistoryService                  │
│                业务流程编排，协调 Domain 层                     │
└─────────────────────────────────────────────────────────────────┘
                                │
                                ▼
┌─────────────────────────────────────────────────────────────────┐
│                       DOMAIN LAYER                             │
│              纯业务逻辑，零外部依赖                             │
│   DecisionPool / LotteryEngine / FilterEngine / Session        │
└─────────────────────────────────────────────────────────────────┘
                                │
                                ▼
┌─────────────────────────────────────────────────────────────────┐
│                    INFRASTRUCTURE LAYER                        │
│        MySQL / Redis / HTTP Client / Cache / Repository        │
│                   所有技术细节都在这里                          │
└─────────────────────────────────────────────────────────────────┘
                                │
                                ▼
┌─────────────────────────────────────────────────────────────────┐
│                      PROVIDER LAYER                            │
│                  Node Provider (数据适配)                      │
└─────────────────────────────────────────────────────────────────┘
```

**各层禁止事项（强制执行）：**

| 层级 | 允许事项 | 禁止事项 |
|------|----------|----------|
| **Presentation** | UI 渲染、用户交互、动画 | ❌ 不能写业务逻辑 |
| **Application** | 业务流程编排、事务管理 | ❌ 不能有 UI 依赖 |
| **Domain** | 核心决策逻辑、领域模型 | ❌ 不能有 HTTP / SQL / Qt / Vue |
| **Infrastructure** | 数据库、缓存、HTTP、Repository | ❌ 不能有业务逻辑 |
| **Provider** | 数据适配、格式转换 | ❌ 不能存储业务数据 |

**架构破坏判定标准：**

- 如果某种实现方式虽然能完成需求，但会降低模块化、增加耦合或影响后续维护，则**禁止采用**
- 如果需要跨越层边界访问数据，必须通过**端口（Port）和适配器（Adapter）模式**，禁止直接依赖
- 任何涉及架构调整的改动，必须先分析现有实现、说明改动理由、评估影响范围，并提供兼容方案后再实施

---

### 第二原则：组件优先

所有 UI 必须优先复用已有组件。

**组件复用规则：**

- 如果一个组件未来会出现**两次及以上**，必须抽象为公共组件
- **严禁在多个页面复制相同 UI 代码**
- 组件必须遵循**单一职责**和**可组合性**原则

**已有组件清单（必须优先复用）：**

| 平台 | 公共组件 | 用途 |
|------|----------|------|
| **Qt** | ResultCard | 结果卡片展示 |
| **Qt** | FilterPanel | 过滤条件面板 |
| **Qt** | NavigationBar | 导航栏 |
| **Vue** | AppHeader | 页面头部 |
| **Vue** | AppFooter | 页面底部 |
| **Vue** | LoadingSpinner | 加载动画 |
| **Vue** | ResultCard | 结果卡片 |
| **Vue** | FilterPanel | 过滤面板 |
| **Vue** | LotteryWheel | 转盘动画 |
| **Vue** | HistoryItem | 历史记录项 |

**组件命名规范：**

- 组件名使用 PascalCase（大驼峰）
- 公共组件必须放在 `components/common/` 目录
- 业务组件必须放在 `components/{业务模块}/` 目录

---

### 第三原则：职责单一（Single Responsibility Principle）

每个类只负责一件事情。

**领域层类职责表：**

| 类名 | 职责 | 禁止职责 |
|------|------|----------|
| **Poi** | 门店信息值对象 | ❌ 业务逻辑、持久化 |
| **Location** | 经纬度坐标值对象 | ❌ 业务逻辑 |
| **Filter** | 过滤条件值对象 | ❌ 过滤执行逻辑 |
| **DecisionPool** | 决策池/抽签箱管理、抽取逻辑 | ❌ UI、持久化 |
| **DecisionSession** | 会话生命周期管理 | ❌ 决策逻辑 |
| **Preference** | 用户偏好管理 | ❌ UI、网络请求 |
| **HistoryRecord** | 历史记录实体 | ❌ 业务逻辑 |
| **LotteryEngine** | 抽奖算法实现（纯随机） | ❌ UI、数据访问 |
| **FilterEngine** | 过滤策略执行 | ❌ UI、数据访问 |
| **WeightEngine** | 权重计算（V2） | ❌ UI、数据访问 |

**表现层类职责表（Qt）：**

| 类名 | 职责 | 禁止职责 |
|------|------|----------|
| **HomePage** | 首页布局和交互 | ❌ 业务逻辑 |
| **LotteryPage** | 抽奖页布局和动画 | ❌ 业务逻辑 |
| **HistoryPage** | 历史页布局 | ❌ 业务逻辑 |
| **ResultCard** | 结果卡片展示 | ❌ 数据请求 |
| **FilterPanel** | 过滤条件 UI | ❌ 过滤逻辑 |
| **SettingsDialog** | 设置对话框 | ❌ 业务逻辑 |

**ViewModel 职责表（Qt）：**

| 类名 | 职责 | 禁止职责 |
|------|------|----------|
| **LotteryViewModel** | 抽奖状态管理、命令协调 | ❌ 业务逻辑实现 |
| **HistoryViewModel** | 历史记录状态管理 | ❌ 数据访问 |
| **PreferenceViewModel** | 偏好设置状态管理 | ❌ 持久化 |
| **FilterViewModel** | 过滤条件状态管理 | ❌ 过滤执行 |

**服务层职责表：**

| 类名 | 职责 | 禁止职责 |
|------|------|----------|
| **DecisionService** | 决策流程编排 | ❌ UI、数据访问实现 |
| **HistoryService** | 历史记录流程编排 | ❌ UI、数据访问实现 |
| **PreferenceService** | 偏好管理流程编排 | ❌ UI、数据访问实现 |

**严禁事项：**

- 一个类**同时承担** UI、业务、网络等多种职责
- **God Object**（上帝对象）—— 包含多种不相关职责的巨型类
- **Service Locator 滥用** —— 在领域层使用服务定位器获取基础设施

---

### 第四原则：统一设计语言

整个客户端必须保持一致。

**设计语言统一清单：**

#### 颜色系统

| Token | 值 | 用途 |
|-------|-----|------|
| Primary | #FF6B35 | 主色 - 抽奖、幸运 |
| PrimaryDark | #E55A2B | 主色暗化 |
| PrimaryLight | #FF8A5C | 主色亮化 |
| Background | #0A0E17 | 暗色背景 |
| Surface | #1A1F2E | 卡片背景 |
| TextPrimary | #FFFFFF | 主文字 |
| TextSecondary | rgba(255,255,255,0.7) | 次要文字 |
| TextHint | rgba(255,255,255,0.4) | 提示文字 |
| Divider | rgba(255,255,255,0.08) | 分割线 |
| Success | #4CAF50 | 满意状态 |
| Warning | #FFC107 | 一般状态 |
| Danger | #F44336 | 不满意状态 |

#### 字体系统

| 级别 | 字号 | 字重 | 用途 |
|------|------|------|------|
| H1 | 32px | Bold | 结果名称 |
| H2 | 24px | Bold | 页面标题 |
| H3 | 18px | Semibold | 卡片标题 |
| Body1 | 16px | Regular | 正文 |
| Body2 | 14px | Regular | 辅助信息 |
| Caption | 12px | Regular | 标签、小提示 |

#### 间距系统

| Token | 值 | 用途 |
|-------|-----|------|
| SpacingXS | 4px | 图标与文字 |
| SpacingS | 8px | 元素内间距 |
| SpacingM | 16px | 元素间距 |
| SpacingL | 24px | 区块间距 |
| SpacingXL | 32px | 页面边距 |
| SpacingXXL | 48px | 大区块间距 |

#### 圆角系统

| Token | 值 | 用途 |
|-------|-----|------|
| RadiusS | 6px | 小按钮 |
| RadiusM | 12px | 卡片 |
| RadiusL | 16px | 大卡片 |
| RadiusXL | 24px | 弹窗 |
| RadiusFull | 9999px | 圆形按钮 |

#### 阴影系统

| Token | 值 | 用途 |
|-------|-----|------|
| ShadowS | 0 2px 8px rgba(0,0,0,0.3) | 悬浮元素 |
| ShadowM | 0 4px 16px rgba(0,0,0,0.4) | 卡片 |
| ShadowL | 0 8px 32px rgba(0,0,0,0.5) | 弹窗 |
| Glow | 0 0 30px rgba(255,107,53,0.3) | 主按钮发光 |

#### 组件状态

| 状态 | 表现 |
|------|------|
| Default | 正常显示 |
| Hover | 亮度变化 +5% |
| Pressed | 缩放 0.95 |
| Disabled | 透明度 0.4 |
| Loading | 旋转动画 |
| Spinning | 脉冲动画 |

**禁止事项：**

- **禁止**某个页面使用独立设计风格
- **禁止**硬编码颜色、字体大小、间距值
- **禁止**自定义未在设计系统中定义的动效

---

### 第五原则：最小改动原则（Minimal Change Principle）

任何修改都必须遵循"最小改动原则"：

1. 在满足需求的前提下，**优先复用现有架构和组件**
2. **禁止**因局部功能开发而大规模重构
3. **禁止**随意移动文件
4. **禁止**修改公共接口
5. **禁止**引入新的设计模式

**架构调整审批流程：**

```
提出架构调整需求
    │
    ▼
分析现有实现
    │
    ▼
说明改动理由
    │
    ▼
评估影响范围
    │
    ▼
提供兼容方案
    │
    ▼
审批通过后实施
```

---

### 第六原则：决策池模式规则

**核心规则：**

1. **换一家不重新请求网络**：用户点击"换一家"时，必须在同一个 DecisionPool 中继续抽取，禁止重新调用 Provider API
2. **抽中即移除**：每次抽取后，必须从候选池中移除该 POI，避免连续重复
3. **耗尽提示**：当候选池为空时，必须提示用户"重新刷新附近餐厅"，而不是报错或崩溃
4. **不叫 AI，叫智能过滤**：算法描述必须使用"智能过滤 + 随机"，禁止使用"AI推荐"等术语

**决策池生命周期：**

```
创建 DecisionPool（网络请求）
    │
    ▼
draw() → 返回 POI → 从 candidates 移除 → 加入 removedIds
    │
    ▼
draw() → 返回 POI → 从 candidates 移除 → 加入 removedIds
    │
    ▼
candidates.isEmpty() → 提示"重新刷新附近餐厅"
```

---

## C++ 开发规范（强制）

### 模板接口设计

所有仓储接口必须使用模板定义：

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

**使用规范：**

- **必须**使用 `std::optional` 处理可能不存在的返回值
- **必须**声明虚析构函数为 `default`
- **必须**使用 `= 0` 定义纯虚函数
- **禁止**在接口中包含任何实现代码

### HTTP 客户端模板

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

**使用规范：**

- **必须**使用 `QFuture` 实现异步操作
- **必须**支持重试策略和拦截器
- **禁止**在模板中包含业务逻辑

### Provider 模式接口

```cpp
class IPoiProvider {
public:
    virtual std::vector<Poi> search(const Location& loc, const Filter& filter) = 0;
    virtual ~IPoiProvider() = default;
};
```

**使用规范：**

- **必须**使用纯虚函数定义接口
- **必须**通过 `ProviderFactory` 创建实例
- **禁止**在接口实现中存储业务状态

### Factory 模式

```cpp
class ProviderFactory {
public:
    enum Type { Meituan, Amap, Mock };
    
    static std::unique_ptr<IPoiProvider> create(Type type) {
        switch(type) {
            case Meituan: return std::make_unique<MeituanProvider>();
            case Mock: return std::make_unique<MockProvider>();
            default: throw std::runtime_error("Unknown provider");
        }
    }
};
```

**使用规范：**

- **必须**使用 `std::unique_ptr` 管理对象生命周期
- **必须**在枚举中定义所有支持的类型
- **禁止**在 Factory 中包含业务逻辑

### 严格模块化规则

**模块划分标准：**

| 模块 | 职责边界 | 禁止事项 |
|------|----------|----------|
| **presentation** | UI 层，仅包含 Widget/Page/ViewModel | ❌ 业务逻辑、数据访问 |
| **application** | 应用层，Service 和 Port 定义 | ❌ UI、基础设施实现 |
| **domain** | 领域层，纯业务逻辑 | ❌ Qt、SQL、HTTP、UI |
| **infrastructure** | 基础设施层，技术实现 | ❌ 业务逻辑 |
| **common** | 公共工具，与业务无关 | ❌ 业务相关代码 |
| **resources** | 资源文件 | ❌ 代码逻辑 |

**文件命名规范：**

- 头文件：`.h`（接口定义）
- 源文件：`.cpp`（实现）
- 模板：`.h`（模板定义必须在头文件）
- 资源：`.qss`、`.json`、`.png`

**命名空间规范：**

```cpp
namespace eatdecider::presentation { /* UI 层 */ }
namespace eatdecider::application { /* 应用层 */ }
namespace eatdecider::domain { /* 领域层 */ }
namespace eatdecider::infrastructure { /* 基础设施层 */ }
namespace eatdecider::common { /* 公共模块 */ }
namespace soulkit::core { /* SoulKit 核心 */ }
namespace soulkit::network { /* SoulKit 网络 */ }
namespace soulkit::storage { /* SoulKit 存储 */ }
```

### 禁止事项（C++ 专项）

- **禁止** God Object — 任何类超过 500 行必须拆分
- **禁止** 使用 `using namespace` 在头文件中
- **禁止** 使用原始指针，必须使用智能指针（`std::unique_ptr` / `std::shared_ptr`）
- **禁止** 在构造函数中调用虚函数
- **禁止** 在析构函数中抛出异常
- **禁止** 直接访问其他模块的私有成员
- **禁止** 跨模块直接依赖，必须通过接口

---

## 接口明确规范

### API 接口规范

所有 API 必须遵循统一格式：

**请求规范：**

```
POST /api/v1/session
Content-Type: application/json
X-Client: Qt/Vue/MiniProgram
X-TraceId: {UUID}
X-Client-Version: {版本号}
```

**响应规范：**

```json
{
    "code": 0,
    "message": "success",
    "timestamp": 1700000000000,
    "data": {}
}
```

**错误码规范：**

| Code | 含义 |
|------|------|
| 0 | 成功 |
| 1001 | 参数错误 |
| 1002 | 资源不存在 |
| 1003 | 决策池已空 |
| 2001 | Provider 不可用 |
| 2002 | 定位失败 |
| 5000 | 系统内部错误 |

**API 列表（强制实现）：**

| Method | Endpoint | 说明 |
|--------|----------|------|
| POST | /api/v1/session | 创建决策会话 |
| GET | /api/v1/session/{id}/pool | 获取决策池状态 |
| POST | /api/v1/session/{id}/draw | 抽奖 |
| POST | /api/v1/session/{id}/redraw | 换一家 |
| POST | /api/v1/session/{id}/finish | 结束会话 |
| DELETE | /api/v1/session/{id} | 取消会话 |
| GET | /api/v1/history | 获取历史记录 |
| POST | /api/v1/history/feedback | 提交反馈 |
| GET | /api/v1/preference | 获取用户偏好 |
| PUT | /api/v1/preference | 更新用户偏好 |

### 领域接口规范

**聚合根必须提供的方法：**

| 聚合根 | 必须方法 |
|--------|----------|
| DecisionPool | draw(), isEmpty(), getRemainingCount() |
| DecisionSession | start(), finish(poi), recordRedraw(), cancel() |
| Preference | adjustWeight(category, delta), getWeight(category), createDefault() |

---

## 底线规则（不可逾越）

### 红线 1：领域层纯洁性

**领域层（domain）必须零外部依赖：**

- ❌ 不能引用 Qt 头文件
- ❌ 不能引用 SQL 相关代码
- ❌ 不能引用 HTTP 相关代码
- ❌ 不能引用 UI 框架
- ❌ 不能有日志输出（仅允许领域异常）

**允许依赖：**

- ✅ STL（标准模板库）
- ✅ 领域层内部其他类
- ✅ 领域层异常类

### 红线 2：表现层无业务

**表现层（presentation）不能包含任何业务逻辑：**

- ❌ 不能直接调用数据库
- ❌ 不能直接实现过滤逻辑
- ❌ 不能直接实现抽奖算法
- ❌ 不能直接访问 Provider

**允许操作：**

- ✅ 调用 ViewModel
- ✅ 响应式绑定
- ✅ 动画效果
- ✅ 用户交互

### 红线 3：禁止复制粘贴

**任何重复代码必须提取为公共组件/函数：**

- ❌ 禁止在多个页面复制相同 UI 代码
- ❌ 禁止在多个 Service 复制相同业务逻辑
- ❌ 禁止在多个 Engine 复制相同算法

**正确做法：**

- ✅ UI 代码 → 提取公共组件
- ✅ 业务逻辑 → 提取领域服务
- ✅ 算法 → 提取工具函数

### 红线 4：单一入口原则

**所有外部交互必须通过统一入口：**

- ✅ UI → ViewModel → Service → API
- ❌ UI → 直接 API
- ❌ UI → 直接数据库

### 红线 5：严格类型安全

**所有接口必须使用强类型：**

- ✅ 使用 `std::optional<T>` 处理可选值
- ✅ 使用枚举替代魔法数字
- ✅ 使用值对象封装复杂类型
- ❌ 禁止使用 `void*`
- ❌ 禁止使用 `QVariant` 传递业务数据
- ❌ 禁止使用字符串拼接 SQL

---

## 验证清单

在提交任何代码之前，必须通过以下验证：

### 架构验证

- [ ] 是否跨越了层边界？
- [ ] 是否保持了领域层纯洁性？
- [ ] 是否通过端口/适配器访问外部依赖？

### 职责验证

- [ ] 每个类是否只负责一件事情？
- [ ] 是否存在 God Object？
- [ ] 是否有类同时承担 UI、业务、网络职责？

### 组件验证

- [ ] 是否复用了已有组件？
- [ ] 是否有重复代码需要提取？
- [ ] 组件是否遵循单一职责？

### 设计验证

- [ ] 是否使用了设计系统中的颜色/字体/间距？
- [ ] 是否有硬编码的样式值？
- [ ] 是否保持了统一的设计语言？

### C++ 规范验证

- [ ] 是否使用了模板接口？
- [ ] 是否使用了纯虚函数？
- [ ] 是否使用了智能指针？
- [ ] 是否使用了命名空间？
- [ ] 是否有文件超过 500 行？

---

## 违反原则的处理

1. **警告级别**：违反设计语言规范 → 必须修复
2. **严重级别**：违反职责单一原则 → 必须重构
3. **致命级别**：违反架构优先原则 → 立即停止开发，重新设计

---

## 版本控制

| 版本 | 日期 | 修改内容 | 作者 |
|------|------|----------|------|
| V1.0 | 2026-07-12 | 初始版本 | AI Architect |

---

*本原则文档与 01_Product_PRD.md、02_System_Architecture.md、03_Backend_Design.md、03_Client_Design.md 保持一致，任何冲突以本原则文档为准。*
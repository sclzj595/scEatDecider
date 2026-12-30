# EatDecider 后端详细设计文档

文档版本：V1.0  
最后更新：2026-07-12  
状态：✅ 设计定稿  
依赖文档：01_Product_PRD.md | 02_System_Architecture.md

---

## 一、后端整体定位

EatDecider Backend 是一个轻量级决策引擎服务，遵循 **DDD + Clean Architecture** 设计。

### 核心职责

| 职责 | 说明 |
|------|------|
| 🧠 决策引擎实现 | DecisionPool、LotteryEngine、FilterEngine |
| 🗄️ 数据持久化 | Session、History、Preference |
| 🔌 Provider 适配 | 调用 Node Provider 获取 POI 数据 |
| 📊 业务统计 | 历史记录、反馈收集 |
| ⚙️ 配置管理 | 用户偏好存储 |

### 非职责

| 不做 | 原因 |
|------|------|
| ❌ 原始数据采集 | 由 Node Provider 负责 |
| ❌ UI 渲染 | 由客户端负责 |
| ❌ 推荐算法（V1） | 决策靠随机，不是推荐 |
| ❌ 用户登录（V1） | 本地偏好优先，未来扩展 |

---

## 二、技术栈清单

| 组件 | 技术选型 | 版本 | 说明 |
|------|----------|------|------|
| 语言 | Java | 1.8 / 17 | 长期支持版本 |
| 框架 | Spring Boot | 2.7.6 | 最新稳定版 |
| ORM | Spring Data JPA | - | 简化数据库操作 |
| 数据库 | MySQL | 8.0 | 主存储 |
| 缓存 | Redis | 5.0.14.1 | 二级缓存 |
| 连接池 | HikariCP | - | 默认连接池 |
| HTTP 客户端 | RestTemplate / WebClient | - | 调用 Node Provider |
| JSON | Jackson | - | 序列化/反序列化 |
| 日志 | Logback + SLF4J | - | 统一日志 |
| 测试 | JUnit 5 + Mockito | - | 单元测试 |
| 构建 | Maven | 3.9+ | 项目管理 |

---

## 三、包结构设计

```
com.eatdecider/
│
├── EatDeciderApplication.java
│
├── interfaces/                          # 接口层
│   ├── controller/
│   │   ├── DecisionController.java
│   │   ├── HistoryController.java
│   │   └── PreferenceController.java
│   ├── dto/
│   │   ├── request/
│   │   └── response/
│   └── assembler/
│
├── application/                         # 应用层
│   ├── service/
│   │   ├── DecisionService.java
│   │   ├── HistoryService.java
│   │   └── PreferenceService.java
│   ├── port/
│   │   ├── inbound/                    # 入站端口
│   │   └── outbound/                   # 出站端口
│   └── event/
│
├── domain/                              # 领域层（核心）
│   ├── model/
│   │   ├── Poi.java
│   │   ├── Location.java
│   │   ├── Filter.java
│   │   ├── DecisionPool.java           # 聚合根
│   │   ├── DecisionSession.java        # 聚合根
│   │   ├── Preference.java             # 聚合根
│   │   └── HistoryRecord.java
│   ├── engine/
│   │   ├── LotteryEngine.java
│   │   ├── FilterEngine.java
│   │   └── WeightEngine.java
│   ├── exception/
│   └── factory/
│
├── infrastructure/                      # 基础设施层
│   ├── config/
│   ├── repository/
│   │   ├── jpa/
│   │   └── impl/
│   ├── client/
│   │   └── ProviderClient.java
│   ├── cache/
│   └── interceptor/
│
└── common/                              # 公共模块
    ├── response/
    ├── util/
    └── constant/
```

---

## 四、领域模型设计

### 核心领域对象

| 领域对象 | 类型 | 说明 |
|----------|------|------|
| Poi | 值对象 | 门店信息，来自 Provider |
| Location | 值对象 | 经纬度坐标 |
| Filter | 值对象 | 过滤条件组合 |
| DecisionPool | 聚合根 | 决策池/抽签箱，核心决策容器，换一家时不重新请求网络 |
| DecisionSession | 聚合根 | 一次完整的决策过程 |
| Preference | 聚合根 | 用户偏好设置 |
| HistoryRecord | 实体 | 历史决策记录 |
| Feedback | 枚举 | 满意/一般/不满意 |

### 领域关系图

```
DecisionSession (1) ──── (1) DecisionPool
       │
       │ (1)
       ▼
   Filter
       │
       │ (1)
       ▼
   Location
       │
       │ (1..*)
       ▼
     Poi
```

### 核心行为

**DecisionPool：**

- draw() - 从候选池中随机抽取一家
- isEmpty() - 判断候选池是否为空
- getRemainingCount() - 获取剩余候选数量

**DecisionSession：**

- start() - 开始一次决策会话
- finish(poi) - 结束会话，记录最终选择
- recordRedraw() - 记录一次重抽
- cancel() - 取消会话

**Preference：**

- adjustWeight(category, delta) - 调整菜系权重
- getWeight(category) - 获取菜系权重
- createDefault() - 创建默认偏好

---

## 五、决策引擎设计

### 核心算法：智能过滤 + 随机

**注意：不叫"AI"，叫"智能过滤"。**

V1 算法非常简单：

```
当前位置
    ↓
获取附近餐厅（Provider）
    ↓
智能过滤：营业中、距离、预算、菜系
    ↓
随机（Random()）← 真正决定的最后一步
    ↓
结果
```

**不是评分最高，不是离得最近，而是符合条件以后随机。**

因为软件定位就是**决策**，不是推荐。

### FilterEngine（过滤引擎）

采用策略模式，每个过滤维度独立实现：

| 策略 | 职责 |
|------|------|
| DistanceStrategy | 距离过滤 |
| BudgetStrategy | 预算过滤 |
| CuisineStrategy | 菜系过滤 |
| BusinessStrategy | 营业状态过滤 |

**工作流程：**

```
原始 POI 列表
    │
    ▼ DistanceStrategy
    │
    ▼ BudgetStrategy
    │
    ▼ CuisineStrategy
    │
    ▼ BusinessStrategy
    │
    ▼ 过滤后的 POI 列表 → 放入 DecisionPool
```

### LotteryEngine（抽奖引擎）

职责单一：从 DecisionPool 中抽取一个 POI。

- 纯随机抽取（Random）
- **V1 不使用加权随机**

### WeightEngine（权重引擎）— V2 范围

权重引擎移至 V2 范围，V1 不实现。

**V2 权重来源：**

| 来源 | 影响 |
|------|------|
| 偏好菜系权重 | +0% ~ +100% |
| 历史满意 | +20% |
| 历史不满意 | -20% |

---

## 六、API 设计

### 统一响应格式

```json
{
    "code": 0,
    "message": "success",
    "timestamp": 1700000000000,
    "data": {}
}
```

### 错误码规范

| Code | 含义 |
|------|------|
| 0 | 成功 |
| 1001 | 参数错误 |
| 1002 | 资源不存在 |
| 1003 | 决策池已空 |
| 2001 | Provider 不可用 |
| 2002 | 定位失败 |
| 5000 | 系统内部错误 |

### 接口列表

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

---

## 七、数据库设计

### 表结构概览

| 表名 | 说明 |
|------|------|
| session | 决策会话记录 |
| history | 历史决策记录 |
| preference | 用户偏好设置 |

### Session 表

| 字段 | 类型 | 说明 |
|------|------|------|
| id | BIGINT | 主键 |
| session_id | VARCHAR(32) | 会话ID（唯一） |
| location_lat | DECIMAL(10,7) | 纬度 |
| location_lng | DECIMAL(10,7) | 经度 |
| filter_json | JSON | 过滤条件 |
| start_time | DATETIME | 开始时间 |
| end_time | DATETIME | 结束时间 |
| draw_count | INT | 抽奖次数 |
| final_poi_id | VARCHAR(32) | 最终选择 |
| status | TINYINT | 1:ACTIVE / 2:FINISHED / 3:CANCELLED |

### History 表

| 字段 | 类型 | 说明 |
|------|------|------|
| id | BIGINT | 主键 |
| session_id | VARCHAR(32) | 会话ID |
| poi_id | VARCHAR(32) | POI ID |
| poi_name | VARCHAR(100) | POI 名称 |
| poi_category | VARCHAR(50) | 菜系 |
| choose_time | DATETIME | 选择时间 |
| feedback | TINYINT | 1:满意 / 2:一般 / 3:不满意 |

### Preference 表

| 字段 | 类型 | 说明 |
|------|------|------|
| user_id | VARCHAR(32) | 用户ID（主键） |
| default_distance | INT | 默认距离（米） |
| default_budget | INT | 默认预算 |
| default_category | VARCHAR(50) | 默认菜系 |
| weight_map | JSON | 菜系权重 |
| theme | VARCHAR(10) | 主题 |
| enable_notification | BOOLEAN | 通知开关 |

---

## 八、缓存设计

### 缓存层级

```
L1: Caffeine（进程内缓存）
    - TTL: 10 分钟
    - 适合: 频繁访问的配置数据

L2: Redis（分布式缓存）
    - TTL: 1 小时
    - 适合: POI 数据、Session

L3: Node Provider
    - 实际数据源
```

### 缓存 Key 设计

| Key 模式 | TTL | 说明 |
|----------|-----|------|
| poi:{lat}:{lng}:{dist}:{cat} | 1h | POI 数据 |
| pool:{sessionId} | 30min | 决策池 |
| session:{sessionId} | 1h | 会话信息 |
| pref:{userId} | 7d | 用户偏好 |

### 缓存更新策略

- **Cache-Aside**: 先查缓存，未命中则查数据库/Provider
- **Write-Through**: 更新时同步更新缓存
- **TTL 自动过期**: 防止数据陈旧

---

## 九、Provider Client 设计

### 职责

调用 Node Provider 的 HTTP 接口，获取原始 POI 数据。

### 容错机制

| 机制 | 说明 |
|------|------|
| 超时控制 | 连接超时 3s，读取超时 5s |
| 重试策略 | 失败后重试 3 次，间隔 1s |
| 降级处理 | Provider 不可用时返回空列表 |
| 熔断 | 连续失败 5 次后熔断 30s |

### 超时与重试配置

| 参数 | 值 |
|------|-----|
| 连接超时 | 3000ms |
| 读取超时 | 5000ms |
| 重试次数 | 3 |
| 重试间隔 | 1000ms（指数退避） |
| 熔断阈值 | 5 次失败 |
| 熔断恢复 | 30s |

---

## 十、日志与监控

### TraceId 链路追踪

```
Client Request
    │
    ▼
[TraceId: abc-123] Spring Boot Controller
    │
    ▼
[TraceId: abc-123] Application Service
    │
    ▼
[TraceId: abc-123] Domain Engine
    │
    ▼
[TraceId: abc-123] Provider HTTP Request
    │
    ▼
[TraceId: abc-123] Response
```

### 日志级别规范

| 级别 | 场景 |
|------|------|
| ERROR | 系统异常、Provider 不可用 |
| WARN | 降级处理、重试触发 |
| INFO | 会话创建、抽奖记录 |
| DEBUG | API 请求/响应详情 |
| TRACE | 数据库 SQL 日志 |

### 关键监控指标

| 指标 | 说明 |
|------|------|
| session_created_total | 会话创建总数 |
| draw_total | 抽奖总次数 |
| draw_duration_seconds | 每次决策耗时 |
| pool_empty_total | 决策池为空次数 |
| provider_request_total | Provider 请求总数 |
| provider_failure_total | Provider 失败总数 |
| history_feedback_distribution | 反馈分布 |

---

## 十一、安全性设计

### API 安全

| 措施 | 说明 |
|------|------|
| CORS | 配置允许的域名列表 |
| Rate Limit | 每个 IP 每分钟 60 次请求 |
| 请求签名 | 可选，未来扩展 |
| HTTPS | 生产环境强制 |

### 数据安全

| 措施 | 说明 |
|------|------|
| SQL 注入防护 | 使用 JPA 参数化查询 |
| JSON 注入防护 | 输入校验 |
| 敏感数据 | 位置信息不持久化到日志 |
| 数据脱敏 | 日志中 POI 名称部分隐藏 |

---

## 十二、部署与运维

### 配置文件分层

```
application.yml          # 通用配置
application-dev.yml      # 开发环境
application-test.yml     # 测试环境
application-prod.yml     # 生产环境
```

### 环境变量

| 变量 | 说明 | 默认值 |
|------|------|--------|
| SPRING_PROFILES_ACTIVE | 运行环境 | dev |
| DB_HOST | MySQL 地址 | localhost |
| DB_PORT | MySQL 端口 | 3306 |
| REDIS_HOST | Redis 地址 | localhost |
| PROVIDER_URL | Node Provider 地址 | http://localhost:3000 |
| LOG_LEVEL | 日志级别 | INFO |

### 健康检查端点

| 端点 | 说明 |
|------|------|
| /actuator/health | 整体健康状态 |
| /actuator/health/db | 数据库连接状态 |
| /actuator/health/redis | Redis 连接状态 |
| /actuator/health/provider | Provider 可用性 |

---

## 十三、未来扩展点

| 扩展方向 | 改动范围 | 说明 |
|----------|----------|------|
| 多数据源 | Infrastructure | 增加 AmapProvider、DianpingProvider |
| AI 推荐 | Application + Domain | 新增 AIDecisionEngine，替换随机 |
| 用户系统 | Application + Infrastructure | 增加 User 领域模型 |
| 多人决策 | Domain | 扩展 DecisionSession 支持多人 |
| 天气联动 | Domain + Infrastructure | 增加 WeatherStrategy |
| 消息推送 | Infrastructure | 增加 NotificationService |

---

*本后端设计文档为 EatDecider 后端开发的实现基线，所有后端开发必须以此为依据。*

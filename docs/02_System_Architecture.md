# EatDecider 系统架构设计文档

文档版本：V1.0  
最后更新：2026-07-12  
状态：✅ 架构定稿  
依赖文档：01_Product_PRD.md

---

## 一、架构目标

EatDecider 本质是一个 **Decision Engine（决策引擎）**，而非传统美食应用。

### 产品设计哲学（四大原则）

| 原则 | 说明 |
|------|------|
| **① 简洁** | 页面少、功能少、学习成本接近 0 |
| **② 决策优先** | 所有页面围绕"今天吃什么"，不是浏览/评论/社区 |
| **③ 不替代美团** | 美团负责数据，EatDecider 负责决策 |
| **④ 快** | 端到端决策时间 ≤ 30 秒 |

### 架构核心原则

| 原则 | 说明 |
|------|------|
| 🔌 数据来源可替换 | Provider 模式，美团可随时切换为其他数据源 |
| 🧠 决策逻辑独立 | Domain 层纯业务，不依赖任何外部框架 |
| 📱 客户端统一 | Qt / Vue / 小程序共享同一套领域模型 |
| 🧩 业务完全解耦 | 每层只做自己的事，互不干扰 |

### 关键性能约束

**端到端决策时间 ≤ 30 秒**：从打开应用 → 定位 → 点击抽奖 → 得到答案，全程不超过 30 秒。

### 架构全景图

```
                    ┌──────────────────────────────────────┐
                    │         Meituan H5 Gateway          │
                    │    (m.meituan.com/gateway/poi)     │
                    └────────────────┬─────────────────────┘
                                     │ HTTP/JSON
                                     ▼
                    ┌──────────────────────────────────────┐
                    │         Node Provider               │
                    │      (Adapter / Infrastructure)     │
                    │   - 数据清洗                        │
                    │   - 统一 DTO 转换                   │
                    │   - 无状态（不存业务数据）           │
                    └────────────────┬─────────────────────┘
                                     │ Standard DTO
                                     ▼
                    ┌──────────────────────────────────────┐
                    │        Spring Boot Backend          │
                    │          (Decision Engine)          │
                    │                                     │
                    │  ┌─────────────────────────────┐   │
                    │  │        Domain Layer          │   │
                    │  │  DecisionPool / LotteryEngine│   │
                    │  │  DecisionSession / History   │   │
                    │  └─────────────────────────────┘   │
                    └────────────────┬─────────────────────┘
                                     │
            ┌────────────────────────┼────────────────────────┐
            ▼                        ▼                        ▼
┌───────────────────┐    ┌───────────────────┐    ┌───────────────────┐
│   Qt Desktop      │    │   Vue PWA         │    │   微信小程序      │
│   (Flagship)      │    │   (Web)           │    │   (Mini)          │
│                   │    │                   │    │                   │
│  - Qt Widgets     │    │  - 响应式         │    │  - 极简三按钮     │
│  - QSS            │    │  - PWA离线        │    │  - 微信登录       │
│  - MVC            │    │  - 毛玻璃UI       │    │  - 分享卡片       │
│  - 系统托盘       │    │  - Pinia状态      │    │  - 云开发         │
│  - 全局快捷键     │    │                   │    │                   │
│  - 桌面通知       │    │                   │    │                   │
│  (不使用 QML/QTQuick)
└───────────────────┘    └───────────────────┘    └───────────────────┘
```

---

## 二、整体系统分层（五层架构）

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
│                 这是整个系统的"大脑"                            │
└─────────────────────────────────────────────────────────────────┘
                                │
                                ▼
┌─────────────────────────────────────────────────────────────────┐
│                    INFRASTRUCTURE LAYER                        │
│        MySQL 8.0 / Redis 5.0.14.1 / HTTP Client / Cache / Repository        │
│                   所有技术细节都在这里                          │
└─────────────────────────────────────────────────────────────────┘
                                │
                                ▼
┌─────────────────────────────────────────────────────────────────┐
│                      PROVIDER LAYER                            │
│                  Node Provider (数据适配)                      │
│              美团 → 统一 DTO 的转换层                          │
└─────────────────────────────────────────────────────────────────┘
```

### 各层职责

| 层级 | 职责 | 禁止事项 |
|------|------|----------|
| **Presentation** | UI 渲染、用户交互、动画 | ❌ 不能写业务逻辑 |
| **Application** | 业务流程编排、事务管理 | ❌ 不能有 UI 依赖 |
| **Domain** | 核心决策逻辑、领域模型 | ❌ 不能有 HTTP / SQL / Qt |
| **Infrastructure** | 数据库、缓存、HTTP、Repository | ❌ 不能有业务逻辑 |
| **Provider** | 数据适配、格式转换 | ❌ 不能存储业务数据 |

---

## 三、Node Provider 层详细设计

### 定位

Node 不是后端，而是 **Infrastructure Adapter**。

### 职责

```
┌─────────────────────────────────────────────────────────────┐
│                      Node Provider                         │
├─────────────────────────────────────────────────────────────┤
│  输入：经纬度 (lat, lng)                                   │
│  处理：                                                     │
│    1. 请求美团 H5 网关                                     │
│    2. 清洗原始数据                                         │
│    3. 转换为标准 DTO                                       │
│    4. 缓存 1 小时（可选）                                  │
│  输出：统一格式 JSON                                       │
│                                                             │
│  ❌ 不做：登录 / Session / 推荐 / 权重 / 用户 / 历史      │
└─────────────────────────────────────────────────────────────┘
```

### API 设计

```
GET /api/poi?lat=30.5&lng=104.0&limit=50
```

**Response:**

```json
{
    "code": 0,
    "message": "success",
    "data": [
        {
            "id": "123456",
            "name": "重庆小面",
            "address": "软件园一期A座",
            "distance": 580,
            "price": 28,
            "rating": 4.5,
            "category": "川菜",
            "tags": ["面食", "快餐", "辣"],
            "location": {
                "lat": 30.123,
                "lng": 104.456
            }
        }
    ]
}
```

### 数据流

```
美团 H5 网关
    │
    ▼ (原始数据)
Node 清洗
    │
    ▼ (标准 DTO)
Spring Boot / 客户端
```

### 技术实现

```javascript
const express = require('express');
const axios = require('axios');
const NodeCache = require('node-cache');
const app = express();
const cache = new NodeCache({ stdTTL: 3600 });

app.get('/api/poi', async (req, res) => {
    const { lat, lng } = req.query;
    const cacheKey = `poi_${lat}_${lng}`;
    
    const cached = cache.get(cacheKey);
    if (cached) return res.json({ code: 0, data: cached });
    
    const response = await axios.get(
        'https://m.meituan.com/gateway/poi/search',
        {
            params: { lat, lng, category: '美食', limit: 50 },
            headers: {
                'User-Agent': 'Mozilla/5.0 (iPhone; CPU iPhone OS 16)',
                'Referer': 'https://m.meituan.com/'
            },
            timeout: 5000
        }
    );
    
    const cleaned = cleanPOIData(response.data);
    cache.set(cacheKey, cleaned);
    res.json({ code: 0, data: cleaned });
});

app.listen(3000);
```

---

## 四、Spring Boot Backend 详细设计

### 四层架构（DDD 轻量版）

```
┌─────────────────────────────────────────────────────────────────┐
│                      INTERFACES LAYER                          │
│                     Controller / DTO                           │
│                 REST API 入口，请求/响应转换                   │
└─────────────────────────────────────────────────────────────────┘
                                │
                                ▼
┌─────────────────────────────────────────────────────────────────┐
│                    APPLICATION LAYER                           │
│                    Service / UseCase                           │
│               业务流程编排，事务边界控制                       │
└─────────────────────────────────────────────────────────────────┘
                                │
                                ▼
┌─────────────────────────────────────────────────────────────────┐
│                      DOMAIN LAYER                              │
│               Entity / ValueObject / DomainService             │
│                   核心业务逻辑，零依赖                         │
└─────────────────────────────────────────────────────────────────┘
                                │
                                ▼
┌─────────────────────────────────────────────────────────────────┐
│                   INFRASTRUCTURE LAYER                         │
│          RepositoryImpl / HttpClient / Cache / MQ              │
│                   技术实现，可替换                             │
└─────────────────────────────────────────────────────────────────┘
```

### 目录结构

```
eatdecider-server/
├── src/main/java/com/eatdecider/
│   ├── interfaces/                    # 接口层
│   │   ├── controller/
│   │   │   ├── DecisionController
│   │   │   ├── HistoryController
│   │   │   └── PreferenceController
│   │   ├── dto/
│   │   │   ├── request/
│   │   │   └── response/
│   │   └── assembler/
│   │
│   ├── application/                   # 应用层
│   │   ├── service/
│   │   │   ├── DecisionService
│   │   │   ├── HistoryService
│   │   │   └── PreferenceService
│   │   └── usecase/
│   │
│   ├── domain/                        # 领域层（核心）
│   │   ├── model/
│   │   │   ├── Poi.java
│   │   │   ├── DecisionPool.java
│   │   │   ├── DecisionSession.java
│   │   │   ├── Preference.java
│   │   │   ├── HistoryRecord.java
│   │   │   └── Feedback.java
│   │   ├── engine/
│   │   │   ├── LotteryEngine.java
│   │   │   ├── FilterEngine.java
│   │   │   └── WeightEngine.java
│   │   ├── repository/
│   │   │   ├── IHistoryRepository.java
│   │   │   ├── IPreferenceRepository.java
│   │   │   └── ISessionRepository.java
│   │   └── event/
│   │
│   ├── infrastructure/                # 基础设施层
│   │   ├── repository/
│   │   │   ├── HistoryRepositoryImpl
│   │   │   └── PreferenceRepositoryImpl
│   │   ├── client/
│   │   │   └── ProviderClient.java    # 调用 Node Provider
│   │   ├── config/
│   │   │   ├── RedisConfig.java
│   │   │   └── WebConfig.java
│   │   └── cache/
│   │
│   ├── common/                        # 公共模块
│   │   ├── exception/
│   │   ├── response/
│   │   └── util/
│   │
│   └── EatDeciderApplication.java
│
├── src/main/resources/
│   ├── application.yml
│   └── db/
│       └── schema.sql
│
└── pom.xml
```

---

## 五、领域模型（核心 Domain）

### 1. Poi（值对象）

```java
public class Poi {
    private String id;
    private String name;
    private String address;
    private double distance;
    private int price;
    private double rating;
    private String category;
    private List<String> tags;
    private Location location;
}

public class Location {
    private double lat;
    private double lng;
}
```

### 2. DecisionPool（聚合根）— 决策池/抽签箱

**核心概念**：决策池是一个"公平的抽签箱"，用户点击"换一家"时不会重新请求网络，而是在同一个决策池里继续抽，直到满意或候选池耗尽。

**换一家流程**：
```
126 家 → 抽到「重庆小面」
    │
    ↓ 不满意，点击「换一家」
    │
125 家 → 抽到「麦当劳」
    │
    ↓ 不满意，点击「换一家」
    │
124 家 → ...
```

```java
public class DecisionPool {
    private String id;
    private Location location;
    private Filter filter;
    private List<Poi> candidates;
    private List<String> removedIds;
    
    public Poi draw() {
        if (candidates.isEmpty()) {
            throw new PoolEmptyException();
        }
        int index = new Random().nextInt(candidates.size());
        Poi result = candidates.get(index);
        candidates.remove(index);
        removedIds.add(result.getId());
        return result;
    }
    
    public boolean isEmpty() {
        return candidates.isEmpty();
    }
    
    public int getRemainingCount() {
        return candidates.size();
    }
}
```

### 3. DecisionSession（聚合根）

```java
public class DecisionSession {
    private String sessionId;
    private Location location;
    private Filter filter;
    private LocalDateTime startTime;
    private LocalDateTime endTime;
    private int drawCount;
    private Poi finalPoi;
    private SessionStatus status;
    
    public void finish(Poi finalPoi) {
        this.finalPoi = finalPoi;
        this.endTime = LocalDateTime.now();
        this.status = SessionStatus.FINISHED;
        this.drawCount++;
    }
    
    public void redraw() {
        this.drawCount++;
    }
}

enum SessionStatus {
    ACTIVE, FINISHED, CANCELLED
}
```

### 4. Preference（聚合根）

```java
public class Preference {
    private String userId;
    private int defaultDistance;
    private int defaultBudget;
    private String defaultCategory;
    private Map<String, Double> weightMap;
    private Theme theme;
    
    public void adjustWeight(String category, double delta) {
        weightMap.merge(category, delta, Double::sum);
    }
}
```

### 5. HistoryRecord（实体）

```java
public class HistoryRecord {
    private Long id;
    private String sessionId;
    private String poiId;
    private String poiName;
    private LocalDateTime chooseTime;
    private Feedback feedback;
}

enum Feedback {
    SATISFIED, NEUTRAL, UNSATISFIED
}
```

### 6. Filter（值对象）

```java
public class Filter {
    private int maxDistance;
    private int maxPrice;
    private String category;
    private boolean onlyOpenNow;
    
    public static Filter empty() {
        return new Filter(0, 0, null, false);
    }
}
```

---

## 六、API 设计规范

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

### API 列表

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

### 完整时序图

```
Client          Spring Boot         Node Provider       MySQL
  │                  │                    │                │
  │  POST /session   │                    │                │
  │─────────────────>│                    │                │
  │                  │  GET /poi          │                │
  │                  │───────────────────>│                │
  │                  │                    │ (美团 API)    │
  │                  │  POI List          │                │
  │                  │<───────────────────│                │
  │                  │                    │                │
  │                  │  创建 Session      │                │
  │                  │───────────────────────────────────>│
  │                  │                    │                │
  │  sessionId       │                    │                │
  │<─────────────────│                    │                │
  │                  │                    │                │
  │  POST /draw      │                    │                │
  │─────────────────>│                    │                │
  │                  │  DecisionPool.draw()│               │
  │                  │  (Domain 逻辑)     │                │
  │                  │                    │                │
  │  返回 POI        │                    │                │
  │<─────────────────│                    │                │
  │                  │                    │                │
  │  POST /finish    │                    │                │
  │─────────────────>│                    │                │
  │                  │  保存 History      │                │
  │                  │───────────────────────────────────>│
  │                  │                    │                │
```

---

## 七、数据流与缓存策略

### 三级缓存架构

```
┌─────────────┐
│  Memory     │  ← L1: 进程内缓存 (Caffeine)
│  Cache      │     TTL: 10min
└──────┬──────┘
       │ 未命中
       ▼
┌─────────────┐
│  Redis      │  ← L2: 分布式缓存
│  Cache      │     TTL: 1h
└──────┬──────┘
       │ 未命中
       ▼
┌─────────────┐
│  Node       │  ← L3: Provider 拉取
│  Provider   │
└─────────────┘
```

### 缓存 Key 设计

```
// POI 数据（按经纬度）
poi:{lat}:{lng}:{dist}:{cat} → List<Poi>

// Session（按 ID）
session:{sessionId} → DecisionSession

// 决策池
pool:{sessionId} → DecisionPool

// 用户偏好
pref:{userId} → Preference
```

---

## 八、SoulKit 基础库架构

### 定位

SoulKit 是所有 Qt 项目的 **基础设施层**，与业务无关，跨项目复用。

### 模块结构

```
SoulKit/
├── core/
│   ├── Singleton.h
│   ├── ServiceLocator.h
│   ├── Factory.h
│   └── ObjectPool.h
│
├── network/
│   ├── HttpClient.h
│   ├── WebSocketClient.h
│   ├── RetryPolicy.h
│   └── Interceptor.h
│
├── storage/
│   ├── SqliteManager.h
│   ├── JsonSerializer.h
│   ├── SettingsManager.h
│   └── CacheManager.h
│
├── async/
│   ├── ThreadPool.h
│   ├── Task.h
│   └── Future.h
│
├── event/
│   ├── EventBus.h
│   └── Observer.h
│
├── model/
│   ├── IRepository.h (模板接口)
│   ├── ISerializer.h
│   └── DTO.h
│
├── utils/
│   ├── Logger.h (spdlog封装)
│   ├── Timer.h
│   ├── UUID.h
│   └── Crypto.h
│
└── ui/
    ├── ThemeManager.h
    ├── QSSLoader.h
    ├── IconProvider.h
    └── AnimationHelper.h
```

### Repository 模板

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

class PoiRepository : public IRepository<Poi, QString> {
    // 具体实现
};
```

### HttpClient 模板

```cpp
template<typename Request, typename Response>
class HttpRequest {
public:
    HttpRequest(const QString& url, Request req);
    QFuture<Response> send();
    void setRetryPolicy(const RetryPolicy& policy);
    void setInterceptor(std::shared_ptr<Interceptor> interceptor);
    
private:
    Response parseResponse(const QByteArray& data);
};
```

---

## 九、Provider 模式

### 接口定义

```cpp
class IPoiProvider {
public:
    virtual std::vector<Poi> search(const Location& loc, const Filter& filter) = 0;
    virtual ~IPoiProvider() = default;
};
```

### 实现类

```cpp
class MeituanProvider : public IPoiProvider {
public:
    std::vector<Poi> search(const Location& loc, const Filter& filter) override {
        auto response = httpClient->get("/api/poi", {
            {"lat", loc.lat},
            {"lng", loc.lng}
        });
        return parseResponse(response);
    }
};

class MockProvider : public IPoiProvider {
    // 测试用，返回模拟数据
};
```

### 工厂模式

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

---

## 十、事件驱动设计

### 领域事件

```java
public class DrawEvent {
    private String sessionId;
    private Poi poi;
    private int remainingCount;
}

public class SessionFinishedEvent {
    private String sessionId;
    private Poi finalPoi;
    private Duration duration;
}
```

### Qt 信号槽（Observer Pattern）

```cpp
class DecisionPool : public QObject {
    Q_OBJECT
    
signals:
    void drawStarted();
    void drawFinished(const Poi& result);
    void poolEmpty();
    void countChanged(int remaining);
};
```

---

## 十一、日志与监控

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

### 日志格式

```json
{
    "timestamp": "2026-07-05T12:30:00.000Z",
    "level": "INFO",
    "traceId": "abc-123",
    "sessionId": "sess-456",
    "message": "Draw completed: 重庆小面",
    "data": {
        "remaining": 125
    }
}
```

---

## 十二、未来扩展点

### 架构预留

```
┌─────────────────────────────────────────────────────────────────┐
│                        扩展点                                  │
├─────────────────────────────────────────────────────────────────┤
│                                                               │
│  1. 数据源扩展                                                │
│     ProviderFactory 增加 Amap / Dianping                      │
│                                                               │
│  2. AI 推荐引擎                                               │
│     Spring Boot → HTTP → Python FastAPI → LLM                │
│                                                               │
│  3. 多人决策                                                  │
│     MultiPlayerSession 扩展 DecisionSession                   │
│                                                               │
│  4. 实时热力图                                                │
│     新的 Application Service，不影响 Domain                   │
│                                                               │
│  5. 天气联动                                                  │
│     FilterEngine 增加 WeatherStrategy                         │
│                                                               │
└─────────────────────────────────────────────────────────────────┘
```

---

## 十三、部署架构

```
┌─────────────────────────────────────────────────────────────────┐
│                        部署拓扑                                │
├─────────────────────────────────────────────────────────────────┤
│                                                               │
│   ┌─────────────┐    ┌─────────────┐    ┌─────────────┐     │
│   │  Qt Client  │    │  Vue PWA    │    │  小程序     │     │
│   └──────┬──────┘    └──────┬──────┘    └──────┬──────┘     │
│          │                  │                  │             │
│          └──────────────────┼──────────────────┘             │
│                             │                                │
│                      ┌──────▼──────┐                        │
│                      │   Nginx     │                        │
│                      │  (LB/SSL)   │                        │
│                      └──────┬──────┘                        │
│                             │                                │
│                      ┌──────▼──────┐                        │
│                      │ Spring Boot │                        │
│                      │  (集群/2+)  │                        │
│                      └──────┬──────┘                        │
│                             │                                │
│            ┌────────────────┼────────────────┐              │
│            ▼                ▼                ▼              │
│     ┌──────────┐    ┌──────────┐    ┌──────────┐         │
│     │  MySQL   │    │  Redis   │    │  Node    │         │
│     │  (主从)  │    │  (哨兵)  │    │Provider  │         │
│     └──────────┘    └──────────┘    └──────────┘         │
│                                                               │
└─────────────────────────────────────────────────────────────────┘
```

---

## 总结

| 层级 | 技术选型 | 职责 |
|------|----------|------|
| Presentation | Qt 6.5.3 / Vue 3 / 小程序 | UI 渲染、交互 |
| Application | Spring Boot 2.7.6 Service | 业务流程编排 |
| Domain | Pure Java / C++ | 决策引擎核心 |
| Infrastructure | MySQL 8.0 / Redis 5.0.14.1 / HTTP | 技术实现 |
| Provider | Node.js | 数据适配 |

**核心思想**：业务逻辑全在 Domain，所有外部依赖都通过接口隔离，真正实现 Clean Architecture。

---

*本架构文档为 EatDecider 系统的架构基线，所有后续开发必须以此为依据。*

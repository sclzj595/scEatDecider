 EatDecider 系统架构设计文档 V1.0
文档版本：V1.0
最后更新：2026-07-05
状态：✅ 架构定稿
依赖文档：01_Product_PRD.md

一、架构目标
EatDecider 本质是一个 Decision Engine（决策引擎），而非传统美食应用。

四大核心原则
原则说明
🔌 数据来源可替换Provider 模式，美团可随时切换为其他数据源
🧠 决策逻辑独立Domain 层纯业务，不依赖任何外部框架
📱 客户端统一Qt / Vue / 小程序共享同一套领域模型
🧩 业务完全解耦每层只做自己的事，互不干扰
架构全景图
text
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
│  - 系统托盘       │    │  - 响应式         │    │  - 极简三按钮     │
│  - 全局快捷键     │    │  - PWA离线        │    │  - 微信登录       │
│  - 桌面通知       │    │  - 毛玻璃UI       │    │  - 分享卡片       │
│  - MVVM + SoulKit │    │  - Pinia状态      │    │  - 云开发         │
└───────────────────┘    └───────────────────┘    └───────────────────┘
二、整体系统分层（五层架构）
text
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
各层职责
层级职责禁止事项
PresentationUI 渲染、用户交互、动画❌ 不能写业务逻辑
Application业务流程编排、事务管理❌ 不能有 UI 依赖
Domain核心决策逻辑、领域模型❌ 不能有 HTTP / SQL / Qt
Infrastructure数据库、缓存、HTTP、Repository❌ 不能有业务逻辑
Provider数据适配、格式转换❌ 不能存储业务数据
三、Node Provider 层详细设计
定位
Node 不是后端，而是 Infrastructure Adapter。

职责
text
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
API 设计
text
GET /api/poi?lat=30.5&lng=104.0&limit=50

Response:
{
    "code": 0,
    "message": "success",
    "data": [
        {
            "id": "123456",
            "name": "重庆小面",
            "address": "软件园一期A座",
            "distance": 580,        // 米
            "price": 28,            // 人均
            "rating": 4.5,          // 评分
            "category": "川菜",
            "tags": ["面食", "快餐", "辣"],
            "location": {
                "lat": 30.123,
                "lng": 104.456
            }
        }
    ]
}
数据流
text
美团 H5 网关
    │
    ▼ (原始数据)
Node 清洗
    │
    ▼ (标准 DTO)
Spring Boot / 客户端
技术实现
javascript
// server.js - 极简实现
const express = require('express');
const axios = require('axios');
const NodeCache = require('node-cache');
const app = express();
const cache = new NodeCache({ stdTTL: 3600 });

app.get('/api/poi', async (req, res) => {
    const { lat, lng } = req.query;
    const cacheKey = `poi_${lat}_${lng}`;
    
    // 缓存检查
    const cached = cache.get(cacheKey);
    if (cached) return res.json({ code: 0, data: cached });
    
    // 请求美团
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
    
    // 清洗数据
    const cleaned = cleanPOIData(response.data);
    cache.set(cacheKey, cleaned);
    res.json({ code: 0, data: cleaned });
});

app.listen(3000);
四、Spring Boot Backend 详细设计
四层架构（DDD 轻量版）
text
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
目录结构
text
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
五、领域模型（核心 Domain）
1. Poi（值对象）
java
public class Poi {
    private String id;
    private String name;
    private String address;
    private double distance;      // 米
    private int price;            // 人均
    private double rating;
    private String category;
    private List<String> tags;
    private Location location;
}

public class Location {
    private double lat;
    private double lng;
}
2. DecisionPool（聚合根）
这是整个产品最核心的领域对象。

java
public class DecisionPool {
    private String id;
    private Location location;
    private Filter filter;
    private List<Poi> candidates;    // 剩余候选
    private List<String> removedIds; // 已抽过的 ID
    
    // 核心行为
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
3. DecisionSession（聚合根）
java
public class DecisionSession {
    private String sessionId;
    private Location location;
    private Filter filter;
    private LocalDateTime startTime;
    private LocalDateTime endTime;
    private int drawCount;
    private Poi finalPoi;           // 最终决定
    private SessionStatus status;   // ACTIVE / FINISHED / CANCELLED
    
    // 行为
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
4. Preference（聚合根）
java
public class Preference {
    private String userId;          // 后续扩展
    private int defaultDistance;    // 默认 1000m
    private int defaultBudget;      // 0=不限
    private String defaultCategory; // null=不限
    private Map<String, Double> weightMap; // 菜系权重
    private Theme theme;            // LIGHT / DARK
    
    // 行为
    public void adjustWeight(String category, double delta) {
        weightMap.merge(category, delta, Double::sum);
    }
}
5. HistoryRecord（实体）
java
public class HistoryRecord {
    private Long id;
    private String sessionId;
    private String poiId;
    private String poiName;
    private LocalDateTime chooseTime;
    private Feedback feedback;     // SATISFIED / NEUTRAL / UNSATISFIED
}

enum Feedback {
    SATISFIED, NEUTRAL, UNSATISFIED
}
6. Filter（值对象）
java
public class Filter {
    private int maxDistance;        // 0=不限
    private int maxPrice;           // 0=不限
    private String category;        // null=不限
    private boolean onlyOpenNow;    // 是否只显示营业中
    
    // 静态工厂
    public static Filter empty() {
        return new Filter(0, 0, null, false);
    }
}
六、API 设计规范
统一响应格式
json
{
    "code": 0,
    "message": "success",
    "timestamp": 1700000000000,
    "data": {}
}
错误码规范
Code含义
0成功
1001参数错误
1002资源不存在
1003决策池已空
2001Provider 不可用
2002定位失败
5000系统内部错误
API 列表
MethodEndpoint说明
POST/api/v1/session创建决策会话
GET/api/v1/session/{id}/pool获取决策池状态
POST/api/v1/session/{id}/draw抽奖
POST/api/v1/session/{id}/redraw换一家
POST/api/v1/session/{id}/finish结束会话
DELETE/api/v1/session/{id}取消会话
GET/api/v1/history获取历史记录
POST/api/v1/history/feedback提交反馈
GET/api/v1/preference获取用户偏好
PUT/api/v1/preference更新用户偏好
完整时序图
text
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
七、数据流与缓存策略
三级缓存架构
text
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
缓存 Key 设计
text
// POI 数据（按经纬度）
poi:{lat}:{lng}:{limit} → List<Poi>

// Session（按 ID）
session:{sessionId} → DecisionSession

// 决策池
pool:{sessionId} → DecisionPool

// 用户偏好
pref:{userId} → Preference
八、SoulKit 基础库架构
定位
SoulKit 是所有 Qt 项目的 基础设施层，与业务无关，跨项目复用。

模块结构
text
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
Repository 模板
cpp
template<typename T, typename ID>
class IRepository {
public:
    virtual std::vector<T> findAll() = 0;
    virtual std::optional<T> findById(ID id) = 0;
    virtual bool save(const T& entity) = 0;
    virtual bool remove(ID id) = 0;
    virtual ~IRepository() = default;
};

// 使用示例
class PoiRepository : public IRepository<Poi, QString> {
    // 具体实现
};
HttpClient 模板
cpp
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
九、Provider 模式
接口定义
cpp
class IPoiProvider {
public:
    virtual std::vector<Poi> search(const Location& loc, const Filter& filter) = 0;
    virtual ~IPoiProvider() = default;
};
实现类
cpp
class MeituanProvider : public IPoiProvider {
public:
    std::vector<Poi> search(const Location& loc, const Filter& filter) override {
        // 调用 Node Provider HTTP API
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
工厂模式
cpp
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
十、事件驱动设计
领域事件
java
// Spring Boot 领域事件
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
Qt 信号槽（Observer Pattern）
cpp
class DecisionPool : public QObject {
    Q_OBJECT
    
signals:
    void drawStarted();
    void drawFinished(const Poi& result);
    void poolEmpty();
    void countChanged(int remaining);
};
十一、日志与监控
TraceId 链路追踪
text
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
日志格式
json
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
十二、未来扩展点
架构预留
text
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
十三、部署架构
text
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
总结
层级技术选型职责
PresentationQt 6.5.3 / Vue 3 / 小程序UI 渲染、交互
ApplicationSpring Boot 2.7.6 Service业务流程编排
DomainPure Java / C++决策引擎核心
InfrastructureMySQL 8.0 / Redis 5.0.14.1 / HTTP技术实现
ProviderNode.js 22数据适配
核心思想：业务逻辑全在 Domain，所有外部依赖都通过接口隔离，真正实现 Clean Architecture。

📋 EatDecider 后端详细设计文档 V1.0
文档版本：V1.0
最后更新：2026-07-05
状态：✅ 设计定稿
依赖文档：01_Product_PRD.md | 02_System_Architecture.md

一、后端整体定位
EatDecider Backend 是一个轻量级决策引擎服务，遵循 DDD + Clean Architecture 设计。

核心职责
职责说明
🧠 决策引擎实现 DecisionPool、LotteryEngine、FilterEngine
🗄️ 数据持久化Session、History、Preference
🔌 Provider 适配调用 Node Provider 获取 POI 数据
📊 业务统计历史记录、反馈收集
⚙️ 配置管理用户偏好存储
非职责
不做原因
❌ 原始数据采集由 Node Provider 负责
❌ UI 渲染由客户端负责
❌ 推荐算法（V1）决策靠随机，不是推荐
❌ 用户登录（V1）本地偏好优先，未来扩展
二、技术栈清单
组件技术选型版本说明
语言Java 1.8 / 17长期支持版本
框架Spring Boot 2.7.6最新稳定版
ORMSpring Data JPA-简化数据库操作
数据库MySQL8.0主存储
缓存Redis 5.0.14.1二级缓存
连接池HikariCP-默认连接池
HTTP 客户端RestTemplate / WebClient-调用 Node Provider
JSONJackson-序列化/反序列化
日志Logback + SLF4J-统一日志
测试JUnit 5 + Mockito-单元测试
构建Maven3.9+项目管理
三、包结构设计
text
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
四、领域模型设计
核心领域对象
领域对象类型说明
Poi值对象门店信息，来自 Provider
Location值对象经纬度坐标
Filter值对象过滤条件组合
DecisionPool聚合根候选池，核心决策容器
DecisionSession聚合根一次完整的决策过程
Preference聚合根用户偏好设置
HistoryRecord实体历史决策记录
Feedback枚举满意/一般/不满意
领域关系图
text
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
核心行为
DecisionPool：

draw() - 从候选池中随机抽取一家

isEmpty() - 判断候选池是否为空

getRemainingCount() - 获取剩余候选数量

DecisionSession：

start() - 开始一次决策会话

finish(poi) - 结束会话，记录最终选择

recordRedraw() - 记录一次重抽

cancel() - 取消会话

Preference：

adjustWeight(category, delta) - 调整菜系权重

getWeight(category) - 获取菜系权重

createDefault() - 创建默认偏好

五、决策引擎设计
FilterEngine（过滤引擎）
采用策略模式，每个过滤维度独立实现：

策略职责
DistanceStrategy距离过滤
BudgetStrategy预算过滤
CuisineStrategy菜系过滤
BusinessStrategy营业状态过滤
工作流程：

text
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
    ▼ 过滤后的 POI 列表
LotteryEngine（抽奖引擎）
职责单一：从 DecisionPool 中抽取一个 POI。

纯随机抽取（Random）

后续可扩展加权随机（结合 WeightEngine）

WeightEngine（权重引擎）
在 V1 中权重仅用于微调，不改变随机本质。

权重来源：

来源影响
偏好菜系权重+0% ~ +100%
历史满意+20%
历史不满意-20%
权重公式：

text
最终权重 = 基础权重(1.0) × 偏好权重 × 历史反馈权重
六、API 设计
统一响应格式
json
{
    "code": 0,
    "message": "success",
    "timestamp": 1700000000000,
    "data": {}
}
错误码规范
Code含义
0成功
1001参数错误
1002资源不存在
1003决策池已空
2001Provider 不可用
2002定位失败
5000系统内部错误
接口列表
MethodEndpoint说明
POST/api/v1/session创建决策会话
GET/api/v1/session/{id}/pool获取决策池状态
POST/api/v1/session/{id}/draw抽奖
POST/api/v1/session/{id}/redraw换一家
POST/api/v1/session/{id}/finish结束会话
DELETE/api/v1/session/{id}取消会话
DELETE/api/v1/session/{id}取消会话
GET/api/v1/history获取历史记录
POST/api/v1/history/feedback提交反馈
GET/api/v1/preference获取用户偏好
PUT/api/v1/preference更新用户偏好
七、数据库设计
表结构概览
表名说明
session决策会话记录
history历史决策记录
preference用户偏好设置
Session 表
字段类型说明
idBIGINT主键
session_idVARCHAR(32)会话ID（唯一）
location_latDECIMAL(10,7)纬度
location_lngDECIMAL(10,7)经度
filter_jsonJSON过滤条件
start_timeDATETIME开始时间
end_timeDATETIME结束时间
draw_countINT抽奖次数
final_poi_idVARCHAR(32)最终选择
statusTINYINT1:ACTIVE / 2:FINISHED / 3:CANCELLED
History 表
字段类型说明
idBIGINT主键
session_idVARCHAR(32)会话ID
poi_idVARCHAR(32)POI ID
poi_nameVARCHAR(100)POI 名称
poi_categoryVARCHAR(50)菜系
choose_timeDATETIME选择时间
feedbackTINYINT1:满意 / 2:一般 / 3:不满意
Preference 表
字段类型说明
user_idVARCHAR(32)用户ID（主键）
default_distanceINT默认距离（米）
default_budgetINT默认预算
default_categoryVARCHAR(50)默认菜系
weight_mapJSON菜系权重
themeVARCHAR(10)主题
enable_notificationBOOLEAN通知开关
八、缓存设计
缓存层级
text
L1: Caffeine（进程内缓存）
    - TTL: 10 分钟
    - 适合: 频繁访问的配置数据

L2: Redis（分布式缓存）
    - TTL: 1 小时
    - 适合: POI 数据、Session

L3: Node Provider
    - 实际数据源
缓存 Key 设计
Key 模式TTL说明
poi:{lat}:{lng}:{dist}:{cat}1hPOI 数据
pool:{sessionId}30min决策池
session:{sessionId}1h会话信息
pref:{userId}7d用户偏好
缓存更新策略
Cache-Aside: 先查缓存，未命中则查数据库/Provider

Write-Through: 更新时同步更新缓存

TTL 自动过期: 防止数据陈旧

九、Provider Client 设计
职责
调用 Node Provider 的 HTTP 接口，获取原始 POI 数据。

容错机制
机制说明
超时控制连接超时 3s，读取超时 5s
重试策略失败后重试 3 次，间隔 1s
降级处理Provider 不可用时返回空列表
熔断连续失败 5 次后熔断 30s
超时与重试配置
参数值
连接超时3000ms
读取超时5000ms
重试次数3
重试间隔1000ms（指数退避）
熔断阈值5 次失败
熔断恢复30s
十、日志与监控
TraceId 链路追踪
text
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
日志级别规范
级别场景
ERROR系统异常、Provider 不可用
WARN降级处理、重试触发
INFO会话创建、抽奖记录
DEBUGAPI 请求/响应详情
TRACE数据库 SQL 日志
关键监控指标
指标说明
session_created_total会话创建总数
draw_total抽奖总次数
draw_duration_seconds每次决策耗时
pool_empty_total决策池为空次数
provider_request_totalProvider 请求总数
provider_failure_totalProvider 失败总数
history_feedback_distribution反馈分布
十一、安全性设计
API 安全
措施说明
CORS配置允许的域名列表
Rate Limit每个 IP 每分钟 60 次请求
请求签名可选，未来扩展
HTTPS生产环境强制
数据安全
措施说明
SQL 注入防护使用 JPA 参数化查询
JSON 注入防护输入校验
敏感数据位置信息不持久化到日志
数据脱敏日志中 POI 名称部分隐藏
十二、部署与运维
配置文件分层
text
application.yml          # 通用配置
application-dev.yml      # 开发环境
application-test.yml     # 测试环境
application-prod.yml     # 生产环境
环境变量
变量说明默认值
SPRING_PROFILES_ACTIVE运行环境dev
DB_HOSTMySQL 地址localhost
DB_PORTMySQL 端口3306
REDIS_HOSTRedis 地址localhost
PROVIDER_URLNode Provider 地址http://localhost:3000
LOG_LEVEL日志级别INFO
健康检查端点
端点说明
/actuator/health整体健康状态
/actuator/health/db数据库连接状态
/actuator/health/redisRedis 连接状态
/actuator/health/providerProvider 可用性
十三、未来扩展点
扩展方向改动范围说明
多数据源Infrastructure增加 AmapProvider、DianpingProvider
AI 推荐Application + Domain新增 AIDecisionEngine，替换随机
用户系统Application + Infrastructure增加 User 领域模型
多人决策Domain扩展 DecisionSession 支持多人
天气联动Domain + Infrastructure增加 WeatherStrategy
消息推送Infrastructure增加 NotificationService
📱 EatDecider 客户端详细设计文档 V1.0
文档版本：V1.0
最后更新：2026-07-05
状态：✅ 设计定稿
依赖文档：01_Product_PRD.md | 02_System_Architecture.md | 03_Backend_Design.md

一、三端统一设计原则
共享原则
原则说明
🎯 同一套领域模型Poi、Filter、DecisionPool 三端一致
🎨 同一套设计语言色彩、字体、间距统一
🔌 同一套 API调用相同的后端接口
📱 原生体验每端发挥各自平台优势
各端定位
平台定位优势
Qt Desktop旗舰版系统集成、快捷键、托盘、性能
Vue PWA轻量版跨平台、免安装、分享方便
微信小程序极简版社交裂变、无需下载
二、页面结构统一设计
三端页面映射
页面QtVue小程序
首页MainWindowHome.vuepages/index
抽奖LotteryWidgetLottery.vue内嵌于首页
地图MapWidgetMap.vue内嵌于首页
历史HistoryWidgetHistory.vuepages/history
设置SettingsDialogSettings.vuepages/settings
页面导航流程
text
首页（定位 + 过滤器 + 开始抽奖）
    │
    ▼
抽奖（动画 + 结果展示 + 换一家）
    │
    ├──► 去这里 → 地图（定位 + 导航跳转）
    │
    └──► 换一家 → 重抽（决策池中移除）
三、Qt 客户端设计（MVVM 架构）
三层架构
text
┌─────────────────────────────────────────────────────────────────┐
│                     PRESENTATION LAYER                         │
│  Pages / Widgets / Dialogs / QSS / Animations                 │
│                   只负责 UI 渲染和交互                         │
└─────────────────────────────────────────────────────────────────┘
                                │
                                ▼
┌─────────────────────────────────────────────────────────────────┐
│                     VIEWMODEL LAYER                            │
│  Observable Properties / Commands / Signals                    │
│               状态管理，业务逻辑协调                            │
└─────────────────────────────────────────────────────────────────┘
                                │
                                ▼
┌─────────────────────────────────────────────────────────────────┐
│                     MODEL LAYER                                │
│  Service / Repository / HttpClient / Domain Objects            │
│                    数据访问和业务逻辑                           │
└─────────────────────────────────────────────────────────────────┘
目录结构
text
EatDecider-Qt/
├── src/
│   ├── presentation/                    # 表现层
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
│   │   ├── viewmodels/                 # ViewModel 层
│   │   │   ├── LotteryViewModel.h/cpp  # 抽奖 ViewModel
│   │   │   ├── HistoryViewModel.h/cpp  # 历史 ViewModel
│   │   │   └── PreferenceViewModel.h/cpp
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
ViewModel 设计
ViewModel职责核心属性
LotteryViewModel抽奖状态管理currentPoi, isSpinning, remainingCount, poolTotal
HistoryViewModel历史记录管理historyList, isLoading
PreferenceViewModel偏好设置管理preference, isDirty
FilterViewModel过滤条件管理distance, budget, category
核心交互流程（从 UI 到 Data）
text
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
快捷键设计
快捷键功能
Space抽奖 / 换一家
Ctrl+Shift+E全局热键唤起（系统级）
Esc关闭当前对话框
Ctrl+H打开历史页面
Ctrl+Comma打开设置
Ctrl+Q退出应用
系统托盘设计
text
┌─────────────────────────────────────────┐
│  🍽️ 今天吃什么                         │
├─────────────────────────────────────────┤
│  🎯 开始抽奖                           │
│  📋 查看历史                           │
│  ⚙️ 设置                               │
│  ─────────────────                     │
│  ❌ 退出                                │
└─────────────────────────────────────────┘
桌面通知
场景触发时机
午餐提醒每天 11:30（可配置）
晚餐提醒每天 17:30（可配置）
抽奖结果完成抽奖后（可开关）
四、Vue 客户端设计
技术栈
组件选型
框架Vue 3 (Composition API)
构建工具Vite
状态管理Pinia
UI 库Naive UI / 自定义组件
路由Vue Router 4
HTTPAxios
PWAVite PWA Plugin
目录结构
text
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
Pinia Store 设计
Store职责
lotteryStore抽奖状态、当前结果、决策池信息
historyStore历史列表、反馈提交
preferenceStore偏好设置、持久化到 LocalStorage
filterStore过滤器状态
响应式断点
断点宽度布局
手机< 768px单列，全屏卡片
平板768px ~ 1024px双列布局
桌面> 1024px宽屏，侧边栏
五、微信小程序设计
技术栈
组件选型
框架原生小程序
状态管理全局 App 状态
UIWeUI / 自定义
地图腾讯地图 SDK
云开发可选，用于数据备份
页面结构
text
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
核心功能
功能说明
自动定位wx.getLocation()
抽奖调用后端 API
换一家决策池重抽
导航跳转腾讯地图
分享推荐结果分享到聊天
分享设计
text
┌─────────────────────────────────────────┐
│  🎉 今天吃：重庆小面                    │
│  ★★★★☆  580m  ￥28/人                │
│                                         │
│  [ 来自 EatDecider 的推荐 ]             │
│  点击看看你吃什么？                      │
└─────────────────────────────────────────┘
六、UI 设计规范（统一设计系统）
色彩系统
角色色值说明
Primary#FF6B35主色 - 代表抽奖、幸运
Primary Dark#E55A2B主色暗化
Primary Light#FF8A5C主色亮化
Background#0A0E17暗色背景
Surface#1A1F2E卡片背景
Text Primary#FFFFFF主文字
Text Secondaryrgba(255,255,255,0.7)次要文字
Text Hintrgba(255,255,255,0.4)提示文字
Dividerrgba(255,255,255,0.08)分割线
Success#4CAF50满意状态
Warning#FFC107一般状态
Danger#F44336不满意状态
字体系统
级别字号字重用途
H132pxBold结果名称
H224pxBold页面标题
H318pxSemibold卡片标题
Body116pxRegular正文
Body214pxRegular辅助信息
Caption12pxRegular标签、小提示
间距系统
Token值用途
Spacing XS4px图标与文字
Spacing S8px元素内间距
Spacing M16px元素间距
Spacing L24px区块间距
Spacing XL32px页面边距
Spacing XXL48px大区块间距
圆角系统
Token值用途
Radius S6px小按钮
Radius M12px卡片
Radius L16px大卡片
Radius XL24px弹窗
Radius Full9999px圆形按钮
阴影系统
Token值用途
Shadow S0 2px 8px rgba(0,0,0,0.3)悬浮元素
Shadow M0 4px 16px rgba(0,0,0,0.4)卡片
Shadow L0 8px 32px rgba(0,0,0,0.5)弹窗
Glow0 0 30px rgba(255,107,53,0.3)主按钮发光
组件状态
状态表现
Default正常显示
Hover亮度变化 +5%
Pressed缩放 0.95
Disabled透明度 0.4
Loading旋转动画
Spinning脉冲动画
七、网络层统一设计
三端网络层对比
层QtVue小程序
HTTP 客户端QNetworkAccessManagerAxioswx.request
请求拦截自定义 InterceptorAxios Interceptor封装函数
响应处理QNetworkReplyPromiseCallback/Promise
超时控制QTimerAxios timeouttimeout 参数
重试机制RetryPolicyAxios-retry手动实现
统一 API 调用流程
text
1. 构建请求参数
2. 添加公共 Header（TraceId, UserAgent）
3. 发送请求
4. 处理响应
   ├─ 成功 → 解析数据
   └─ 失败 → 错误处理（重试/降级/提示）
5. 更新状态
公共请求头
Header值说明
Content-Typeapplication/json请求类型
Acceptapplication/json响应类型
X-ClientQt/Vue/MiniProgram标识客户端类型
X-TraceIdUUID链路追踪 ID
X-Client-Version版本号客户端版本
八、SoulKit 基础库设计（Qt 专属）
定位
SoulKit 是所有 Qt 项目的基础设施层，与业务无关，跨项目复用。

模块结构
text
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
模板设计示例
IRepository 模板：

text
template<typename T, typename ID>
class IRepository {
public:
    virtual std::vector<T> findAll() = 0;
    virtual std::optional<T> findById(ID id) = 0;
    virtual bool save(const T& entity) = 0;
    virtual bool remove(ID id) = 0;
    virtual ~IRepository() = default;
};
HttpClient 模板：

text
template<typename Request, typename Response>
class HttpRequest {
public:
    HttpRequest(const QString& url, Request req);
    QFuture<Response> send();
    void setRetryPolicy(const RetryPolicy& policy);
    void setInterceptor(std::shared_ptr<Interceptor> interceptor);
};
九、状态管理统一设计
状态分层
层级QtVue小程序
全局状态ServiceLocator / SingletonPinia StoreApp.globalData
页面状态ViewModel 属性组件局部状态Page.data
临时状态函数局部变量ref/reactive函数局部变量
状态同步流程
text
用户操作 → 更新 ViewModel/Store → 调用 Service → 
API 请求 → 响应回来 → 更新 ViewModel/Store → UI 刷新
十、打包与分发
Qt 打包
平台打包方式
WindowsInno Setup / Qt Installer Framework
macOS.app bundle + DMG
LinuxAppImage / .deb
Vue PWA 打包
text
npm run build
    ↓
dist/ 目录
    ↓
部署到 Nginx / Vercel / Netlify
微信小程序打包
text
微信开发者工具
    ↓
上传代码
    ↓
提交审核
    ↓
发布上线
十一、三端功能对照表
功能QtVue小程序
自动定位✅✅✅
距离过滤✅✅✅
预算过滤✅✅✅
菜系过滤✅✅✅
抽奖动画✅✅✅
换一家✅✅✅
决策池状态✅✅✅
历史记录✅✅✅
反馈✅✅✅
偏好设置✅✅✅
深色主题✅✅✅
导航跳转✅✅✅
系统托盘✅❌❌
全局快捷键✅❌❌
桌面通知✅❌❌
PWA 离线❌✅❌
社交分享❌✅✅
微信登录❌❌✅


这是我四个md的内容

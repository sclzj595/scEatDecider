# EatDecider - 今天吃什么
一个帮助选择困难症快速决定吃什么的轻量级决策工具。

> **产品愿景**：帮助用户在 **30 秒内**完成今天吃什么的决策。

---

## 📋 目录

- [产品定位](#产品定位)
- [核心功能](#核心功能)
- [技术架构](#技术架构)
- [项目结构](#项目结构)
- [快速开始](#快速开始)
- [API 接口](#api-接口)
- [数据库设计](#数据库设计)
- [三端说明](#三端说明)
- [开发原则](#开发原则)
- [版本计划](#版本计划)

---

## 🏷️ 产品定位

| 原则 | 说明 |
|------|------|
| 简洁 | 页面少、功能少、学习成本接近 0 |
| 决策优先 | 所有页面围绕今天吃什么 |
| 不替代美团 | 美团负责数据，EatDecider 负责决策 |
| 快 | 端到端决策时间小于等于 30 秒 |

### 用户群体

| 用户群体 | 场景 |
|----------|------|
| 上班族 | 每天中午不知道吃什么 |
| 学生 | 学校附近吃腻了 |
| 情侣 | 随便、你决定无限循环 |
| 朋友聚餐 | 限定距离预算菜系后抽一家 |

---

## ✨ 核心功能

### 1. 决策池

点击换一家时不会重新请求网络，而是在同一个决策池里继续抽。

### 2. 智能过滤

- 距离：500m / 1km / 2km / 5km / 不限
- 预算：不限 / 50元 / 100元 / 200元
- 菜系：全部 / 川菜 / 粤菜 / 日料 / 西餐

### 3. 历史记录

保存最近 20 次决策记录，支持反馈。

### 4. 导航跳转

查看餐厅位置，一键跳转到地图应用。

---

## 🏗️ 技术架构

### 五层架构

| 层级 | 职责 | 技术 |
|------|------|------|
| Presentation | UI 渲染用户交互 | Qt / Vue / 小程序 |
| Application | 业务流程编排 | Spring Boot 2.7.6 |
| Domain | 核心决策逻辑 | Pure Java / C++ |
| Infrastructure | 数据库缓存 | MySQL 8.0 / Redis 5.0.14.1 |
| Provider | 数据适配 | Node.js 22 |

### 技术栈

| 组件 | 技术 | 版本 |
|------|------|------|
| 桌面客户端 | Qt | 6.5.3 |
| Web 客户端 | Vue + Vite | 3.x |
| 后端框架 | Spring Boot | 2.7.6 |
| Java | JDK | 1.8 / 17 |
| 数据适配 | Node.js | 22 |
| 数据库 | MySQL | 8.0 |
| 缓存 | Redis | 5.0.14.1 |

---

## 📁 项目结构

scEatDecider/
├── client/
│   ├── Qt/
│   ├── Vue/
│   └── MiniProgram/
├── server/
├── provider/
├── soulkit/
└── docs/

---

## 🚀 快速开始

### 环境要求

| 组件 | 版本 |
|------|------|
| Java | 1.8 / 17 |
| Maven | 3.9+ |
| Node.js | 22 |
| MySQL | 8.0 |
| Redis | 5.0.14.1 |
| Qt | 6.5.3 |

### 启动步骤

1. cd provider && npm install && npm start
2. cd server && mvn spring-boot:run
3. cd client/Qt && mkdir build && cd build && cmake .. && cmake --build .
4. cd client/Vue && npm install && npm run dev

---

## 🔌 API 接口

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

### 错误码

| Code | 含义 |
|------|------|
| 0 | 成功 |
| 1001 | 参数错误 |
| 1002 | 资源不存在 |
| 1003 | 决策池已空 |
| 2001 | Provider 不可用 |
| 2002 | 定位失败 |
| 5000 | 系统内部错误 |

---

## 🗄️ 数据库设计

### 核心表

| 表名 | 说明 |
|------|------|
| session | 决策会话记录 |
| history | 历史决策记录 |
| preference | 用户偏好设置 |

---

## 📱 三端说明

### Qt 桌面客户端
- 系统托盘快速访问
- 全局快捷键 Ctrl+Shift+E 唤起
- 桌面通知提醒

### Vue PWA
- 响应式设计
- PWA 离线支持
- 可添加到桌面

### 微信小程序
- 仅保留三个按钮：开始抽、换一家、导航
- 社交分享卡片

---

## ⚙️ 开发原则

- 架构优先：任何代码修改都不得破坏既有五层架构
- 组件优先：所有 UI 必须优先复用已有组件
- 职责单一：每个类只负责一件事情
- 决策池模式：换一家不重新请求网络

---

## 📅 版本计划

### V1.0
- 自动定位、距离预算菜系过滤、抽奖动画、换一家、历史记录、导航跳转、深色主题

### V2.0
- 今日好运、不重样模式、多人抽奖、权重引擎

---

## 📝 文档索引

| 文档 | 路径 |
|------|------|
| 产品需求文档 | docs/01_Product_PRD.md |
| 系统架构设计 | docs/02_System_Architecture.md |
| 后端详细设计 | docs/03_Backend_Design.md |
| 客户端详细设计 | docs/04_Client_Design.md |
| 开发原则文档 | docs/05_AI_Development_Principles.md |
| UIUX 设计文档 | docs/06_Product_UIUX_Design.md |

---

## 📄 许可证

MIT License

---

EatDecider - 让选择不再困难

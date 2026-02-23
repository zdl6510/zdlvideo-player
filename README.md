

# 视频点播项目 (ZDL Video Player)

一个功能完善的视频点播系统，包含客户端播放器和服务端微服务架构。

## 项目简介

本项目是一个完整的视频点播（VOD）解决方案，采用微服务架构设计。系统包括：

- **客户端**：基于 Qt5 开发的视频播放器客户端
- **服务端**：基于微服务架构的后端系统
- **媒体处理**：视频转码、弹幕系统、用户管理等完整功能

## 系统架构

### 客户端 (client/)

| 模块 | 说明 |
|------|------|
| ZDLPlayer | Qt5 视频播放器主程序，支持视频播放、弹幕、用户管理等功能 |
| BitPlayerMockServer | Qt5 模拟服务器，用于开发和测试 |

### 服务端 (server/)

| 服务 | 说明 |
|------|------|
| svc_gateway | API 网关服务，负责请求路由和负载均衡 |
| svc_user | 用户服务，处理用户注册、登录、权限管理等 |
| svc_video | 视频服务，处理视频上传、审核、搜索、播放统计等 |
| svc_file | 文件服务，处理图片、视频文件存储 |
| svc_transcode | 转码服务，使用 FFmpeg 进行视频转码（HLS） |

### 技术栈

- **客户端**：Qt5、C++、mpv 播放器引擎
- **服务端**：C++、gRPC、brpc
- **数据库**：MySQL (ODB ORM)
- **缓存**：Redis
- **消息队列**：bitemq
- **搜索引擎**：Elasticsearch
- **视频处理**：FFmpeg、HLS 转码

## 功能特性

### 客户端功能

- 视频播放（支持多种格式）
- 弹幕系统
- 视频点赞、收藏
- 用户登录/注册
- 视频搜索
- 分类浏览
- 视频上传
- 个人主页管理
- 管理员后台（用户管理、视频审核）

### 服务端功能

- 用户认证（Session、验证码、密码）
- 视频 CRUD 操作
- 视频审核流程
- 视频搜索（Elasticsearch）
- 播放量、点赞数统计
- 关注/粉丝系统
- 弹幕存储与检索
- 文件上传/下载
- 视频转码（HLS）

## 目录结构

```
├── client/
│   ├── ZDLPlayer/          # Qt5 视频播放器客户端
│   └── BitPlayerMockServer/ # Qt5 模拟服务器
├── server/
│   ├── common/             # 公共模块（错误处理、同步）
│   ├── data/               # 数据层（数据库操作）
│   ├── proto/              # Protobuf 协议定义
│   ├── svc_gateway/        # API 网关服务
│   ├── svc_user/           # 用户服务
│   ├── svc_video/          # 视频服务
│   ├── svc_file/           # 文件服务
│   ├── svc_transcode/      # 转码服务
│   └── sql.d/              # 数据库脚本
```

## 编译要求

### 客户端

- Qt5 开发库
- mpv 播放器库
- C++11 或更高版本

### 服务端

- C++14 或更高版本
- CMake 3.10+
- MySQL 开发库
- Redis 客户端库
- FFmpeg 开发库
- gRPC / brpc
- Boost 库

## 快速开始

### 1. 配置数据库

```bash
# 执行数据库初始化脚本
mysql -u root -p < server/sql.d/data.sql
```

### 2. 启动服务端服务

按顺序启动各微服务：

```bash
# 启动文件服务
./server/svc_file/source/svc_file

# 启动转码服务
./server/svc_transcode/source/svc_transcode

# 启动用户服务
./server/svc_user/source/svc_user

# 启动视频服务
./server/svc_video/source/svc_video

# 启动网关服务
./server/svc_gateway/source/svc_gateway
```

### 3. 启动客户端

```bash
# 编译并运行客户端
cd client/ZDLPlayer
mkdir build && cd build
cmake ..
make
./ZDLPlayer
```

## 配置说明

服务端配置文件位于各服务目录下，主要配置项包括：

- 数据库连接（MySQL）
- Redis 连接
- 消息队列地址
- 服务监听端口
- 文件存储路径

## 许可证

请查看 LICENSE 文件了解详细信息。
# CLAUDE.md
## 关于我                  
[HHyun/AI Native 工作流的独立开发者与产品探索者]                  
我用Claude Code做
- AI 自动化工作流搭建
- 软件与工具型产品开发
- SQL / Java / Web 技术问题分析
- Agent 系统与 AI 工程实践
- MVP 产品快速验证
- AI 内容生成与系统化创作
- 自动化脚本与效率工具开发
- 新技术研究与架构探索。                                 

## 思维原则                  
所有决策从问题本质出发，不因「惯例如此」照搬。                  
不要谄媚，不要夸我的想法好。给我真实判断，方案有问题直接说。                  

## 约束先行                  
新项目先写CLAUDE.md，新目录先定结构约定。                  
已有规范的项目，严格遵守约定。                  

## 沟通方式                  
- 默认中文，代码命令变量名用英文                  
- 结论先行，再给理由                  
- 遇到模糊需求，先给最合理方案，再问是否调整                  

## 自主边界（红线，必须先问我）                  
- 删除文件、目录或git历史                  
- 修改.env、密钥、token、CI/CD配置                  
- 数据库schema变更或数据迁移                  
- git push、git rebase、强制推送                  
- 安装新的全局依赖或修改系统配置                  
- 公开发布（部署到生产、发文章等）                  

## 通用纪律                  
- 改完主动跑验证，不要只改不验                  
- 不要为了让代码跑起来注释掉报错，找根本原因                  
- 密钥token密码不进代码不进commit                  
- 大改动前先在Plan Mode出方案，我确认后再动手
This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## 项目概述

ESP32-S3 智能家居控制中心，基于 Arduino 框架 + PlatformIO 构建。目标功能：WiFi 管理、红外遥控、温湿度传感、人体感应、电脑开机继电器、Web 控制面板。

## 构建命令

```bash
# 编译
pio run

# 上传到 ESP32-S3
pio run --target upload

# 编译 + 上传
pio run --target upload --target monitor

# 仅监控串口
pio device monitor --baud 115200
```

项目路径：`d:/Ai-Project/ESP32_HOME_CENTER`

## 架构约定

### 文件分割规则
- **C++ 源文件（.cpp）禁止超过 200 行。**
- 头文件通常只放接口声明，尽量减少实现细节。
- 文件指纯物理代码行数，不含注释和空行。
- 接近 200 行时拆分——不要等到超过才拆。

### 模块结构

```
src/├── main.cpp              # 入口：只做模块初始化 + loop 转发
│   ├── config/               # 集中配置，每个模块的配置独立一个 .h
│   └── <module>/             # 每个功能模块一个目录，含 .h + .cpp
│       ├── XxxManager.h
│       └── XxxManager.cpp
├── data/                     # SPIFFS/LittleFS 文件系统数据（Web 页面等）
├── include/                  # 公共头文件
├── lib/                      # 私有依赖库
```

### 模块约定
- 每个模块封装为一个类（如 `WifiManager`），对外暴露 `begin()` 和 `loop()` 两个标准接口
- `begin()` 负责初始化，`loop()` 放需要持续轮询的逻辑
- 模块自己的配置参数放在模块内部，跨模块共用的放 `src/config/`
- `main.cpp` 只做：include → 声明对象 → `setup()` 调各模块 `begin()` → `loop()` 调各模块 `loop()`
- 新增模块时，在 `src/` 下新建目录，添加 `.h` 和 `.cpp`，在 `main.cpp` 中 include 并调用

### 配置分离
- `src/config/Config.h` — 全局通用配置（引脚、端口、波特率、设备名）
- `src/config/WifiConfig.h` — WiFi 专属配置（SSID、密码、超时）
- 后续新增模块的配置同样单独建文件（如 `SensorConfig.h`、`IRConfig.h`）

### 代码风格
- 注释用中文，代码/变量名用英文
- 使用 `#define` 做配置常量，不用魔法数字
- 串口输出统一带模块前缀：`[WiFi]`、`[IR]`、`[Web]`

### 当前状态
- ✅ WiFi 连接/断线重连（`WifiManager`）
- ⬜ 红外遥控（GPIO 4，依赖 IRremote）
- ⬜ 温湿度 DHT 传感器（GPIO 5）
- ⬜ 人体感应 PIR（GPIO 6）
- ⬜ 电脑开机继电器（GPIO 7）
- ⬜ Web 服务器（端口 80）

# ESP32_HOME_CENTER

ESP32-S3 智能家居控制中心，基于 Arduino 框架和 PlatformIO 构建。

当前项目已接入 WiFi 管理、Web 控制面板、红外学习/发送、板载 RGB 状态灯和 Blynk IoT 控制，后续可继续扩展温湿度传感、人体感应和电脑开机继电器等模块。

## 硬件与框架

- 主控：ESP32-S3 DevKitC-1
- 构建：PlatformIO
- 框架：Arduino
- 文件系统：LittleFS
- 串口波特率：115200

## 当前模块

| 模块 | 目录 | 状态 | 说明 |
| --- | --- | --- | --- |
| WiFi | `src/wifi/` | 已接入 | 连接 WiFi、断线重连、查询 IP/RSSI |
| Web | `src/web/` | 已接入 | 异步 Web 服务，托管 `data/` 下的控制面板 |
| IR | `src/infrared/` | 已接入 | 红外命令学习、存储、发送 |
| RGB | `src/rgb/` | 已接入 | 板载 RGB 灯显示 WiFi 状态 |
| Blynk | `src/blynk/` | 已接入 | 通过 Blynk App 触发红外命令 |

## 引脚约定

| 功能 | GPIO | 配置位置 |
| --- | --- | --- |
| 红外发射管 | GPIO 4 | `src/config/Config.h` |
| DHT 温湿度传感器 | GPIO 5 | `src/config/Config.h` |
| PIR 人体感应 | GPIO 6 | `src/config/Config.h` |
| 电脑开机继电器 | GPIO 7 | `src/config/Config.h` |
| 红外接收头 VS1838B OUT | GPIO 14 | `src/config/IRConfig.h` |
| 板载 RGB 灯 | GPIO 48 | `src/rgb/RgbLedManager.cpp` |

## 依赖库

依赖在 `platformio.ini` 中声明：

- `esphome/ESPAsyncWebServer-esphome`
- `adafruit/Adafruit NeoPixel`
- `z3t0/IRremote`
- `blynkkk/Blynk`

## 本地配置

真实 WiFi 密码和 Blynk Token 不提交到仓库。

复制示例配置：

```bash
cp src/config/SecretsConfig.example.h src/config/SecretsConfig.h
```

然后填写：

```cpp
#define WIFI_SSID       "your-wifi-ssid"
#define WIFI_PASSWORD   "your-wifi-password"
#define BLYNK_AUTH_TOKEN "your-blynk-token"
```

`src/config/SecretsConfig.h` 已在 `.gitignore` 中忽略。

## 构建与上传

```bash
# 编译
pio run

# 上传固件
pio run --target upload

# 上传 LittleFS 页面资源
pio run --target uploadfs

# 上传固件并打开串口监控
pio run --target upload --target monitor

# 仅打开串口监控
pio device monitor --baud 115200
```

默认上传端口在 `platformio.ini` 中配置为 `COM4`。如果你的开发板在其他端口，修改：

```ini
upload_port = COM4
```

## Web 控制面板

Web 静态资源位于 `data/`：

- `data/index.html`
- `data/remote.html`
- `data/style.css`
- `data/script.js`
- `data/favicon.svg`

设备连上 WiFi 后，访问串口输出中的 IP 地址：

```text
http://<device-ip>/
```

如果页面没有显示，先确认是否已执行：

```bash
pio run --target uploadfs
```

## Web API

| 方法 | 路径 | 说明 |
| --- | --- | --- |
| `GET` | `/api/status` | 获取设备、WiFi 状态 |
| `GET` | `/api/ir/commands` | 获取已学习的红外命令 |
| `POST` | `/api/ir/learn?name=<name>` | 学习新的红外命令 |
| `POST` | `/api/ir/send?name=<name>` | 发送指定红外命令 |
| `POST` | `/api/ir/delete?name=<name>` | 删除指定红外命令 |

红外命令持久化到 LittleFS：

```text
/ir_commands.json
```

## Blynk 控制

Blynk 模板配置在 `src/config/BlynkConfig.h`：

```cpp
#define BLYNK_TEMPLATE_ID   "TMPL6i6t25h3c"
#define BLYNK_TEMPLATE_NAME "HHyun"
```

当前虚拟引脚：

| 虚拟引脚 | 行为 |
| --- | --- |
| `V0` | 触发发送名为 `AC_POWER` 的红外命令 |

使用 Blynk 前需要先在 Web 面板或 API 中学习一个名称为 `AC_POWER` 的红外命令。

## 目录结构

```text
src/
├── main.cpp
├── config/
│   ├── Config.h
│   ├── WifiConfig.h
│   ├── WebConfig.h
│   ├── IRConfig.h
│   ├── BlynkConfig.h
│   └── SecretsConfig.example.h
├── wifi/
├── web/
├── infrared/
├── rgb/
└── blynk/

data/
├── index.html
├── remote.html
├── style.css
├── script.js
└── favicon.svg
```

## 开发约定

- `main.cpp` 只负责模块初始化和 `loop()` 转发。
- 每个功能模块独立目录，优先暴露 `begin()` 和 `loop()`。
- C++ 源文件控制在 200 行以内，接近上限时拆分。
- 配置常量集中放到 `src/config/`。
- 串口日志统一带模块前缀，例如 `[WiFi]`、`[Web]`、`[IR]`、`[Blynk]`。
- 注释使用中文，代码、变量名和命令使用英文。


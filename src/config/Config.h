#ifndef CONFIG_H
#define CONFIG_H

// ============================================================
// 项目：ESP32_HOME_CENTER - 智能家居控制中心
// 所有模块共用的全局配置，集中管理，避免到处改代码
// ============================================================

// ---- 设备信息 ----
#define DEVICE_NAME "ESP32-HomeCenter"

// ---- 网络配置 ----
#define WIFI_HOSTNAME DEVICE_NAME

// ---- 硬件引脚定义 ----
#define PIN_INFRARED_LED   4   // 红外发射管
#define PIN_DHT_SENSOR     5   // 温度湿度传感器
#define PIN_PIR_SENSOR      6   // 人体感应传感器
#define PIN_PC_POWER        7   // 电脑开机继电器

// ---- 串口 ----
#define SERIAL_BAUD 115200

#endif

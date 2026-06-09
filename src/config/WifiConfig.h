#ifndef WIFI_CONFIG_H
#define WIFI_CONFIG_H

#if __has_include("SecretsConfig.h")
#include "SecretsConfig.h"
#endif

// ============================================================
// WiFi 配置
// 真实 SSID/密码放到本地 SecretsConfig.h，不提交到仓库
// ============================================================

#ifndef WIFI_SSID
#define WIFI_SSID       ""
#endif

#ifndef WIFI_PASSWORD
#define WIFI_PASSWORD   ""
#endif

// 连接超时（毫秒）
#define WIFI_CONNECT_TIMEOUT_MS  15000

// 断线后重连间隔（毫秒）
#define WIFI_RECONNECT_INTERVAL_MS  30000

#endif

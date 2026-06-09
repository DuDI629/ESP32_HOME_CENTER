#include <Arduino.h>

#include "WifiManager.h"
#include "config/WifiConfig.h"
#include "config/Config.h"

// ============================================================
// begin - 初始化 WiFi 连接
// ============================================================
bool WifiManager::begin()
{
    if (String(WIFI_SSID).length() == 0)
    {
        Serial.println("[WiFi] 未配置 SSID，请创建 src/config/SecretsConfig.h");
        return false;
    }

    WiFi.mode(WIFI_STA);
    WiFi.setHostname(WIFI_HOSTNAME);

    Serial.println("[WiFi] 开始连接...");
    connect();

    return isConnected();
}

// ============================================================
// loop - 断线重连逻辑，放入主 loop()
// ============================================================
void WifiManager::loop()
{
    bool connected = isConnected();

    // 检测到连接断开
    if (_wasConnected && !connected)
    {
        onDisconnected();
    }

    // 检测到恢复连接
    if (!_wasConnected && connected)
    {
        onConnected();
    }

    _wasConnected = connected;

    // 每 30 秒打印一次当前连接状态，方便随时确认
    unsigned long now = millis();
    if (now - _lastStatusPrint >= 30000)
    {
        _lastStatusPrint = now;
        if (connected)
        {
            Serial.print("[WiFi] ✅ 已连接 | IP: ");
            Serial.println(WiFi.localIP());
        }
        else
        {
            Serial.println("[WiFi] ❌ 未连接");
        }
    }

    // 断线重连
    if (!connected)
    {
        now = millis();
        if (now - _lastReconnectAttempt >= WIFI_RECONNECT_INTERVAL_MS)
        {
            _lastReconnectAttempt = now;
            Serial.println("[WiFi] 尝试重连...");
            connect();
        }
    }
}

// ============================================================
// connect - 执行 WiFi 连接
// ============================================================
void WifiManager::connect()
{
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    unsigned long start = millis();
    while (WiFi.status() != WL_CONNECTED)
    {
        if (millis() - start >= WIFI_CONNECT_TIMEOUT_MS)
        {
            Serial.println("[WiFi] 连接超时");
            return;
        }
        delay(500);
        Serial.print(".");
    }

    onConnected();
}

// ============================================================
// 事件回调
// ============================================================
void WifiManager::onConnected()
{
    _ip = WiFi.localIP().toString();
    Serial.println();
    Serial.print("[WiFi] 已连接 | SSID: ");
    Serial.print(getSSID());
    Serial.print(" | IP: ");
    Serial.println(_ip);
}

void WifiManager::onDisconnected()
{
    Serial.println("[WiFi] 连接断开");
}

// ============================================================
// 状态查询
// ============================================================
bool WifiManager::isConnected()
{
    return WiFi.status() == WL_CONNECTED;
}

String WifiManager::getIP()
{
    return WiFi.localIP().toString();
}

String WifiManager::getSSID()
{
    return WiFi.SSID();
}

int WifiManager::getRSSI()
{
    return WiFi.RSSI();
}

#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <Arduino.h>
#include <WiFi.h>

// ============================================================
// WifiManager - 封装 WiFi 连接、重连、IP 获取
// 用法：
//   WifiManager wifiManager;
//   wifiManager.begin();
//   wifiManager.loop();  // 放在 loop() 里处理断线重连
// ============================================================

class WifiManager
{
public:
    // 初始状态
    bool begin();

    // 主循环中调用，处理断线重连
    void loop();

    // 状态查询
    bool isConnected();
    String getIP();
    String getSSID();
    int    getRSSI();

private:
    void connect();
    void onConnected();
    void onDisconnected();

    String _ip;
    unsigned long _connectStart = 0;
    unsigned long _lastReconnectAttempt = 0;
    unsigned long _lastStatusPrint = 0;
    bool _connecting = false;
    bool _wasConnected = false;
};

#endif

#ifndef BLYNK_MANAGER_H
#define BLYNK_MANAGER_H

#include <Arduino.h>

class WifiManager;

// ============================================================
// BlynkManager - Blynk IoT 对接，手机 App 控制
// WiFi 由 WifiManager 管理，Blynk 只骑在上面跑 TCP
// 用法：
//   BlynkManager blynkManager(wifiManager);
//   blynkManager.begin();
//   blynkManager.loop();
// ============================================================
class BlynkManager
{
public:
    BlynkManager(WifiManager &wifi);

    bool begin();
    void loop();
    bool isConnected() const;

private:
    WifiManager  &_wifi;
    unsigned long _lastReconnectAttempt;
    bool          _configured;
};

#endif

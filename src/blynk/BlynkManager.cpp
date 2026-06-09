// Blynk 库需要的宏必须在 include 之前定义
#include "config/BlynkConfig.h"
#include <BlynkSimpleEsp32.h>

#include "BlynkManager.h"
#include "wifi/WifiManager.h"
#include "infrared/IRManager.h"
#include "rgb/RgbLedManager.h"

static unsigned long blynkLedClearAt = 0;

// ============================================================
// Blynk 连接成功事件
// ============================================================
BLYNK_CONNECTED()
{
    Serial.println("[Blynk] ✅ 已连接服务器");
}

// ============================================================
// Blynk V0 回调 —— 手机按钮 → 红外发射
// V0=1 → 发 AC_POWER 命令 + 红灯闪一下
// ============================================================
BLYNK_WRITE(V0)
{
    int value = param.asInt();
    Serial.print("[Blynk] V0 = ");
    Serial.print(value);

    if (value == 1)
    {
        Serial.println(" → 发送 AC_POWER");
        RgbLedManager::setOverride(255, 0, 0);
        IRManager::sendByName("AC_POWER");
        blynkLedClearAt = millis() + 200;
    }
    else
    {
        Serial.println(" → 发送 AC_POWER (toggle)");
        IRManager::sendByName("AC_POWER");
    }
}

// ============================================================
// 构造
// ============================================================
BlynkManager::BlynkManager(WifiManager &wifi)
    : _wifi(wifi), _lastReconnectAttempt(0), _configured(false)
{
}

// ============================================================
// begin - 配置 Blynk（不连 WiFi，等 loop 里 WiFi 好了再连）
// ============================================================
bool BlynkManager::begin()
{
    if (String(BLYNK_AUTH_TOKEN).length() == 0)
    {
        _configured = false;
        Serial.println("[Blynk] 未配置 token，跳过 Blynk");
        return false;
    }

    Blynk.config(BLYNK_AUTH_TOKEN);
    _configured = true;
    Serial.println("[Blynk] 模块已加载 | token已配置");
    return true;
}

// ============================================================
// loop - WiFi 连上后自动连 Blynk，维护连接 + 收命令
// ============================================================
void BlynkManager::loop()
{
    if (blynkLedClearAt > 0 && millis() >= blynkLedClearAt)
    {
        blynkLedClearAt = 0;
        RgbLedManager::clearOverride();
    }

    if (!_configured || !_wifi.isConnected())
        return;

    if (!Blynk.connected())
    {
        unsigned long now = millis();
        if (now - _lastReconnectAttempt >= BLYNK_RECONNECT_MS)
        {
            _lastReconnectAttempt = now;
            Serial.println("[Blynk] 尝试连接...");
            Blynk.connect();
        }
        Blynk.run();  // 必须调 run() 才能完成 Blynk 握手
        return;
    }

    Blynk.run();
}

// ============================================================
// isConnected
// ============================================================
bool BlynkManager::isConnected() const
{
    return Blynk.connected();
}

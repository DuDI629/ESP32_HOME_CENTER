#ifndef RGB_LED_MANAGER_H
#define RGB_LED_MANAGER_H

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

class WifiManager;

// ============================================================
// RgbLedManager - 板载 RGB 灯珠（GPIO 48）WiFi 状态指示
//   绿常亮 = 已连接
//   红快闪 = 断线
//   蓝慢闪 = 连接中
// ============================================================
class RgbLedManager
{
public:
    RgbLedManager(WifiManager &wifi);

    bool begin();
    void loop();

    // Blynk 通过这个设置灯色（共享同一 NeoPixel 对象，避免 RMT 冲突）
    static void setOverride(uint8_t r, uint8_t g, uint8_t b);
    static void clearOverride();

private:
    void setColor(uint8_t r, uint8_t g, uint8_t b);
    void clear();

    WifiManager &_wifi;
    Adafruit_NeoPixel _strip;

    unsigned long _lastToggle = 0;
    bool _ledOn = false;
    bool _wasConnected = false;

    static RgbLedManager *_instance;
    bool _overrideActive = false;
};

#endif

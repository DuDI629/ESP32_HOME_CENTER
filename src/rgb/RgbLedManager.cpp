#include "RgbLedManager.h"
#include "wifi/WifiManager.h"

#define LED_PIN   48
#define LED_COUNT 1
#define BRIGHTNESS 100

// 闪烁间隔
#define BLINK_FAST_MS 150
#define BLINK_SLOW_MS 500

// 静态单例指针
RgbLedManager *RgbLedManager::_instance = nullptr;

// ============================================================
// 构造
// ============================================================
RgbLedManager::RgbLedManager(WifiManager &wifi)
    : _wifi(wifi), _strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800)
{
    _instance = this;
}

// ============================================================
// begin
// ============================================================
bool RgbLedManager::begin()
{
    _strip.begin();
    _strip.setBrightness(BRIGHTNESS);
    clear();
    return true;
}

// ============================================================
// Blynk 静态方法 —— 共享同一 NeoPixel，避免 RMT 冲突
// ============================================================
void RgbLedManager::setOverride(uint8_t r, uint8_t g, uint8_t b)
{
    if (_instance == nullptr) return;
    _instance->_overrideActive = true;
    _instance->setColor(r, g, b);
}

void RgbLedManager::clearOverride()
{
    if (_instance == nullptr) return;
    _instance->_overrideActive = false;
    _instance->clear();
}

// ============================================================
// loop - 根据 WiFi 状态更新灯色
// ============================================================
void RgbLedManager::loop()
{
    // Blynk 正在控制灯 → 不覆盖
    if (_overrideActive) return;

    bool connected = _wifi.isConnected();

    // 状态变化 → 重置闪烁
    if (connected != _wasConnected)
    {
        _wasConnected = connected;
        _lastToggle = 0;
        _ledOn = false;

        if (connected)
        {
            // 已连接 → 绿灯常亮
            setColor(0, 255, 0);
            return;
        }
        else
        {
            // 刚断线 → 立即亮红灯
            setColor(255, 0, 0);
            _ledOn = true;
            _lastToggle = millis();
            return;
        }
    }

    unsigned long now = millis();

    if (connected)
    {
        // 绿灯常亮，什么都不用做
        return;
    }

    // 断线状态 → 红快闪
    unsigned long interval = BLINK_FAST_MS;

    if (now - _lastToggle >= interval)
    {
        _lastToggle = now;
        _ledOn = !_ledOn;

        if (_ledOn)
            setColor(255, 0, 0);
        else
            clear();
    }
}

// ============================================================
// 辅助
// ============================================================
void RgbLedManager::setColor(uint8_t r, uint8_t g, uint8_t b)
{
    _strip.setPixelColor(0, _strip.Color(r, g, b));
    _strip.show();
}

void RgbLedManager::clear()
{
    _strip.clear();
    _strip.show();
}

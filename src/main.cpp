#include "config/Config.h"
#include "wifi/WifiManager.h"
#include "web/WebManager.h"
#include "rgb/RgbLedManager.h"
#include "infrared/IRManager.h"
#include "blynk/BlynkManager.h"
#include "serial/SerialCommandManager.h"

// ============================================================
// ESP32_HOME_CENTER - 智能家居控制中心
// main.cpp 只做两件事：初始化模块，运行主循环
// 新增功能模块时，这里几乎不需要改动
// ============================================================

WifiManager    wifiManager;
IRManager      irManager;
WebManager     webManager(wifiManager, irManager);
RgbLedManager  rgbLedManager(wifiManager);
BlynkManager   blynkManager(wifiManager);
SerialCommandManager serialCommandManager(wifiManager, irManager);

void setup()
{
    Serial.begin(SERIAL_BAUD);
    Serial.println("开始操作");
    Serial.println("========================================");
    Serial.println("  " DEVICE_NAME " 启动中...");
    Serial.println("========================================");

    wifiManager.begin();
    webManager.begin();
    irManager.begin();
    rgbLedManager.begin();
    blynkManager.begin();
    serialCommandManager.begin();
}

void loop()
{
    wifiManager.loop();
    webManager.loop();
    irManager.loop();
    rgbLedManager.loop();
    blynkManager.loop();
    serialCommandManager.loop();
}

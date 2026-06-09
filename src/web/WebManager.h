#ifndef WEB_MANAGER_H
#define WEB_MANAGER_H

#include <Arduino.h>
#include <ESPAsyncWebServer.h>
#include <LittleFS.h>

// ============================================================
// WebManager - 异步 Web 服务，托管控制面板 + 状态 API
// 用法：
//   WebManager webManager(wifiManager);
//   webManager.begin();
//   webManager.loop();  // 放在 loop() 里处理周期任务
// ============================================================
class WifiManager;
class IRManager;

class WebManager
{
public:
    WebManager(WifiManager &wifi, IRManager &ir);

    bool begin();
    void loop();

private:
    void setupRoutes();
    void onStatus(AsyncWebServerRequest *request);
    void onRoot(AsyncWebServerRequest *request);
    void onNotFound(AsyncWebServerRequest *request);

    // 红外 API
    void onIrList(AsyncWebServerRequest *request);
    void onIrLearn(AsyncWebServerRequest *request);
    void onIrSend(AsyncWebServerRequest *request);
    void onIrDelete(AsyncWebServerRequest *request);

    WifiManager &_wifi;
    IRManager   &_ir;
    AsyncWebServer _server;
    unsigned long _lastStatusPrint = 0;
};

#endif

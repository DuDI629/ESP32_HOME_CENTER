#include "WebManager.h"
#include "wifi/WifiManager.h"
#include "infrared/IRManager.h"
#include "config/WebConfig.h"
#include "config/Config.h"

// ============================================================
// 构造
// ============================================================
WebManager::WebManager(WifiManager &wifi, IRManager &ir)
    : _wifi(wifi), _ir(ir), _server(WEB_SERVER_PORT)
{
}

// ============================================================
// begin - 挂载文件系统、注册路由、启动服务
// ============================================================
bool WebManager::begin()
{
    // 挂载 LittleFS
    if (!LittleFS.begin(false))
    {
        Serial.println("[Web] ❌ LittleFS 挂载失败");
        return false;
    }
    Serial.println("[Web] LittleFS 已挂载");

    setupRoutes();
    _server.begin();

    Serial.print("[Web] ✅ 服务已启动 | http://");
    Serial.print(_wifi.getIP());
    Serial.println("/");

    return true;
}

// ============================================================
// loop - 周期性任务（异步服务器本身不阻塞，这里只做定时打印）
// ============================================================
void WebManager::loop()
{
}

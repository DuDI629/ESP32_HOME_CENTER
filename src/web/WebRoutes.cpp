#include "WebManager.h"
#include "wifi/WifiManager.h"
#include "infrared/IRManager.h"
#include "config/WebConfig.h"
#include "config/Config.h"

void WebManager::setupRoutes()
{
    _server.on("/", HTTP_GET, [this](AsyncWebServerRequest *request) {
        onRoot(request);
    });
    _server.on("/api/status", HTTP_GET, [this](AsyncWebServerRequest *request) {
        onStatus(request);
    });
    _server.on("/api/ir/commands", HTTP_GET, [this](AsyncWebServerRequest *request) {
        onIrList(request);
    });
    _server.on("/api/ir/learn", HTTP_POST, [this](AsyncWebServerRequest *request) {
        onIrLearn(request);
    });
    _server.on("/api/ir/send", HTTP_POST, [this](AsyncWebServerRequest *request) {
        onIrSend(request);
    });
    _server.on("/api/ir/delete", HTTP_POST, [this](AsyncWebServerRequest *request) {
        onIrDelete(request);
    });
    _server.rewrite("/favicon.ico", "/favicon.svg");
    _server.serveStatic("/", LittleFS, "/");
    _server.onNotFound([this](AsyncWebServerRequest *request) {
        onNotFound(request);
    });
}

void WebManager::onRoot(AsyncWebServerRequest *request)
{
    if (LittleFS.exists("/index.html"))
    {
        request->send(LittleFS, "/index.html", "text/html");
        return;
    }

    String html = "<!DOCTYPE html><html><head><meta charset='utf-8'>"
                  "<title>" DEVICE_NAME "</title></head><body>"
                  "<h1>" DEVICE_NAME "</h1>"
                  "<p>文件系统未上传，请运行 <code>pio run --target uploadfs</code></p>"
                  "</body></html>";
    request->send(200, "text/html", html);
}

void WebManager::onStatus(AsyncWebServerRequest *request)
{
    bool connected = _wifi.isConnected();
    String json = "{";
    json += "\"device\":\"" DEVICE_NAME "\",";
    json += "\"wifi\":{";
    json += "\"connected\":" + String(connected ? "true" : "false") + ",";

    if (connected)
    {
        json += "\"ssid\":\"" + _wifi.getSSID() + "\",";
        json += "\"ip\":\"" + _wifi.getIP() + "\",";
        json += "\"rssi\":" + String(_wifi.getRSSI());
        json += "}";
    }
    else
    {
        json += "\"ssid\":null,\"ip\":null,\"rssi\":null}";
    }

    json += "}";
    request->send(200, "application/json", json);
}

void WebManager::onIrList(AsyncWebServerRequest *request)
{
    request->send(200, "application/json", _ir.getCommandsJson());
}

void WebManager::onIrLearn(AsyncWebServerRequest *request)
{
    if (!request->hasParam("name"))
    {
        request->send(400, "application/json", "{\"ok\":false,\"error\":\"missing name\"}");
        return;
    }

    String name = request->getParam("name")->value();
    name.trim();
    if (name.length() == 0)
    {
        request->send(400, "application/json", "{\"ok\":false,\"error\":\"empty name\"}");
        return;
    }
    if (_ir.isBusy())
    {
        request->send(409, "application/json", "{\"ok\":false,\"error\":\"busy\"}");
        return;
    }

    if (_ir.startLearn(name))
    {
        String resp = "{\"ok\":true,\"status\":\"learning\",\"timeout\":";
        resp += String(IR_LEARN_TIMEOUT_MS);
        resp += "}";
        request->send(200, "application/json", resp);
        return;
    }

    request->send(400, "application/json", "{\"ok\":false,\"error\":\"name exists\"}");
}

void WebManager::onIrSend(AsyncWebServerRequest *request)
{
    if (!request->hasParam("name"))
    {
        request->send(400, "application/json", "{\"ok\":false,\"error\":\"missing name\"}");
        return;
    }

    bool ok = _ir.sendCommand(request->getParam("name")->value());
    if (ok)
        request->send(200, "application/json", "{\"ok\":true}");
    else if (_ir.isBusy())
        request->send(409, "application/json", "{\"ok\":false,\"error\":\"busy\"}");
    else
        request->send(404, "application/json", "{\"ok\":false,\"error\":\"not found\"}");
}

void WebManager::onIrDelete(AsyncWebServerRequest *request)
{
    if (!request->hasParam("name"))
    {
        request->send(400, "application/json", "{\"ok\":false,\"error\":\"missing name\"}");
        return;
    }

    bool ok = _ir.deleteCommand(request->getParam("name")->value());
    request->send(ok ? 200 : 404, "application/json",
                  ok ? "{\"ok\":true}" : "{\"ok\":false,\"error\":\"not found\"}");
}

void WebManager::onNotFound(AsyncWebServerRequest *request)
{
    request->send(404, "text/plain", "404 Not Found");
}

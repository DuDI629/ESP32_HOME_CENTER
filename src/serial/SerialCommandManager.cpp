#include "SerialCommandManager.h"
#include "wifi/WifiManager.h"
#include "infrared/IRManager.h"
#include "rgb/RgbLedManager.h"
#include "config/Config.h"

SerialCommandManager::SerialCommandManager(WifiManager &wifi, IRManager &ir)
    : _wifi(wifi), _ir(ir)
{
}

bool SerialCommandManager::begin()
{
    _buffer.reserve(96);
    Serial.println("[Serial] USB 命令已启用，输入 help 查看命令");
    return true;
}

void SerialCommandManager::loop()
{
    while (Serial.available() > 0)
    {
        char c = (char)Serial.read();
        if (c == '\r') continue;
        if (c == '\n')
        {
            handleCommand(_buffer);
            _buffer = "";
            return;
        }
        if (_buffer.length() < 120) _buffer += c;
    }
}

void SerialCommandManager::handleCommand(String command)
{
    command.trim();
    if (command.length() == 0) return;

    if (command == "help")
        printHelp();
    else if (command == "status")
        printStatus();
    else if (command == "ir list")
        Serial.println(_ir.getCommandsJson());
    else if (command.startsWith("ir "))
        handleIrCommand(command.substring(3));
    else if (command.startsWith("rgb "))
        handleRgbCommand(command.substring(4));
    else
        Serial.println("{\"ok\":false,\"error\":\"unknown command\"}");
}

void SerialCommandManager::printHelp()
{
    Serial.println("[Serial] 可用命令:");
    Serial.println("  status");
    Serial.println("  ir list");
    Serial.println("  ir send <name>");
    Serial.println("  ir learn <name>");
    Serial.println("  ir cancel");
    Serial.println("  ir delete <name>");
    Serial.println("  rgb set <r> <g> <b>");
    Serial.println("  rgb clear");
}

void SerialCommandManager::printStatus()
{
    bool connected = _wifi.isConnected();
    String json = "{\"ok\":true,\"device\":\"" DEVICE_NAME "\",\"wifi\":{";
    json += "\"connected\":" + String(connected ? "true" : "false");
    if (connected)
    {
        json += ",\"ssid\":\"" + _wifi.getSSID() + "\"";
        json += ",\"ip\":\"" + _wifi.getIP() + "\"";
        json += ",\"rssi\":" + String(_wifi.getRSSI());
    }
    json += "},\"irBusy\":" + String(_ir.isBusy() ? "true" : "false");
    json += "}";
    Serial.println(json);
}

void SerialCommandManager::handleIrCommand(const String &args)
{
    if (args == "cancel")
    {
        Serial.println(_ir.cancelLearn()
            ? "{\"ok\":true}"
            : "{\"ok\":false,\"error\":\"not learning\"}");
        return;
    }

    int space = args.indexOf(' ');
    if (space < 0)
    {
        Serial.println("{\"ok\":false,\"error\":\"missing action or name\"}");
        return;
    }

    String action = args.substring(0, space);
    String name = args.substring(space + 1);
    name.trim();
    if (name.length() == 0)
    {
        Serial.println("{\"ok\":false,\"error\":\"empty name\"}");
        return;
    }

    if (action == "send")
        Serial.println(_ir.sendCommand(name) ? "{\"ok\":true}" : "{\"ok\":false}");
    else if (action == "learn")
        Serial.println(_ir.startLearn(name) ? "{\"ok\":true,\"status\":\"learning\"}" : "{\"ok\":false}");
    else if (action == "delete")
        Serial.println(_ir.deleteCommand(name) ? "{\"ok\":true}" : "{\"ok\":false}");
    else
        Serial.println("{\"ok\":false,\"error\":\"unknown ir action\"}");
}

void SerialCommandManager::handleRgbCommand(const String &args)
{
    if (args == "clear")
    {
        RgbLedManager::clearOverride();
        Serial.println("{\"ok\":true,\"rgb\":\"auto\"}");
        return;
    }

    if (!args.startsWith("set "))
    {
        Serial.println("{\"ok\":false,\"error\":\"unknown rgb action\"}");
        return;
    }

    String values = args.substring(4);
    int first = values.indexOf(' ');
    int second = values.indexOf(' ', first + 1);
    if (first < 0 || second < 0)
    {
        Serial.println("{\"ok\":false,\"error\":\"missing rgb values\"}");
        return;
    }

    int r = constrain(values.substring(0, first).toInt(), 0, 255);
    int g = constrain(values.substring(first + 1, second).toInt(), 0, 255);
    int b = constrain(values.substring(second + 1).toInt(), 0, 255);
    RgbLedManager::setOverride((uint8_t)r, (uint8_t)g, (uint8_t)b);

    String json = "{\"ok\":true,\"rgb\":{\"r\":";
    json += String(r) + ",\"g\":" + String(g) + ",\"b\":" + String(b) + "}}";
    Serial.println(json);
}

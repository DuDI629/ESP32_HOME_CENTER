#include "IRManager.h"
#include <LittleFS.h>
#include <stdio.h>
#include <string.h>

static String escapeJson(const String &value)
{
    String escaped;
    escaped.reserve(value.length());
    for (uint16_t i = 0; i < value.length(); i++)
    {
        char c = value[i];
        if (c == '"' || c == '\\') escaped += '\\';
        escaped += c;
    }
    return escaped;
}

static String unescapeJson(const String &value)
{
    String unescaped;
    unescaped.reserve(value.length());
    for (uint16_t i = 0; i < value.length(); i++)
    {
        char c = value[i];
        if (c == '\\' && i + 1 < value.length()) c = value[++i];
        unescaped += c;
    }
    return unescaped;
}

static int findStringEnd(const String &content, int pos, int objectEnd)
{
    while (pos < objectEnd)
    {
        char c = content[pos];
        if (c == '\\') pos++;
        else if (c == '"') return pos;
        pos++;
    }
    return -1;
}

static int findNumberEnd(const String &content, int pos)
{
    while (pos < content.length())
    {
        char c = content[pos];
        if (!isDigit(c) && c != '-') break;
        pos++;
    }
    return pos;
}

static uint32_t readUInt(const String &content, const char *key, int objectStart, int objectEnd)
{
    int pos = content.indexOf(key, objectStart);
    if (pos < 0 || pos > objectEnd) return 0;
    pos += strlen(key);
    return content.substring(pos, findNumberEnd(content, pos)).toInt();
}

static uint64_t readUInt64(const String &content, const char *key, int objectStart, int objectEnd)
{
    int pos = content.indexOf(key, objectStart);
    if (pos < 0 || pos > objectEnd) return 0;
    pos += strlen(key);

    uint64_t value = 0;
    int end = findNumberEnd(content, pos);
    while (pos < end)
    {
        char c = content[pos++];
        if (!isDigit(c)) continue;
        value = value * 10 + (uint64_t)(c - '0');
    }
    return value;
}

static String uint64ToString(uint64_t value)
{
    char buffer[21];
    snprintf(buffer, sizeof(buffer), "%llu", (unsigned long long)value);
    return String(buffer);
}

static uint16_t readRawData(const String &content, IRCommand &cmd, int objectStart, int objectEnd)
{
    int pos = content.indexOf("\"rawData\":[", objectStart);
    if (pos < 0 || pos > objectEnd) return 0;

    pos += 11;
    uint16_t count = 0;
    while (pos < objectEnd && count < 256)
    {
        int end = findNumberEnd(content, pos);
        if (end == pos) break;
        cmd.rawData[count++] = content.substring(pos, end).toInt();
        pos = content.indexOf(',', end);
        int close = content.indexOf(']', end);
        if (close >= 0 && (pos < 0 || close < pos)) break;
        if (pos < 0 || pos > objectEnd) break;
        pos++;
    }
    return count;
}

String IRManager::getCommandsJson() const
{
    String json = "[";
    for (int i = 0; i < _commandCount; i++)
    {
        const IRCommand &c = _commands[i];
        if (i > 0) json += ",";
        json += "{\"name\":\"" + escapeJson(c.name) + "\"";
        json += ",\"protocol\":" + String(c.protocol);
        json += ",\"address\":" + String(c.address);
        json += ",\"command\":" + String(c.command);
        json += ",\"value\":" + uint64ToString(c.value);
        json += ",\"bits\":" + String(c.bits);
        json += ",\"rawLen\":" + String(c.rawLen);
        json += ",\"rawData\":[";
        for (uint16_t j = 0; j < c.rawLen; j++)
        {
            if (j > 0) json += ",";
            json += String(c.rawData[j]);
        }
        json += "]}";
    }
    json += "]";
    return json;
}

bool IRManager::deleteCommand(const String &name)
{
    int idx = findCommandIndex(name);
    if (idx < 0) return false;

    for (int i = idx; i < _commandCount - 1; i++)
        _commands[i] = _commands[i + 1];
    _commandCount--;

    saveToFile();
    Serial.print("[IR] 🗑 已删除: ");
    Serial.println(name);
    return true;
}

bool IRManager::saveToFile()
{
    File f = LittleFS.open(IR_COMMANDS_FILE, "w");
    if (!f)
    {
        Serial.println("[IR] ❌ 无法打开文件写入");
        return false;
    }

    f.print(getCommandsJson());
    f.close();
    Serial.print("[IR] 💾 已保存 ");
    Serial.print(_commandCount);
    Serial.println(" 条命令");
    return true;
}

bool IRManager::loadFromFile()
{
    if (!LittleFS.exists(IR_COMMANDS_FILE))
    {
        _commandCount = 0;
        return true;
    }

    File f = LittleFS.open(IR_COMMANDS_FILE, "r");
    if (!f) return false;

    String content = f.readString();
    f.close();
    _commandCount = 0;

    int objectStart = content.indexOf('{');
    while (objectStart >= 0 && _commandCount < IR_MAX_COMMANDS)
    {
        int objectEnd = content.indexOf('}', objectStart);
        if (objectEnd < 0) break;

        int nameStart = content.indexOf("\"name\":\"", objectStart);
        if (nameStart < 0 || nameStart > objectEnd) break;
        nameStart += 8;
        int nameEnd = findStringEnd(content, nameStart, objectEnd);
        if (nameEnd < 0 || nameEnd > objectEnd) break;

        IRCommand &cmd = _commands[_commandCount];
        cmd.name = unescapeJson(content.substring(nameStart, nameEnd));
        cmd.protocol = readUInt(content, "\"protocol\":", objectStart, objectEnd);
        cmd.address = readUInt(content, "\"address\":", objectStart, objectEnd);
        cmd.command = readUInt(content, "\"command\":", objectStart, objectEnd);
        cmd.value = readUInt64(content, "\"value\":", objectStart, objectEnd);
        cmd.bits = readUInt(content, "\"bits\":", objectStart, objectEnd);
        cmd.rawLen = readRawData(content, cmd, objectStart, objectEnd);
        _commandCount++;

        objectStart = content.indexOf('{', objectEnd + 1);
    }

    Serial.print("[IR] 从文件加载 ");
    Serial.print(_commandCount);
    Serial.println(" 条命令");
    return true;
}

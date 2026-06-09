#include "IRManager.h"
#include "config/IRConfig.h"
#include "config/Config.h"
#include <IRremote.hpp>
#include <LittleFS.h>

IRManager *IRManager::_instance = nullptr;

// ============================================================
// 构造
// ============================================================
IRManager::IRManager()
    : _mode(IDLE), _commandCount(0)
{
    _instance = this;
}

// ============================================================
// begin - 初始化接收器 + 发射器、加载已存命令
// ============================================================
bool IRManager::begin()
{
    IrReceiver.begin(IR_RECEIVE_PIN);
    pinMode(IR_RECEIVE_PIN, INPUT_PULLUP);
    pinMode(PIN_INFRARED_LED, OUTPUT);
    digitalWrite(PIN_INFRARED_LED, LOW);
    Serial.print("[IR] 接收 GPIO ");
    Serial.print(IR_RECEIVE_PIN);
    Serial.print(" | 发射 GPIO ");
    Serial.println(PIN_INFRARED_LED);


    loadFromFile();
    Serial.print("[IR] 已加载 ");
    Serial.print(_commandCount);
    Serial.println(" 条红外命令");

    return true;
}

// ============================================================
// sendByName - 静态方法，供 Blynk 回调调用
// ============================================================
bool IRManager::sendByName(const String &name)
{
    if (_instance == nullptr) return false;
    return _instance->sendCommand(name);
}

// ============================================================
// loop - 轮询红外信号，仅在学习模式下捕获
// ============================================================
void IRManager::loop()
{
    if (_mode == SENDING)
    {
        _mode = IDLE;
        IrReceiver.resume();
        return;
    }

    if (_mode == LEARNING)
    {
        if (millis() - _learnStartMs >= _learnTimeoutMs)
        {
            Serial.println("[IR] ⏰ 学习超时");
            _mode = IDLE;
            return;
        }

        unsigned long now = millis();
        static unsigned long lastDebug = 0;
        if (now - lastDebug >= 1000)
        {
            lastDebug = now;
            Serial.print("[IR] 等待信号... rawlen=");
            Serial.print(IrReceiver.irparams.rawlen);
            Serial.print(" 已等待 ");
            Serial.print((now - _learnStartMs) / 1000);
            Serial.println("s");
        }

        if (IrReceiver.decode())
        {
            IRCommand cmd;
            captureReceivedSignal(cmd);
            cmd.name = _learnPendingName;

            Serial.print("[IR] ✅ 学习成功: ");
            Serial.print(cmd.name);
            Serial.print(" | 协议=");
            Serial.print(cmd.protocol);
            Serial.print(" | addr=0x");
            Serial.print(cmd.address, HEX);
            Serial.print(" | cmd=0x");
            Serial.print(cmd.command, HEX);
            Serial.print(" | rawLen=");
            Serial.println(cmd.rawLen);

            if (_commandCount < IR_MAX_COMMANDS)
            {
                _commands[_commandCount++] = cmd;
                saveToFile();
            }
            else
            {
                Serial.println("[IR] ❌ 存储已满");
            }

            _mode = IDLE;
            IrReceiver.resume();
            return;
        }

        return;
    }

    // IDLE：缓冲溢出时清一下
    if (IrReceiver.irparams.rawlen >= 200)
        IrReceiver.resume();
}

// ============================================================
// startLearn
// ============================================================
bool IRManager::startLearn(const String &name, uint32_t timeoutMs)
{
    if (isBusy())
    {
        Serial.println("[IR] ❌ 忙，无法开始学习");
        return false;
    }

    if (findCommandIndex(name) >= 0)
    {
        Serial.print("[IR] ❌ 名称已存在: ");
        Serial.println(name);
        return false;
    }

    _learnPendingName = (name.length() > 0) ? name : "CMD_" + String(millis());
    _learnStartMs     = millis();
    _learnTimeoutMs   = timeoutMs;
    _mode             = LEARNING;

    IrReceiver.resume();
    Serial.print("[IR] 📥 学习模式 | 名称: ");
    Serial.print(_learnPendingName);
    Serial.print(" | 超时 ");
    Serial.print(timeoutMs / 1000);
    Serial.println("s");
    return true;
}

// ============================================================
// cancelLearn
// ============================================================
bool IRManager::cancelLearn()
{
    if (_mode != LEARNING) return false;
    _mode = IDLE;
    Serial.println("[IR] 学习已取消");
    return true;
}

// ============================================================
// findCommandIndex
// ============================================================
int IRManager::findCommandIndex(const String &name) const
{
    for (int i = 0; i < _commandCount; i++)
        if (_commands[i].name == name)
            return i;
    return -1;
}

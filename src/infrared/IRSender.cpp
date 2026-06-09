#include "IRManager.h"
#include "config/Config.h"
#include "IRRemoteTypes.h"

static void irCarrier(uint16_t us)
{
    if (us < 20) return;
    uint32_t end = micros() + us;
    while (micros() < end)
    {
        digitalWrite(PIN_INFRARED_LED, HIGH);
        delayMicroseconds(13);
        digitalWrite(PIN_INFRARED_LED, LOW);
        delayMicroseconds(13);
    }
}

static void irSendRaw(const uint16_t *data, uint16_t len)
{
    Serial.print("[IR] rawData 前5: ");
    for (int i = 0; i < 5 && i < len; i++)
    {
        Serial.print(data[i]);
        Serial.print(" ");
    }
    Serial.println();

    for (uint16_t i = 0; i < len; i++)
    {
        if (i % 2 == 0)
            irCarrier(data[i]);
        else
            delayMicroseconds(data[i]);
    }
    digitalWrite(PIN_INFRARED_LED, LOW);
}

bool IRManager::sendCommand(const String &name)
{
    if (isBusy())
    {
        Serial.println("[IR] ❌ 忙，无法发送");
        return false;
    }

    int idx = findCommandIndex(name);
    if (idx < 0)
    {
        Serial.print("[IR] ❌ 命令不存在: ");
        Serial.println(name);
        return false;
    }

    IRCommand &cmd = _commands[idx];
    if (cmd.rawLen == 0)
    {
        Serial.println("[IR] ❌ 无可发送数据");
        return false;
    }

    _mode = SENDING;
    Serial.print("[IR] 📤 发送: ");
    Serial.print(name);
    Serial.print(" | rawLen=");
    Serial.println(cmd.rawLen);

    irSendRaw(cmd.rawData, cmd.rawLen);
    delayMicroseconds(40000);
    irSendRaw(cmd.rawData, cmd.rawLen);
    _mode = IDLE;
    IrReceiver.resume();
    return true;
}

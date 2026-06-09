#ifndef IR_MANAGER_H
#define IR_MANAGER_H

#include <Arduino.h>
#include "config/IRConfig.h"

// ============================================================
// IRManager - 红外遥控：学习接收 +（后续接上三极管即可发射）
// 用法：
//   IRManager irManager;
//   irManager.begin();
//   irManager.loop();
// ============================================================

struct IRCommand
{
    String   name;
    uint8_t  protocol;
    uint16_t address;     // NEC/Sony 地址
    uint16_t command;     // 命令码
    uint64_t value;       // 原始解码值
    uint16_t bits;
    uint16_t rawLen;
    uint16_t rawData[256];
};

class IRManager
{
public:
    IRManager();

    // 生命周期
    bool begin();
    void loop();

    // 学习
    bool startLearn(const String &name, uint32_t timeoutMs = IR_LEARN_TIMEOUT_MS);
    bool cancelLearn();
    bool isLearning() const { return _mode == LEARNING; }

    // 发送（⚠️ 需要红外发射管 + 三极管电路，目前仅占位）
    bool sendCommand(const String &name);

    // 查询 & 管理
    String getCommandsJson() const;
    bool   deleteCommand(const String &name);
    bool   isBusy() const { return _mode != IDLE; }

    // Blynk 通过静态方法发命令
    static bool sendByName(const String &name);

private:
    enum Mode { IDLE, SENDING, LEARNING };
    Mode _mode;
    static IRManager *_instance;

    IRCommand _commands[IR_MAX_COMMANDS];
    uint8_t   _commandCount;

    // 学习状态
    String   _learnPendingName;
    uint32_t _learnStartMs;
    uint32_t _learnTimeoutMs;

    // 文件读写
    bool loadFromFile();
    bool saveToFile();

    // 查找
    int findCommandIndex(const String &name) const;

    // 从 IrReceiver 捕获原始数据
    void captureReceivedSignal(IRCommand &cmd);
};

#endif

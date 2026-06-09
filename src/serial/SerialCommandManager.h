#ifndef SERIAL_COMMAND_MANAGER_H
#define SERIAL_COMMAND_MANAGER_H

#include <Arduino.h>

class WifiManager;
class IRManager;

// ============================================================
// SerialCommandManager - USB 串口命令控制
// 用法：
//   SerialCommandManager serialCommandManager(wifiManager, irManager);
//   serialCommandManager.begin();
//   serialCommandManager.loop();
// ============================================================
class SerialCommandManager
{
public:
    SerialCommandManager(WifiManager &wifi, IRManager &ir);

    bool begin();
    void loop();

private:
    void handleCommand(String command);
    void printHelp();
    void printStatus();
    void handleIrCommand(const String &args);
    void handleRgbCommand(const String &args);

    WifiManager &_wifi;
    IRManager   &_ir;
    String       _buffer;
};

#endif

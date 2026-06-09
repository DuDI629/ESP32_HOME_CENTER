#ifndef IR_CONFIG_H
#define IR_CONFIG_H

// ============================================================
// 红外遥控配置
// ============================================================

// 硬件引脚
#define IR_RECEIVE_PIN  14       // VS1838B OUT 信号脚

// 学习超时（毫秒）
#define IR_LEARN_TIMEOUT_MS  30000

// 最多存储的命令数
#define IR_MAX_COMMANDS  32

// 命令存储文件（LittleFS）
#define IR_COMMANDS_FILE  "/ir_commands.json"

#endif

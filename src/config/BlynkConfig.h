#ifndef BLYNK_CONFIG_H
#define BLYNK_CONFIG_H

#if __has_include("SecretsConfig.h")
#include "SecretsConfig.h"
#endif

// ============================================================
// Blynk IoT 配置
// 真实 token 放到本地 SecretsConfig.h，不提交到仓库
// ============================================================

#define BLYNK_TEMPLATE_ID   "TMPL6i6t25h3c"
#define BLYNK_TEMPLATE_NAME "HHyun"

#ifndef BLYNK_AUTH_TOKEN
#define BLYNK_AUTH_TOKEN    ""
#endif


// Blynk 重连间隔（毫秒）
#define BLYNK_RECONNECT_MS  5000

#endif

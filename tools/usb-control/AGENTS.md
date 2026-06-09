# AGENTS.md

## 目录用途

USB 本地控制页面。用于电脑通过浏览器 Web Serial API 直接连接 ESP32 的 USB 串口，不依赖 ESP32 与电脑处于同一个网络。

## 结构约定

- `index.html`：单文件控制页，包含 HTML/CSS/JS。
- 不引入构建工具，不添加 npm 依赖。
- 与固件通信只使用串口文本命令，命令格式需与 `SerialCommandManager` 保持一致。
- 页面只运行在本机浏览器，推荐通过 `localhost` 打开，避免 Web Serial 权限限制。


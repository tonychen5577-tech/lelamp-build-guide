# ANSV 3D 数字孪生控制台 (`digital_twin`)

[English](./README.md) | [返回仓库主页](../README.zh-CN.md)

基于 Three.js 的 5-DOF 机器人台灯 **3D 数字孪生实时联动控制台**，支持 `10 Hz` 姿态与 47 颗 WS2812B 彩色体积光柱双向同步、手掰示教录制回放、5 轴实时电流/负载曲线（支持 `自动录` + `CSV` / `1200×420 PNG` 导出）、防撞悬停告警，以及右上角 **`EN / 中文`** 一键切换。

## 快速启动

1. 确保电脑与台灯连接在**同一局域网 / Wi-Fi**。
2. 启动本地静态服务器（请勿直接双击用 `file://` 打开 `twin.html`，浏览器会拦截 `.urdf` / `.stl` 模型加载）：
   - **Windows**：双击本目录的 `start_twin.bat`（或在当前目录运行 `python -m http.server 8088`）。
   - **macOS / Linux**：运行 `python3 -m http.server 8088`。
3. 浏览器打开：
   - 中文界面：`http://localhost:8088/twin.html?lang=zh`
   - 英文界面：`http://localhost:8088/twin.html?lang=en`
   - 指定台灯 IP：`http://localhost:8088/twin.html?ip=192.168.1.105`（也可直接在页面右上角输入框填入台灯 IP 后点击 **`连接真机`**，浏览器会自动记住）。

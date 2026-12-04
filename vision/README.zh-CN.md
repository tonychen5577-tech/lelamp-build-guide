# 视觉交互与手势控制 (`vision/`)

[English](./README.md) | [返回仓库主页](../README.zh-CN.md)

基于 **MediaPipe HandLandmarker + OpenCV + WebSocket** 的台灯隔空手势交互与**指尖追踪照明（“指哪照哪”）**程序。

## 快速启动

1. **注意**：运行前请先在台灯网页端点击 **`停止实时流`**（ESP32-CAM 的 `81` 端口同一时间仅支持 1 路视频流客户端）。
2. 安装依赖：
   ```bash
   pip install -r requirements.txt
   ```
3. 运行（首次运行会自动下载 `hand_landmarker.task` 模型）：
   - **Windows**：双击 `start_gesture.bat`（或运行 `python gesture_control.py --ip 192.168.0.2`）。
   - **使用电脑摄像头测试**：`python gesture_control.py --ip 192.168.0.2 --cam 0`

## 支持的手势

| 手势 | 触发动作 |
| :--- | :--- |
| **🖐 张开手掌（5 指）** | 开启暖白工作照明（`#ffcf8c`） |
| **✊ 握拳（0 指）** | 关闭灯环 |
| **✌️ 剪刀手（2 指）** | 循环切换灯效（`彩虹 → 星闪 → 流星 → 火焰 → 呼吸`） |
| **👍 点赞（竖大拇指）** | 触发 **`点头（yes）`** 互动动作 |
| **☝️ 单指（食指指向）** | **指尖追踪照明**：台灯 `yaw` 与 `wrist` 实时跟着你的指尖转动 |

**快捷键**：`T` 开关指尖追踪 · `F` 上下翻转 · `M` 左右镜像 · `Q` / `ESC` 退出。

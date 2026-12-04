# Vision & Hand Gesture Control (`vision/`)

[中文说明 (Chinese)](./README.zh-CN.md) | [Main Repo](../README.md)

Real-time **Hand Gesture Control & Finger-Tracking Spotlight** for the 5-DOF LeLamp, powered by **MediaPipe HandLandmarker** + **OpenCV** + **WebSocket** (`ws://<ip>/ws`).

## Quick Start

1. **Important**: If you opened **Live Stream** in the lamp's browser Web UI (`http://<ip>/`), click **Stop Stream** first — the ESP32-CAM `:81/stream` server supports 1 active client at a time.
2. Install dependencies:
   ```bash
   pip install -r requirements.txt
   ```
3. Run (`hand_landmarker.task` auto-downloads on first launch):
   - **Windows**: Double-click `start_gesture.bat` (or run `python gesture_control.py --ip 192.168.0.2`).
   - **Local webcam fallback**: `python gesture_control.py --ip 192.168.0.2 --cam 0`

## Supported Gestures

| Gesture | Action |
| :--- | :--- |
| **Open Palm (5 fingers)** | Warm work light ON (`#ffcf8c`) |
| **Fist (0 fingers)** | Light OFF |
| **Peace / Victory (2 fingers)** | Cycle LED effects (`rainbow → sparkle → comet → fire → breathe`) |
| **Thumbs Up** | Trigger **`yes`** nod action |
| **Point (Index finger)** | **Finger-tracking spotlight**: moves `yaw` & `wrist` to follow your fingertip |

**Hotkeys**: `T` toggle finger tracking · `F` vertical flip · `M` horizontal mirror · `Q` / `ESC` quit.

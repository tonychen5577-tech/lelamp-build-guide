# Changelog / 更新日志

All notable firmware, 3D Digital Twin, and hardware documentation updates for **LeLamp (ANSV Edition)** are documented here.

---

## [2026-12-04] Wi-Fi Auto-Reconnect & Vision Gesture Control / Wi-Fi 自动重连与视觉手势交互
- **EN**:
  - Added **`vision/gesture_control.py`** (MediaPipe HandLandmarker + OpenCV + WebSocket): supports 5 gestures (**Open Palm** light ON, **Fist** light OFF, **Peace** cycle LED effects, **Thumbs Up** nod `yes`, **Point** finger-tracking spotlight on `yaw` & `wrist`).
  - Switched AP fallback from `WIFI_AP` to `WIFI_AP_STA` with a non-blocking `15s` `tickWifi()` background poll. Powering on the lamp before the router/hotspot starts (or after a router reboot) now automatically connects to STA, closes the temporary AP, and restarts mDNS (`lamp.local`) without rebooting the lamp.
- **中文**：
  - 新增 **`vision/gesture_control.py`** 隔空手势控制与指尖追踪程序（MediaPipe + OpenCV + WebSocket）：支持 **张手开灯、握拳关灯、剪刀手切灯效、点赞点头、单指追踪照明（指哪照哪）**。
  - 将配网兜底从纯 `WIFI_AP` 改为 **`WIFI_AP_STA` 共存模式** + 每 `15s` 非阻塞后台轮询（`tickWifi()`）。先给台灯通电再开 Wi-Fi、或路由器重启后，无需重启台灯即可自动连回局域网并重建 mDNS。

---

## [2026-12-02] 3D Digital Twin, Live Telemetry & 25 Hz Stall Guard / 3D 数字孪生与实测防撞保护
- **EN**:
  - Extracted standalone **`digital_twin/`** package (`twin.html` with `EN / 中文` toggle, `?lang=en|zh`, `?ip=`, `start_twin.bat`, URDF + 18 STLs, 47-LED per-segment volumetric light cone, and `#288ec4` matte sky-blue finish).
  - Added live 5-axis **Current (`mA`) / Load (`%`)** curve with **`Auto`** motion recording, `CSV` (`time_s` + `timestamp`), and `1200×420 PNG` export.
  - Added **`25 Hz` calibrated stall-hold protection** (`520 mA / 60%` for `75ms`, `700 mA / 72%` instant stop; see [`firmware/STALL_AND_MOTION_CALIBRATION.md`](./firmware/STALL_AND_MOTION_CALIBRATION.md)): gravity-bearing joints (`shoulder/elbow/wrist`) hold pose safely, while non-gravity axes (`yaw/roll`) yield immediately to `0 mA`.
  - Tuned **`bounce`** action (`900ms` centering + `650ms` `94°↔84° / -8°↔+8°`) to eliminate ID1 turntable wobble.
- **中文**：
  - 独立提取 **`digital_twin/`** 3D 数字孪生包（支持中英文界面、`?lang=en|zh`、`?ip=`、`start_twin.bat`、47 颗灯珠逐段彩色体积光柱与哑光天蓝涂装）。
  - 新增 5 轴 **实时电流（`mA`）/ 负载（`%`）曲线**，支持 **`自动录`**、导出带相对时间 `time_s` 的 `CSV` 与 `1200×420` 高清 `PNG`。
  - 新增基于 9 个空载动作实测标定的 **`25 Hz` 防撞保护**（`520 mA / 60%` 持续 `75ms`、`700 mA / 72%` 瞬停，详见 [`firmware/STALL_AND_MOTION_CALIBRATION.md`](./firmware/STALL_AND_MOTION_CALIBRATION.md)）：肩/肘/腕承重轴悬停不砸桌，转盘/滚转非承重轴瞬间泄力至 `0 mA`。
  - 优化 **`bounce`（弹跳）** 节拍与幅度（`900ms` 归中 + `650ms` `94°↔84° / -8°↔+8°`），消除底座 ID1 转盘晃动。

---

## [2026-12-01] Stage 5.1 Firmware & Bilingual Web Console / 示教回放与防砖固件
- **EN**:
  - Replaced `Adafruit_NeoPixel` with native ESP32 `rmtInit` + dirty-frame check in `leds.h`, eliminating 5–6s LED flicker.
  - Added `startSafePark()` before torque-off, 3-boot NVS OTA Safe Mode, `20 Hz` kinesthetic teach recording (up to 2 min in PSRAM) with `50 Hz` Constant-Speed / 1:1 Raw replay, and single-screen 3-column `EN / 中文` Web UI.
- **中文**：
  - `leds.h` 改用 ESP32 原生 RMT 外设驱动 + 脏帧判断，彻底消除 5~6 秒周期性灯珠闪烁。
  - 新增关力矩前安全折叠归位（`startSafePark()`）、开机 3 次异常重启 OTA 安全模式、`20 Hz` 手掰示教录制（PSRAM 最长 2 分钟）与 `50 Hz` 匀速/原速双模式回放，以及一屏三栏中英双语 Web 控制台。

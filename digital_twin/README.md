# ANSV 3D Digital Twin (`digital_twin`)

[中文说明 (Chinese)](./README.zh-CN.md) | [Main Repo](../README.md)

Browser-based Three.js **3D Digital Twin** for the 5-DOF LeLamp robotic lamp, featuring bidirectional WebSocket sync (`10 Hz` telemetry & `47`-LED volumetric light cone), kinesthetic teach-replay, live 5-axis current/load curve with CSV/PNG export, and bilingual **`EN / 中文`** UI.

## Quick Start

1. Make sure your computer and the lamp are on the **same Wi-Fi / LAN**.
2. Start the local HTTP server (do not open `twin.html` via `file://`, as browsers block `fetch()` for `.urdf` / `.stl` files):
   - **Windows**: Double-click `start_twin.bat` (or run `python -m http.server 8088` in this folder).
   - **macOS / Linux**: Run `python3 -m http.server 8088`.
3. Open in browser:
   - English UI: `http://localhost:8088/twin.html?lang=en`
   - Chinese UI: `http://localhost:8088/twin.html?lang=zh`
   - Custom Lamp IP: `http://localhost:8088/twin.html?ip=192.168.1.105` (or enter the IP in the top-right input box and click **Connect**; it is saved in `localStorage`).

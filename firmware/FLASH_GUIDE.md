# ANSV Embodied AI Robotic Lamp Firmware Flashing Guide

[中文版 (Chinese)](./FLASH_GUIDE.zh-CN.md) | [Back to Repo](../README.md)

Target MCU: **AI-Thinker ESP32-CAM** (Partition scheme: `min_spiffs.csv`, dual-slot wireless OTA + 4 MB PSRAM teach-replay buffer).

---

## 1. Pre-Flashing Hardware Wiring

### Option A: ESP32-CAM Programmer Base (Recommended)
1. Seat the ESP32-CAM firmly onto its matching CH340 programmer base.
2. Connect to your PC using a **data-capable Micro-USB cable** (charge-only cables have no `D+/D-` wires and will not enumerate a `COM` port).
3. The programmer base normally pulls `IO0` low automatically. If `esptool` hangs on `Connecting...`, hold the **`IO0`** button, press and release **`RST`**, then release **`IO0`**.

### Option B: Installed in Lamp Head / USB-TTL (CP2102 / CH340) Jumpers
> Disconnect main 12V lamp power or verify common ground first. **Never touch any ESP32 pin with 12V.**

| USB-TTL Pin | ESP32-CAM Pin | Notes |
| :--- | :--- | :--- |
| `5V` | `5V` | Connect to `5V`, **never `3V3`** |
| `GND` | `GND` | Use true `GND` (avoid the corner `GND/R` reset pin) |
| `RXD` | `U0T` (`GPIO1`) | Cross-connect TX/RX |
| `TXD` | `U0R` (`GPIO3`) | Cross-connect TX/RX |
| **Flash Jumper** | **`IO0` ↔ `GND`** | **Short before flashing** to enter bootloader; **remove after flashing** and press `RST` to boot normally |

---

## 2. Method 1: Build & Flash from Source (VS Code + PlatformIO, Developers)

1. Open `firmware/espcam/` in VS Code (with the **PlatformIO IDE** extension installed).
2. Default Wi-Fi settings are in [`include/config.h`](./espcam/include/config.h) (connects to your router first; falls back to AP mode after 15 seconds):
   ```cpp
   #define WIFI_STA_SSID  "ANSV_Lab"    // Default 2.4 GHz router SSID
   #define WIFI_STA_PASS  "ansv2027"    // Default 2.4 GHz router password
   #define WIFI_AP_SSID   "nc-lamp"     // Fallback AP SSID
   #define WIFI_AP_PASS   "nclamp123"   // Fallback AP password
   #define MDNS_NAME      "lamp"        // LAN mDNS host: http://lamp.local
   ```
   - **Zero-edit quick start**: Set a 2.4 GHz router/hotspot to `ANSV_Lab` / `ansv2027`, or wait 15 seconds after boot and connect to the lamp's fallback AP **`nc-lamp`** (password **`nclamp123`**), then open **`http://192.168.4.1`**.
   - **Custom Wi-Fi**: Edit `WIFI_STA_SSID` and `WIFI_STA_PASS` before building.
3. **First wired flash**:
   ```bash
   cd firmware/espcam
   pio run -e espcam -t upload --upload-port COMx   # Replace COMx with your port, e.g. COM6
   ```
4. **Remove the `IO0-GND` jumper and press `RST`**. The serial monitor (`115200` baud) will print the assigned LAN IP (e.g. `192.168.0.2`). Open that IP in a browser to launch the **ANSV Robotic Lamp Web Console**.

---

## 3. Method 2: Wireless OTA Updates (No Disassembly)

Once the initial wired flash is complete, future updates require **no USB/serial cable**:
1. Ensure `upload_port` under `[env:ota]` in [`platformio.ini`](./espcam/platformio.ini) matches the lamp's current IP (e.g. `192.168.0.2`).
2. With your PC and lamp on the same LAN, run:
   ```bash
   cd firmware/espcam
   pio run -e ota -t upload
   ```
3. **3-Boot OTA Safe Mode (Anti-Brick Recovery)**: If a bad firmware crashes and reboots **3 times consecutively within `12 seconds`** of boot, the 3rd boot automatically enters **OTA Safe Mode** (skipping servo and camera initialization, bringing up only Wi-Fi + OTA). Simply run `pio run -e ota -t upload` again to recover wirelessly.

---

## 4. Method 3: Flash Precompiled `.bin` Directly (No Compiler Needed)

Use **Espressif Flash Download Tool** or `esptool` CLI with the build outputs from `.pio/build/espcam/`:

| File | Flash Offset |
| :--- | :--- |
| `bootloader.bin` | `0x1000` |
| `partitions.bin` | `0x8000` |
| `firmware.bin` | `0x10000` |

**One-line `esptool` command** (replace `COMx` with your actual port):
```bash
esptool --chip esp32 --port COMx --baud 460800 write_flash -z \
  0x1000 bootloader.bin \
  0x8000 partitions.bin \
  0x10000 firmware.bin
```
*(Flash settings: `DIO` / `40 MHz` / `4 MB`.)*

---

## 5. Common Flashing Errors
- **`Failed to connect to ESP32: Timed out waiting for packet header`**:
  1. Verify `IO0` is firmly shorted to `GND`;
  2. Check that `U0T` / `U0R` are cross-connected to `RXD` / `TXD`;
  3. Confirm `5V` rail voltage is `>= 4.8 V`, then press `RST` before uploading.
- **No response / refuses to boot after flashing**: Verify you **removed the `IO0-GND` jumper**, then press `RST`.

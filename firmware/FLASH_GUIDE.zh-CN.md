# ANSV 具身智能机器人台灯固件烧录指南

[English](./FLASH_GUIDE.md) | [返回仓库主页](../README.zh-CN.md)

适用主控：**AI-Thinker ESP32-CAM**（分区方案：`min_spiffs.csv`，支持双槽无线 OTA 与 4MB PSRAM 示教缓存）。

---

## 一、 烧录前硬件接线准备

### 情况 A：使用 ESP32-CAM 配套烧录底座（推荐，最简单）
1. 将 ESP32-CAM 直接插到配套烧录底座上；
2. 用 **带数据传输线芯的 Micro-USB 数据线** 连电脑（注意：纯充电线识别不出 COM 口）；
3. 烧录底座一般会自动拉低 `IO0`，若提示等待连接，可按住底座 **`IO0` 按键**不放，短按一次 **`RST` 复位键**后再松开 `IO0`。

### 情况 B：已装入灯头 / 使用 USB-TTL（CP2102 / CH340）杜邦线直连
> 务必确保台灯主电源断开或共地正确，**严禁 12V 碰触 ESP32 引脚**。

| USB-TTL 引脚 | ESP32-CAM 引脚 | 说明 |
| :--- | :--- | :--- |
| `5V` | `5V` | 必须接 `5V`，不要接 `3V3` |
| `GND` | `GND` | 务必接真 `GND`（不要误插旁边的 `GND/R` 复位脚） |
| `RXD` | `U0T`（GPIO1） | 交叉连接 |
| `TXD` | `U0R`（GPIO3） | 交叉连接 |
| **下载跳线** | **`IO0` ↔ `GND`** | **烧录前必须短接**进入下载模式；**烧录完成后必须拔掉**再按 `RST` 才能正常运行 |

---

## 二、 方式 1：源码编译烧录（VS Code + PlatformIO，推荐开发者）

1. 用 VS Code 打开项目目录 `firmware/espcam/`（需安装 **PlatformIO IDE** 插件）。
2. 固件默认内置的 Wi-Fi 配置位于 [include/config.h](espcam/include/config.h)（支持先连路由器，15 秒连不上自动开启自身热点）：
   ```cpp
   #define WIFI_STA_SSID  "ANSV_Lab"    // 默认连接的 2.4GHz 路由器名称
   #define WIFI_STA_PASS  "ansv2027"    // 默认连接的 2.4GHz 路由器密码
   #define WIFI_AP_SSID   "nc-lamp"     // 连不上路由器时自动开启的热点名称
   #define WIFI_AP_PASS   "nclamp123"   // 热点密码
   #define MDNS_NAME      "lamp"        // 局域网 mDNS 域名：http://lamp.local
   ```
   - **免改代码直接用**：把你的 2.4GHz 路由器或手机热点设为 `ANSV_Lab` / `ansv2027` 即可自动接入；若周围没有该网络，开机 15 秒后用手机/电脑直接连接台灯热点 **`nc-lamp`**（密码 **`nclamp123`**），浏览器访问 **`192.168.4.1`**。
   - **如需改连自家 Wi-Fi**：直接修改 `WIFI_STA_SSID` 与 `WIFI_STA_PASS` 后再编译烧录。
3. **首次有线烧录**：
   ```bash
   cd firmware/espcam
   pio run -e espcam -t upload --upload-port COMx   # 将 COMx 替换为实际串口号，如 COM6
   ```
4. **拔掉 `IO0-GND` 跳线并按 `RST` 重启**，串口监视器（波特率 `115200`）会打印分配到的局域网 IP（例如 `192.168.0.2`），浏览器访问该 IP 即可打开 **ANSV 具身智能机器人台灯控制台**。

---

## 三、 方式 2：后续无线 OTA 升级（免拆灯头）

首次有线烧录完成后，后续改代码**无需再接任何串口线**：
1. 确认 [platformio.ini](espcam/platformio.ini) 中 `[env:ota]` 的 `upload_port` 与台灯当前 IP 一致（例如 `192.168.0.2`）。
2. 电脑与台灯处于同一局域网下，执行：
   ```bash
   cd firmware/espcam
   pio run -e ota -t upload
   ```
3. **防变砖自救机制**：如果新固件在开机 `12 秒` 内连续崩溃重启 **3 次**，第 3 次会自动进入 **OTA 安全模式**（跳过舵机与摄像头初始化，仅保留 Wi-Fi 和无线 OTA），此时直接重新执行 `pio run -e ota -t upload` 即可无线救砖。

---

## 四、 方式 3：免编译直接烧录 `.bin`（适合普通复刻用户）

如果不装开发环境，可直接使用 **乐鑫官方烧录工具（Flash Download Tool）** 或 `esptool` 命令行烧录编译产物（位于 `.pio/build/espcam/`）：

| 文件名 | 烧录起始地址（Offset） |
| :--- | :--- |
| `bootloader.bin` | `0x1000` |
| `partitions.bin` | `0x8000` |
| `firmware.bin` | `0x10000` |

**`esptool` 一键命令示例**（将 `COMx` 改为实际串口号）：
```bash
esptool --chip esp32 --port COMx --baud 460800 write_flash -z \
  0x1000 bootloader.bin \
  0x8000 partitions.bin \
  0x10000 firmware.bin
```
*(Flash 参数：`DIO` / `40MHz` / `4MB`。)*

---

## 五、 常见烧录报错速查
- **`Failed to connect to ESP32: Timed out waiting for packet header`**：
  1. 检查 `IO0` 是否确实短接到 `GND`；
  2. 检查 `U0T/U0R` 是否接反；
  3. 确认 ESP32 的 `5V` 引脚有正常供电（电压表实测 ≥ 4.8V），按一下 `RST` 后再点上传。
- **烧完后没反应 / 不进系统**：确认已**拔掉 `IO0-GND` 短接线**，再按一次 `RST` 复位。

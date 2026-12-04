# LeLamp Build Guide (5-DOF Embodied AI Robotic Lamp)

[中文文档 (Chinese)](./README.zh-CN.md) | [Changelog](./CHANGELOG.md) | [Full Illustrated Manual (EN)](https://ansv.net/en/knowledge-base/5dof-robotic-lamp/) | [完整图文专栏 (中文)](https://ansv.net/knowledge-base/5dof-robotic-lamp/)

Step-by-step hardware build guide, verified BOM, wiring diagrams, 3D-printing profiles, and **enhanced ESP32-CAM firmware** for the **5-DOF LeLamp** desktop robotic lamp, derived from the MIT-licensed [`norma-core/norma-core`](https://github.com/norma-core/norma-core).

---

## ✨ What's New (ANSV Enhancements Over Upstream)

- **3D Digital Twin Live Sync (`digital_twin/`)** ([EN Guide](./digital_twin/README.md) | [中文说明](./digital_twin/README.zh-CN.md)): Real-time Three.js URDF/STL twin (`EN / 中文` UI) with `10 Hz` Real→3D pose mirroring, 3D→Real slider teleoperation, **47-LED per-segment volumetric light cone**, X-ray servo view, and one-click `start_twin.bat`.
- **25 Hz Calibrated Stall-Hold Guard & Live Current/Load Curve** ([Calibration Log](./firmware/STALL_AND_MOTION_CALIBRATION.md)): Empirically calibrated from 9 empty-load baseline actions (`520 mA / 60%` 75ms soft trigger, `700 mA / 72%` instant stop). Gravity-bearing joints (`shoulder/elbow/wrist`) hold pose safely without dropping, while non-gravity axes (`yaw/roll`) yield to `0 mA` immediately. Supports `Auto` motion recording to `CSV` and `1200×420 PNG`.
- **Teach-by-Hand 2-Minute Trajectory Replay** ([Chapter 5.1](https://ansv.net/en/knowledge-base/5dof-robotic-lamp/05-hand-teaching-replay-and-ota-safemode/)): Put all 5 servos in torque-off mode, pose the lamp manually, record at 20 Hz for up to 2 minutes, and play back in **Constant-Speed Smooth** or **1:1 Original-Speed** mode (`0.5×–2.0×`, loop, script export with WS2812B lighting).
- **Single-Screen Bilingual Web Console (`EN / 中文`)**: Zero-scroll 3-column UI combining WS2812B lighting scenes, 5-axis sliders, 8-column live servo telemetry, vision stream, and teach-replay controls.
- **3-Boot OTA Safe Mode**: Automatically enters minimal Wi-Fi + OTA recovery mode after 3 consecutive boot crashes within 12 seconds so sealed lamp heads never require teardown.
- **Ready-to-Build Hardware Package**: 17 STL parts ([`stl/`](./stl/)), 6-plate Voron 2.4 / OrcaSlicer project ([`slicing/lamp-voron24-pla.3mf`](./slicing/lamp-voron24-pla.3mf)), verified BOM ledger ([`ANSV-LeLamp-BOM.xlsx`](./bom/ANSV-LeLamp-BOM.xlsx)), and bilingual [`FLASH_GUIDE`](./firmware/FLASH_GUIDE.md).

![ANSV 3D Digital Twin Live Sync Demo](./diagrams/digital_twin_demo.gif)

![ANSV 3D Digital Twin Console (EN)](./diagrams/3d_twin_en.png)

![ANSV Embodied AI Robotic Lamp Web Console (EN)](./diagrams/web_ui_en.png)

---

## Why This Repo?

The upstream `norma-core` repository provides the firmware source and STL files, but builders often get stuck on undocumented hardware details during bench testing and assembly:
- USB-C PD 12V trigger boards dropping to **9V** on phone chargers without a `12V⎓3A` PDO profile
- Adjustable `MP1584EN` buck converters drifting to 12V under vibration (must use **fixed 5V** resistor-divider version)
- Feetech `STS3215` default **1,000,000 (1M)** baud rate vs. FD software default `115200` timeout
- `CH340` downloader `DTR/RTS` holding `IO0` low when serial monitor is open
- Avoiding the corner **`GND/R`** pin on ESP32-CAM (holds MCU in reset with flash LED stuck on) and **`IO14` vs `IO4`** miswiring

This repository organizes all verified diagrams, BOM notes, and future `.3mf` slicing profiles, Web UI improvements, and vision tracking experiments in one place.

---

## Repository Structure

```text
lelamp-build-guide/
├── README.md                      # Project overview (English)
├── README.zh-CN.md                # Project overview (Chinese)
├── start_twin.bat                 # One-click Windows launcher for 3D Digital Twin
├── digital_twin/                  # Standalone Three.js 3D Digital Twin (EN / ZH UI, URDF + 18 STLs)
├── bom/
│   ├── bom-checklist.md           # Verified BOM, unit prices & procurement pitfalls
│   └── ANSV-LeLamp-BOM.xlsx       # Complete purchase ledger (net unit vs. full kit)
├── diagrams/                      # High-readability ZH & EN vector wiring/SOP diagrams
├── docs/bench-debug-checklist.md  # Quick bench test & troubleshooting reference
├── stl/                           # 17 3D-printable STL structural parts (MIT derived)
├── slicing/                       # Voron 2.4 / OrcaSlicer .3mf profiles (lamp-voron24-pla.3mf)
├── firmware/
│   ├── FLASH_GUIDE.md             # Wiring, PlatformIO, OTA safe mode & esptool SOP (EN)
│   ├── FLASH_GUIDE.zh-CN.md       # Flashing & recovery guide (Chinese)
│   └── espcam/                    # ESP32-CAM bilingual Web UI & teach-replay firmware
└── vision/                        # Future OpenCV / edge vision tracking experiments
```

---

## Full Illustrated Handbook (ansv.net)

| Phase | Chapter | Link |
| :---: | :--- | :--- |
| **1.1** | System Architecture: Serial Bus Servos & Embodied Interaction | [Read EN](https://ansv.net/en/knowledge-base/5dof-robotic-lamp/01-system-architecture/) |
| **1.2** | Power & Control Topology: Half-Duplex Bus & Type-C PD 12V | [Read EN](https://ansv.net/en/knowledge-base/5dof-robotic-lamp/01b-power-and-control-topology/) |
| **1.3** | 5-DOF Kinematics & Workspace: Joint Roles, Reach & Ticks | [Read EN](https://ansv.net/en/knowledge-base/5dof-robotic-lamp/01c-5dof-kinematics-and-workspace/) |
| **2.1** | ¥878 Net Unit BOM & ¥1,168 Full-Kit Auxiliaries Log | [Read EN](https://ansv.net/en/knowledge-base/5dof-robotic-lamp/02-bom-selection-and-pitfalls/) |
| **2.2** | Why a 65° Short Lens and 1:345 Gear Ratio? | [Read EN](https://ansv.net/en/knowledge-base/5dof-robotic-lamp/02b-lens-fov-and-gear-ratio/) |
| **3.1** | Voron 2.4 Plate Layout & Polymaker Matte PLA Printing | [Read EN](https://ansv.net/en/knowledge-base/5dof-robotic-lamp/03-3d-printing-and-slicing-troubleshooting/) |
| **3.2** | SolidWorks CAD Mod, Load Tiering & M2 Fastener Pitfalls | [Read EN](https://ansv.net/en/knowledge-base/5dof-robotic-lamp/03b-custom-cad-and-structural-design/) |
| **4.1** | Pre-Assembly: FD Servo ID Flashing, 2047 Centering & Bus Test | [Read EN](https://ansv.net/en/knowledge-base/5dof-robotic-lamp/04b-servo-id-calibration-and-power-on-test/) |
| **4.2** | ESP32-CAM Firmware, 5V Buck, WS2812B & Bench Integration | [Read EN](https://ansv.net/en/knowledge-base/5dof-robotic-lamp/04c-esp32-firmware-and-servo-driver/) |
| **4.3** | Full Assembly, Concealed Routing, 100 mm Loop & Zero Calibration | [Read EN](https://ansv.net/en/knowledge-base/5dof-robotic-lamp/04-arm-wiring-assembly-and-calibration/) |
| **5.1** | Teach-by-Hand 2-Min Replay, Bilingual Web UI & OTA Safe Mode | [Read EN](https://ansv.net/en/knowledge-base/5dof-robotic-lamp/05-hand-teaching-replay-and-ota-safemode/) |

---

## Quick Preview: Architecture & ESP32-CAM Wiring

![5-DOF System Architecture](./diagrams/fig01-system-architecture-en.svg)

![ESP32-CAM Pinout Wiring & Five Bench Debug Cases](./diagrams/fig43-05-esp32-wiring-and-debugging-cases-en.svg)

---

## Credits & License

- **Upstream Hardware & Firmware**: [`norma-core/norma-core`](https://github.com/norma-core/norma-core)
- **Feetech FD Debug Tool & CH341SER Driver**: Official Gitee [`ftservo/fddebug`](https://gitee.com/ftservo/fddebug)
- **Author**: Tony Chen (ANSV — Actuator Numerical Simulation & Validation · [ansv.net](https://ansv.net/))
- **License**: Documentation and diagrams in this repository are licensed under [MIT](./LICENSE).

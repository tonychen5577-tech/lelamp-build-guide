# ESP32-CAM Firmware & Bilingual Web Console

- **Flashing & Recovery Guides**: [English (`FLASH_GUIDE.md`)](./FLASH_GUIDE.md) | [中文指南 (`FLASH_GUIDE.zh-CN.md`)](./FLASH_GUIDE.zh-CN.md)
- **Source Code**: [`espcam/`](./espcam/) (PlatformIO project based on [`norma-core/norma-core`](https://github.com/norma-core/norma-core))

## Key Enhancements (Stage 5.1)
1. **Teach-by-Hand 2-Minute Trajectory Replay**: 20 Hz torque-off recording up to 2 minutes with Constant-Speed Smooth and 1:1 Original-Speed replay (`0.5×`–`2.0×`, loop, script export).
2. **Bilingual EN / ZH Single-Screen Web UI**: Zero-scroll 3-column layout integrating WS2812B lighting scenes, 5-axis sliders, 8-column live servo telemetry, vision stream, and teach-replay controls.
3. **3-Boot OTA Safe Mode**: Automatically enters minimal Wi-Fi + OTA recovery mode after 3 consecutive boot crashes within 12 seconds so sealed lamp heads never require teardown.

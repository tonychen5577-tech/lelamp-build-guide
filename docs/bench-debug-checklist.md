# Bench Debugging & Pre-Assembly Checklist

## 1. Servo ID Programming (FD Software)
- Official tool & `CH341SER` driver: https://gitee.com/ftservo/fddebug
- **Connect 1 servo at a time** (factory default is `ID 1` on all 5 units).
- Set FD software baud rate to **`1000000` (1M)** (`115200` will always time out).
- In `Program` tab: edit Address `5 (ID)` to `1..5` and click `Save`. Do not change baud rate or click `Midpoint Calibrate`.
- In `Debug` tab: enable `Torque Output`, set Target `2047`, click `Set`. Leave metal horns off until 3D-printed arms are ready; stick ID labels on the flat bottom face of each servo.
- Chain all 5 servos (`1 -> 2 -> 3 -> 4 -> 5`) and verify all 5 respond at `12.0V` before assembly.

## 2. ESP32-CAM & Full Bench Integration
- **Micro-USB cable**: Must have `D+/D-` data wires (power-only cables will not enumerate `COMx`).
- **DTR/RTS lockup**: Opening a PC serial monitor pulls `IO0` low via CH340 `DTR/RTS`. Power the downloader base from a standalone **5V wall adapter** to boot normally into AP `nc-lamp` (`192.168.4.1`).
- **Waveshare jumpers**: Move both yellow jumpers from `B` to **`A` (UART)** before connecting to ESP32-CAM.
- **Avoid corner `GND/R`**: Connect Waveshare `GND` to the true `GND` pin between `IO0` and `VCC` (grounding `GND/R` holds the MCU in reset with the flash LED stuck on).
- **UART pins**: `IO14` = TXD (orange), `IO15` = RXD (red). Do not misplug `IO14` into adjacent `IO4`.
- **Startup `Torque off`**: Firmware boots with torque disabled for safety; toggle yellow `Torque on` to test motion, and toggle back to `Torque off` before unplugging 12V.

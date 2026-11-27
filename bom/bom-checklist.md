# Verified BOM & Procurement Checklist

Total real-world electronics + optics spend: **¥741.57** (net single-unit electronics cost excluding spare parts & optional URT-2 debugger: **~¥660**).
Note: Requires an external 65W+ GaN USB-C PD charger that **explicitly supports `12V⎓3A` output** (not included in the ¥741.57 total).

| # | Item | Exact Spec / Model | Unit Price | Qty | Subtotal | Notes |
| :---: | :--- | :--- | :---: | :---: | :---: | :--- |
| 01 | Serial Bus Servo | Feetech STS3215 (12V / 30 kg·cm / 1:345) | ¥110.00 | 5 | ¥550.00 | Includes metal horns & 15 cm cables |
| 02 | Main Controller | ESP32-CAM + OV2640 65° short lens + base | ¥45.00 | 1 | ¥45.00 | Remove downloader base before assembly |
| 03 | Bus Adapter | Waveshare Bus Servo Adapter (A) V1.1 | ¥24.48 | 1 | ¥24.48 | Mounted in lamp head (`A` mode for UART) |
| 04 | USB Debugger | Feetech FE-URT2-C001 | ¥39.03 | 1 | ¥39.03 | Optional (Waveshare `B` mode also works) |
| 05 | LED Strip | WS2812B 5V 144 LED/m (white PCB, IP20) | ¥45.00 | 1 m | ¥45.00 | Uses ~46–48 LEDs (~333 mm) |
| 06 | Extension Cables | 5264-3P 26 cm double-ended black cable | ¥2.30 | 5 | ¥11.50 | Check pinout polarity before powering on |
| 07 | PD Trigger | PDC004-PD-12V (fixed 12V bare board) | ¥3.22 | 3 | ¥9.66 | Uses 1; avoid adjustable DIP-switch boards |
| 08 | DC-DC Buck | Mini MP1584EN (fixed 5V resistor version) | ¥1.67 | 3 | ¥5.01 | Uses 1; **never buy potentiometer version** |
| 09 | Damping Resistor | 330 Ω 1% metal film (1/6 W) | ¥1.89 | 1 pack | ¥1.89 | Uses 1 in series with WS2812B `DIN` |
| 10 | Diffuser Disc | Ø108.5 mm milky-white frosted acrylic | ~¥10.00 | 1 set | ~¥10.00 | 1 solid + 1 with Ø14 mm camera cutout |

## Critical Procurement Rules
1. **PD Charger**: Must list `12V⎓3A` on the nameplate; standard phone PD chargers without 12V will negotiate 9V.
2. **MP1584EN**: Must be the **fixed 5V** surface-mount resistor version—potentiometer versions can open-circuit under arm vibration and pass 12V straight into the ESP32-CAM.
3. **5264-3P Cables**: Always compare connector key orientation and wire order side-by-side with the stock 15 cm Feetech cable before powering on.

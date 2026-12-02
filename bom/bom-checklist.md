# Verified BOM & Procurement Checklist

- **Full Excel Ledger**: [`ANSV-LeLamp-BOM.xlsx`](./ANSV-LeLamp-BOM.xlsx)
- **Single-Unit Net Core Materials**: **¥877.97** (5 servos, ESP32-CAM, Waveshare adapter, LED strip, power modules, 65W PD charger, custom acrylic, ballast bolts, and one 1 kg PLA spool—excluding 3D-printing service fees)
- **From-Scratch Full-Kit Spend**: **¥1,167.67** (complete out-of-pocket total incl. shipping, spares, `FE-URT2`, Micro-USB data cable, heat-shrink, M2 pan-head screws, screwdrivers, deburring kit, and hot-glue gun)

| # | Item | Exact Spec / Model | Unit Price | Qty | Subtotal | Net Unit | Notes |
| :---: | :--- | :--- | :---: | :---: | :---: | :---: | :--- |
| 01 | Serial Bus Servo | Feetech STS3215 (12V / 30 kg·cm / 1:345) | ¥110.00 | 5 | ¥550.00 | ¥550.00 | Includes metal horns, `M3×6` screws & 15 cm cables |
| 02 | Main Controller | ESP32-CAM + OV2640 65° short lens + base | ¥50.20 | 1 | ¥50.20 | ¥50.20 | Remove downloader base before assembly |
| 03 | Bus Adapter | Waveshare Bus Servo Adapter (A) | ¥30.48 | 1 | ¥30.48 | ¥30.48 | Mounted in lamp head (`A` mode for UART) |
| 04 | USB Debugger | Feetech FE-URT2-C001 | ¥40.00 | 1 | ¥40.00 | ¥0.00 | Optional reusable tool (Waveshare `B` mode saves ¥40) |
| 05 | LED Strip | WS2812B 5V 144 LED/m (white PCB, IP20) | ¥45.00 | 1 m | ¥45.00 | ¥45.00 | 333 mm (~47 LEDs) used; full 1 m budgeted |
| 06 | Extension Cables | 5264-3P 26 cm double-ended black cable | ¥2.30 | 5 | ¥11.50 | ¥6.90 | 3–4 used; verify pinout polarity before power-on |
| 07 | PD Trigger | PDC004-PD-12V (fixed 12V bare board) | ¥3.22 | 3 | ¥9.66 | ¥3.22 | 1 used; avoid adjustable DIP-switch boards |
| 08 | DC-DC Buck | Mini MP1584EN (fixed 5V resistor version) | ¥1.67 | 3 | ¥5.01 | ¥1.67 | 1 used; **never buy potentiometer version** |
| 09 | Damping Resistor | 330 Ω 1% metal film (1/6 W) | ¥1.89 | 1 pack | ¥1.89 | ¥0.02 | 1 used in series with WS2812B `DIN` |
| 10 | Diffuser Disc | Ø108.5 mm milky-white frosted acrylic | ¥10.00 | 2 pcs | ¥10.00 | ¥10.00 | 1 solid + 1 with Ø14 mm camera cutout |
| 11 | 3D Filament | Polymaker Matte Sky Blue PLA (1 kg) | ¥69.00 | 1 spool | ¥69.00 | ¥69.00 | `647.19 g` net / `~850 g` actual (excl. print fee) |
| 12 | Power Brick | 65W+ Type-C GaN PD charger (with cable) | ¥79.80 | 1 | ¥79.80 | ¥79.80 | Must list `12V⎓3A` PDO on nameplate |
| 13 | Base Ballast | M16×70 hex bolts ×3 + nuts ×6–15 (~585 g) | ¥31.68 | 1 set | ¥31.68 | ¥31.68 | Incl. shipping; prevents tipping |
| 14 | DuPont Jumpers | 2.54 mm 10–15 cm F-F ribbon pack | ¥10.00 | 1 pack | ¥10.00 | ¥10.00 | 3–4 used between ESP32-CAM & Waveshare |
| 15 | Data Cable | Micro-USB data cable (D+/D- wired) | ¥14.15 | 1 | ¥14.15 | ¥0.00 | Bench flashing only |
| 16 | Heat-Shrink | Assorted box (Φ1.5–5 mm) | ¥24.80 | 1 box | ¥24.80 | ¥2.00 | Insulates `PDC004`, `MP1584` & `330 Ω` joints |
| 17 | Fasteners | M2×6/M2×8 pan-head self-tappers + M3×6/M3×8 | ¥27.70 | 1 batch | ¥27.70 | ¥27.70 | `23× M2×6` + `4× M3×8` + `35× M3×6` (with servos); **no countersunk M2** |
| 18 | Screwdrivers | Precision PH1/PH2 + hex bit set | ¥49.90 | 1 set | ¥49.90 | ¥0.00 | Reusable tool |
| 19 | Finishing Kit | 3D-print deburring & file set | ¥79.00 | 1 set | ¥79.00 | ¥0.00 | Reusable tool |
| 20 | Hot-Glue Gun | Low-temp hot-glue gun + sticks | ¥17.90 | 1 set | ¥17.90 | ¥0.00 | Reusable tool |

## Critical Procurement Rules
1. **PD Charger**: Must list `12V⎓3A` on the nameplate; standard phone PD chargers without 12V will negotiate 9V.
2. **MP1584EN**: Must be the **fixed 5V** surface-mount resistor version—potentiometer versions can open-circuit under arm vibration and pass 12V straight into the ESP32-CAM.
3. **M2 Self-Tapping Screws**: Must be **pan-head (round-head)**; conical countersunk screws split thin PLA walls.
4. **5264-3P Cables**: Always compare connector key orientation and wire order side-by-side with the stock 15 cm Feetech cable before powering on.

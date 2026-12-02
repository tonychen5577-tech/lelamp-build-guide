# 3D Printing & Slicing Profiles

- **OrcaSlicer Project**: [`lamp-voron24-pla.3mf`](./lamp-voron24-pla.3mf) (6-plate schedule for Voron 2.4 300×300 mm + cool plate)
- **STL Parts**: [`../stl/`](../stl/) (17 parts derived from MIT-licensed [`norma-core/norma-core`](https://github.com/norma-core/norma-core), with custom recessed `VOSO` engraving on Plate 5's `turntable_tower`)

## Verified Baseline (Polymaker Matte Sky Blue PLA)
- **Net Finished Mass (16 parts)**: `647.19 g` (`~850 g` actual spool consumption including supports, brims, and calibration prints)
- **Temperatures**: `215 °C` nozzle all layers / `45 °C` cool plate all layers, fan OFF for first 2–3 layers
- **Extrusion**: Flow `0.94–0.95`, Max volumetric speed `15 mm³/s`, PA `0.032`, Outer brim only (`5 mm`)
- **Strength Tiers**:
  - Load-bearing joints (`turntable_tower_VOSO`, `link_x2`, `neck_x1`): **4 walls + 25% Cubic infill**
  - Enclosures & shade (`shade_x1`, `base_cup_x1`, etc.): **3 walls + 15% infill**
- **Full Walkthrough**: [3.1 Printing & Troubleshooting](https://ansv.net/en/knowledge-base/5dof-robotic-lamp/03-3d-printing-and-slicing-troubleshooting/) | [3.2 CAD Mod & Mechanics](https://ansv.net/en/knowledge-base/5dof-robotic-lamp/03b-custom-cad-and-structural-design/)

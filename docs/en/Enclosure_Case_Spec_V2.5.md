# Enclosure Design Specification (Solid `.STEP` & `.STL`)
## Haydon Kerk 43F4K & SMC Metering Pump (Closed-Loop V3.4 · V2.5)

> **Status:** `RELEASED (V2.5)` — All physical print-fit dimensions finalized: FDM shrinkage compensation (`0.4 mm` nozzle) applied to Case 2, and **`XL4015 HW-64`** diagonal hole pitch updated from `32.5` → **`34.7 mm`** (`19.0 × 34.7 mm`, center-to-center diagonal **`39.56 mm`** / inner-edge **`36.56 mm`**) to match measured hardware.  
> **CAD Kernel:** `Build123d 0.12.0` + `OpenCASCADE 7.9.3.1.1` (parametric source: [build_case_solid.py](../../build_case_solid.py)).

> [!NOTE]
> Translated from the original Vietnamese archive [`Thiet_ke_Vo_Hop_Case_Spec.md`](../../Thiet_ke_Vo_Hop_Case_Spec.md).

---

## 1. Deliverable Files

| File | Format | Purpose |
| :--- | :--- | :--- |
| [Case_Bom_Dinh_Luong_Solid.step](../../Case_Bom_Dinh_Luong_Solid.step) | Solid `.STEP` (3 bodies) | Direct parametric editing in **Autodesk Fusion 360** (pure B-Rep, zero mesh triangles) |
| [Case_Bom_Dinh_Luong_Assembly_Check.step](../../Case_Bom_Dinh_Luong_Assembly_Check.step) | Solid `.STEP` (assembly) | Assembly with internal component mockups for clearance verification |
| [STL_Case_1_Hop_Tren.stl](../../STL_Case_1_Hop_Tren.stl) | `.STL` (`54.0 × 74.6 × 77.2 mm`) | Part 1 — Open-top **Upper Motor Housing** (pre-oriented with flat `Z=75` rim on bed) |
| [STL_Case_2_Than_Duoi_Console.stl](../../STL_Case_2_Than_Duoi_Console.stl) | `.STL` (`144.1 × 74.6 × 70.0 mm`) | Part 2 — **Lower Console Body** with `45°` face (**+5 mm tall** for `44 mm` LEDs, **0% support**) |
| [STL_Case_3_Nap_Day.stl](../../STL_Case_3_Nap_Day.stl) | `.STL` (`144.1 × 74.6 × 12.0 mm`) | Part 3 — Magnetic **Bottom Service Lid** + **14 PCB standoffs** (4× `9.0 mm` M2 PCB + 2 diagonal XL4015, **0% support**) |
| [build_case_solid.py](../../build_case_solid.py) | Python (`Build123d`) | All key dimensions live in the `PARAMS` dict at the top of the file |

---

## 2. Overall Envelope (Flush with OEM `54.0 × 74.6 mm` Steel Plate)

- **Assembled Dimensions:** **`144.1 × 74.6 × 148.0 mm`** (`X:[-92.0, +52.1]`, `Y:[-72.6, +2.0]`, `Z:[-73.0, +75.0]`).
- **All 3 parts fit inside the `180 × 180 × 180 mm` build volume of the Bambu Lab A1 mini.**

| Part | Plastic Volume (`mm³`) | Bounding Box (`mm`) | Wall Thickness (`p50` / `p01`) | Key Features |
| :--- | :---: | :---: | :---: | :--- |
| **`Upper_Motor_Housing`** | `51 947` | `54.0 × 74.6 × 77.2` | `2.0` / `1.50 mm` | **Open top at `Z=+75.0`** (OEM steel plate acts as lid); exact **`54.0 × 74.6 mm`** footprint & 3 OEM steel standoff sleeves `(3.2,-3.2)`, `(45.3,-3.2)`, `(10.2,-67.8)` with `Ø7.6 × 6.1 mm` bottom pockets; `72.5 mm` inner height; 2 separated cable holes (`Ø14` power at `(32.0,-51.5)`, `Ø9` I2C at `(16.5,-22.0)`); `2.2 mm` bottom alignment lip + 4 magnet pockets `Ø5.2 × 2.2 mm` |
| **`Lower_Console_Body`** | `74 595` | `144.1 × 74.6 × 70.0` | `2.2` / `1.40 mm` | **Flush `74.6 mm` width**, extended `-X` to `-92.0 mm`, **`70.0 mm` tall** to clear two `NXD-211` LEDs (`31 + 13 mm`); **`45°` sloped face**: upper row `[OLED window 25.1×17.4 + 25.2×27.5 pocket, hot-glued]` (`u=48.0`) & `[2× NXD-211 LEDs Ø9.8 / rear step Ø12.1, 1.1 mm lip]` (`u=56.5, v=±24.0`), lower row `[E-STOP 14.05×14.05, 1.50 mm plate]` & `[EC11 Ø7.4]`; rear wall: **`DC-005` rectangular `9.5×11.5 mm`** (`11.5×13.5` bevel) at `(-7.5, -18.0)` + **`USB-C` Nano at `(-35.3, -43.7)`**; 4 top + 6 bottom magnet pockets |
| **`Bottom_Service_Lid`** | `33 312` | `144.1 × 74.6 × 12.0` | `3.0` / `1.70 mm` | `3.0 mm` flat plate (`0.8 mm` solid floor under 6 magnet pockets); `2.2 mm` lip notched around magnet bosses; **14 flat standoffs across 3 zones**: `4×6` PCB (**4× M2 `9.0 mm` tall**, `Ø1.75 mm` pilot), `A4988` (4× `3.5 mm`), `MOSFET` (4× `3.5 mm`), `XL4015 HW-64` (**2 diagonal `19.0 × 34.7 mm`**, center-to-center `39.56 mm`, `3.5 mm`, `Ø5.6 / Ø2.6 mm`); 5 intake slots under `A4988`; 4 rubber foot pockets `Ø10.4 × 1.0 mm` |

---

## 3. Assembly Hardware BOM

| Item | Spec / Size | Qty | Location |
| :--- | :--- | :---: | :--- |
| **Neodymium disc magnets** | **`Ø5 × 2 mm`** (N35/N52) | **20** | `4 pairs` (8 pcs) Part 1 ↔ Part 2 + `6 pairs` (12 pcs) Part 2 ↔ Part 3 *(verify N↔S attraction, dab of CA glue)* |
| **`4×6 cm PCB` screws** | **M2**, `6–8 mm` long | 4 | **4 standoffs `9.0 mm` tall**, `Ø5.2 mm` OD, `Ø1.75 mm` pilot |
| **`XL4015` screws** | M2.5 (or M3 self-tap), `6–8 mm` long | **2** | **2 diagonal standoffs** (`19.0 × 34.7 mm`, c-to-c `39.56 mm` / inner-edge `36.56 mm`), `3.5 mm` tall, `Ø5.6 mm` OD, `Ø2.6 mm` pilot |
| **`A4988 Shield` screws** | M3 self-tap, `6–8 mm` long | 4 | `3.5 mm` standoffs, `Ø2.8 mm` pilot |
| **`MOSFET` module screws** | M2 / M2.5 self-tap, `6 mm` long | 4 | `3.5 mm` standoffs, `Ø2.3 mm` pilot |
| **Rubber feet pads** | Round `Ø10 × 2 mm` (3M tape) | 4 | `Ø10.4 × 1.0 mm` pockets under Part 3 |

---

## 4. OpenCASCADE B-Rep, Collision & DFM Verification

- **B-Rep & Mesh:** `3/3` valid solids (`invalid_solid_count = 0`), `watertight = True`, `manifold = True`, `boundary_half_edges = 0`.
- **Enclosure self-overlaps:** `case_overlaps = []` (**`0.000 mm³`**).
- **Mockup component overlaps:** `mockup_overlaps = []` (**`0.000 mm³`**).
- **Measured internal clearances inside Case 2 (OpenCASCADE):**
  - `LED_L (44 mm incl. solder/wires)` → `A4988`: **`+1.82 mm`** *(route wire sideways)*.
  - `LED_R (44 mm incl. solder/wires)` → `MOSFET`: **`+9.82 mm`**.
  - `LED_L / LED_R` → `4×6 cm PCB`: **`+21.39 mm`**.
  - `4×6 cm PCB (raised on 9.0 mm standoffs)` → `DC-005`: **`+22.06 mm`**.
- **Measured clearance of `STL_3_Motor_Clamp_Mount.stl` inside `50.0 × 70.6 mm` cavity (Part 1):**
  - `rot=0°`, center `(25.1, -38.5)`: `P1 = +2.53 mm`, `P2 = +3.08 mm`, `P3 = +3.07 mm`; inner walls `[+1.50, +1.50, +3.85, +10.25] mm`.
  - `rot=180°`, center `(25.1, -35.3)`: `P1 = +8.75 mm`, `P2 = +8.86 mm`, `P3 = +4.37 mm`; inner walls `[+1.50, +1.50, +7.05, +7.05] mm`.
- **FDM DFM (`nozzle = 0.4 mm`):**
  - `sharp_slivers`: **PASS** (`0` slivers across all 3 parts).
  - `wall_thickness`: **PASS** on all 3 parts.
  - `overhangs`: Part 2 **`1.00%` (PASS)**, Part 3 **PASS**, Part 1 **`6.07%`** *(interior `Z=2.5` deck when printed rim-down — use light Tree Support in Bambu Studio)*.

---

## 5. Recommended Print Settings (Bambu Lab A1 mini)

- **Material:** **PETG** (recommended) or **PLA+**.
- **Slicer:** `0.20mm Standard` *(use `0.16mm Optimal` for Part 2)*, **`4 walls`**, **`20% Gyroid`** infill.
- **Supports:**
  - `STL_Case_2_Than_Duoi_Console.stl`: **OFF**.
  - `STL_Case_3_Nap_Day.stl`: **OFF**.
  - `STL_Case_1_Hop_Tren.stl`: **Tree Support (Auto)** inside the cavity to support the `Z=2.5` deck.

# System Design Summary (Master Summary)
## Haydon Kerk 43F4K & SMC Metering Pump Assembly (Closed-Loop V3.4 · Solid Enclosure V2.5)

> **Last Updated:** 2026-12-23  
> **Mechanical Status:** `RELEASED (V2.5)` — Parametric **B-Rep Solid `.STEP`** generated with **`Build123d 0.12.0` + `OpenCASCADE 7.9.3.1.1`**, **0 overlaps**, **20/20 magnet pockets OK**, **3/3 watertight `.STL` files** sized for **Bambu Lab A1 mini**.  
> **Electronics / Firmware Status:** `V3.4` hardware / `V4.1 Pro` firmware (standalone `Arduino Nano V3` + closed-loop `AS5600` + `OLED GM009605` + `EC11` + `E-STOP` + optional dual `NXD-211 12V` status LEDs).

> [!NOTE]
> Translated from the original Vietnamese archive [`Tong_Hop_Thiet_Ke_He_Thong.md`](../../Tong_Hop_Thiet_Ke_He_Thong.md). For V4.1 Pro firmware pin assignments (`A0/A1` LEDs, `VIN` power note, and `D9` freed), also refer to [`Firmware_V4_Pro_EN.ino`](../../Firmware_V4_Pro_EN/Firmware_V4_Pro_EN.ino).

---

## 1. System Architecture Overview

```mermaid
flowchart TB
    STEEL["OEM Steel Plate (54.0 × 74.6 mm) + Diaphragm Chamber + SMC 24V Valve (acts as top lid)"]
    C1["CASE 1 — Upper_Motor_Housing (54.0 × 74.6 × 77.2 mm)<br/>• Open top at Z=+75.0 (sealed by OEM steel plate)<br/>• Houses 43F4K Motor + STL_1/2/3 + AS5600 Encoder<br/>• 4 bottom magnet pockets Ø5.2×2.2 + 2 EMI-separated cable holes"]
    C2["CASE 2 — Lower_Console_Body (144.1 × 74.6 × 70.0 mm)<br/>• 45° sloped face: [Green LED] [OLED 25.1×17.4] [Red LED] / [E-STOP] [EC11]<br/>• Rear wall: DC-005 (9.5×11.5) + USB-C cutout (12.5×7.5, Z=-43.7)<br/>• 4 top + 6 bottom magnet pockets + 5×2 side exhaust vents"]
    C3["CASE 3 — Bottom_Service_Lid (144.1 × 74.6 × 12.0 mm)<br/>• 3.0 mm bottom plate + 2.2 mm alignment lip + 6 top magnet pockets<br/>• 14 PCB standoffs in 3 flat zones: 4×6 cm Perfboard (4×M2, 9 mm), A4988, MOSFET, XL4015 (2 diagonal)<br/>• 5 intake vents under A4988 + 4 rubber foot pockets Ø10.4×1.0"]

    STEEL --> C1 -->|"4 magnet pairs Ø5×2 mm"| C2 -->|"6 magnet pairs Ø5×2 mm"| C3
```

### Core Hardware Stack
- **Linear Actuator:** `Ametek Haydon Kerk 43F4K` (`42.3 × 42.3 × 34.0 mm`, 4-wire bipolar: Red pair & Blue/Green pair, *Non-captive* leadscrew).
- **Microfluidic Valve:** `SMC LVM095R-5C-Q` (`24VDC`, 3-port diaphragm isolation: `3 NO` suction, `2 COM` pump chamber, `1 NC` discharge).
- **Closed-Loop `AS5600` Encoder Mechanism:**
  - `STL_1_Screw_Tip_Cap.stl` (`Ø8.4 × 5.5 mm`, `Ø4.15 mm` bore) — caps the leadscrew tip.
  - `STL_2_Lever_Arm.stl` (`21.2 × 10.0 × 5.0 mm`) — lever arm carrying the `Ø4.4 mm` diametric magnet & `Ø4.8 mm` return spring seat.
  - `STL_3_Motor_Clamp_Mount.stl` (`47.0 × 56.5 × 32.5 mm`) — H-shaped clamp framing the motor body & `AS5600` breakout.
- **Controller & Power Modules:** `Arduino Nano V3` (ATmega328P, USB-C) on **`40 × 60 mm`** perfboard · **`A4988`** driver + expansion shield (`42 × 42 mm`) · **`XL4015 HW-64`** buck converter (`24V → 5.00V` / `7.5V` logic rail, **`24.0 × 54.0 mm`**) · Opto-isolated **`MOSFET`** module (`34 × 17 mm`) · **`OLED GM009605`** · **`E-STOP`** (Cherry MX mechanical switch) · **`EC11`** rotary encoder · **`2× NXD-211 12V`** indicator lamps (Green/Red) · **`DC-005`** barrel jack.

---

## 2. Three-Piece Solid Enclosure Specification (V2.5 — B-Rep)

- **Assembled Outer Envelope:** **`144.1 × 74.6 × 148.0 mm`** (`X:[-92.0, +52.1]`, `Y:[-72.6, +2.0]`, `Z:[-73.0, +75.0]`).
- **All 3 parts fit inside the `180 × 180 × 180 mm` build volume of the Bambu Lab A1 mini.**
- **Coordinate Datums:** `Z = 0.0` (Case 1 ↔ Case 2 seam) · `Z = -70.0` (Case 2 ↔ Case 3 seam) · `Z = -73.0` (exterior bottom face).

### 2.1. Case 1 — `Upper_Motor_Housing` (`54.0 × 74.6 × 77.2 mm`, `51 760 mm³`)
- **Matches OEM steel plate footprint `54.0 × 74.6 mm`** (`X:[-1.9, +52.1]`, `Y:[-72.6, +2.0]`), **`2.0 mm`** wall thickness (inner cavity **`50.0 × 70.6 × 72.5 mm`**), **fully open top at `Z = +75.0`** so the OEM steel plate forms the top cover.
- **3 OEM steel standoff sleeves:** `(3.20, -3.20)`, `(45.30, -3.20)`, `(10.20, -67.80)` — `Ø9.4 mm` OD, `Ø6.40 mm` through-bore, `Ø7.60 × 6.10 mm` bottom counterbore (`Z:[0, 6.1]`).
- **Bottom alignment lip:** `2.2 mm` tall, `1.8 mm` wall, `0.25 mm` slip clearance per side inside Case 2's top cutout (`X:[7.5, 42.5]`, `Y:[-62.0, -8.5]`).
- **4 downward-facing magnet pockets `Ø5.20 × 2.20 mm` at `Z = 0.0`:** `(47.0, -14.0)`, `(47.0, -64.0)`, `(2.5, -53.0)`, `(2.5, -18.0)`.
- **2 separated cable pass-throughs (EMI separation):**
  - Power bundle (4 motor leads + 2 valve leads): currently `Ø14.0 mm` at `(32.0, -51.5)`.
  - `AS5600` signal bundle (5 I2C wires): currently `Ø9.0 mm` at `(16.5, -22.0)`.
  - > **Pre-print note when using `JST XH2.54` housings:** enlarge in Fusion 360 before printing:
    > - **Left hole (5P JST Encoder):** slot **`17.5 × 8.0 mm`** *(or widen to **`Ø17.5–18.0 mm`**)*.
    > - **Right hole (4P JST Motor + 2 valve wires):** slot **`16.0 × 9.0 mm`** *(or widen to **`Ø16.0 mm`**, shifting center inward `1.5–2 mm` to clear the alignment lip)*.

### 2.2. Case 2 — `Lower_Console_Body` (`144.1 × 74.6 × 70.0 mm`, `74 595 mm³`)
- **Flush side width `74.6 mm`**, **`2.2 mm`** wall (`inner Y:[-70.4, -0.2]`, `inner X:[-89.8, +49.9]`), extended forward along `-X` to `-92.0 mm`, **`70.0 mm` tall** (raised `+5 mm` so `44 mm` `NXD-211` LEDs clear the `A4988` board).
- **`45°` sloped control face** (from `(-92, -50)` up to `(-42, 0)`, slant length `70.71 mm`, pre-compensated **`+0.4–0.5 mm`** for FDM shrinkage):

| Component | Position (`u` along slope, `v` lateral from center) | Cutout & Pocket Dimensions (V2.5) | Assembly Notes |
| :--- | :---: | :--- | :--- |
| **`OLED GM009605`** | `u = 48.0, v = 0.0` | Window **`25.1 × 17.4 mm`** · Front bezel recess `27.2 × 19.5 × 0.5 mm` *(1.4 mm rib)* · Rear PCB pocket **`25.2 × 27.5 × 4.2 mm`** + solder slot `14.0 × 5.0 mm` | PCB `24.7 × 27.0 mm`, glass `24.7 × 17.0 mm`, secured cleanly with **hot glue** (no front screws) |
| **`2× NXD-211 12V LEDs`** | `u = 56.5, v = ±24.0` | Through-hole **`Ø9.8 mm`** · Rear step **`Ø12.1 mm`** · Front lip **`1.1 mm`** | `Ø9.4` dome protrudes `3 mm`, `Ø11.7` body, `31 mm` length + `13 mm` soldered leads |
| **`E-STOP` (Cherry MX)** | `u = 18.5, v = -17.0` | Square cutout **`14.05 × 14.05 mm`** · Plate thickness **`1.50 mm`** · Keycap recess `20.4 × 20.4 × 0.7 mm` | Snap-fit clicks firmly like a keyboard switch plate (do not widen!) |
| **`EC11` Rotary Encoder** | `u = 18.5, v = +17.0` | Thread bore **`Ø7.4 mm`** · Knob recess `Ø21.0 × 0.8 mm` · Anti-rotation slot `3.2 × 1.8 mm` | `+0.4 mm` compensates circular hole sag on the `45°` slope |

- **Rear wall (`+X = 52.1 mm`):**
  - **`DC-005` 24V jack** at `(Y = -7.5, Z = -18.0)`: **rectangular `9.5 × 11.5 mm`** (`+0.5 mm` over `9×11` body), outer bevel recess `11.5 × 13.5 × 0.6 mm`, internal support pocket `9.5 × 11.5 × 13.0 mm` with `45°` self-supporting gusset for inverted printing.
  - **`USB-C` Arduino Nano** at `(Y = -35.3, Z = -43.7)`: rounded slot **`12.5 × 7.5 mm`** + plug-collar recess `15.8 × 10.6 × 0.8 mm` *(matches caliper measurement `21.3 + 5.0 = 26.3 mm` from Case 3 inner deck)*.
- **Ventilation & service access:** `5×2` vertical exhaust slots (`2.6 × 16.0 mm`) on both side walls at `X ∈ [-54, -28], Z = -49.0`; discreet pry notch along the bottom rear seam.
- **Magnets:** 4 top pockets (`Z = 0.0`, upward) mating Case 1 + 6 bottom pockets (`Z = -70.0`, downward) at `(47.0, -3.8)`, `(47.0, -66.8)`, `(-15.0, -3.8)`, `(-15.0, -66.8)`, `(-87.0, -3.8)`, `(-87.0, -66.8)`.

### 2.3. Case 3 — `Bottom_Service_Lid` (`144.1 × 74.6 × 12.0 mm`, `33 312 mm³`)
- **`3.0 mm`** flat bottom plate (leaving **`0.8 mm`** solid skin beneath the 6 upward `2.2 mm` magnet pockets at `Z = -70.0`), `2.2 mm` alignment lip notched around magnet bosses.
- **14 PCB standoffs laid out flat across 3 zones (no board stacking, zero magnet conflicts):**

| Board | Center `(X, Y)` mm | Board Size | Pattern & Pitch | Height | Standoff OD / Pilot ID | Fastener |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| **`4×6 cm Perfboard` (Nano)** | `(+18.0, -35.3)` | `60 × 40 mm` | 4 corners (`55.0 × 35.0 mm`) | **`9.0 mm`** | `Ø5.2 / Ø1.75 mm` | **M2** |
| **`A4988 Shield`** | `(-40.5, -44.0)` | `42 × 42 mm` | 4 corners (`36.0 × 36.0 mm`) | `3.5 mm` | `Ø6.2 / Ø2.8 mm` | M3 self-tap |
| **`MOSFET` (SMC valve)** | `(-39.0, -11.5)` | `34 × 17 mm` | 4 corners (`29.0 × 12.0 mm`) | `3.5 mm` | `Ø5.4 / Ø2.3 mm` | M2 / M2.5 |
| **`XL4015 HW-64`** | `(-75.0, -35.3)` | **`24 × 54 mm`** *(vertical Y)* | **2 diagonal (`19.0 × 34.7 mm`)** *(center-center `39.56 mm` / inner-edge `36.56 mm`)* | `3.5 mm` | `Ø5.6 / Ø2.6 mm` | M2.5 / M3 |

- **Ventilation & feet:** 5 bottom intake slots (`2.8 × 26.0 mm`) directly below `A4988`; 4 rubber foot recesses `Ø10.4 × 1.0 mm` at `(36.0, -10.0)`, `(36.0, -60.6)`, `(-76.0, -10.0)`, `(-76.0, -60.6)`.

---

## 3. Collision & Clearance Verification (V2.5)

- **B-Rep & Mesh:** `3/3` valid solids (`invalid_solid_count = 0`), all **3 printable `.STL` files are `watertight = True`, `is_volume = True`**.
- **Overlaps:** `case_overlaps = []` (**`0.000 mm³`**) · `mockup_overlaps = []` (**`0.000 mm³`** across all 12 component mockups).
- **Magnet Pockets:** **`magnet_pocket_check: 20 / 20 PASS`** (`failed: []`).

### Measured Internal Clearances (OpenCASCADE & Real Mesh)

| Check Pair | Measured Clearance | Note |
| :--- | :---: | :--- |
| **`STL_1_Screw_Tip_Cap`** → Case 1 floor (`72.5 mm`) | **`+27.0 mm` static / `+12.0 mm` retracted `+15 mm`** | Dab of light adhesive secures cap when mounted inverted |
| **`STL_2_Lever_Arm`** → Case 1 floor (`72.5 mm`) | **`+20.8 mm` static / `+11.9 mm` at `45°`** | Clear throughout full travel |
| **`STL_3_Motor_Clamp_Mount`** → Case 1 floor | **`+11.1 mm`** | `rot=0°`: `P1=+2.53`, `P2=+3.08`, `P3=+3.07 mm`; walls `[+1.50,+1.50,+3.85,+10.25] mm` |
| **`AS5600` + header pins** → Case 1 floor | **`+7.25 mm`** *(right-angle solder **`~+14 mm`**)* | Fold ribbon wires upward toward the bottom hole before closing |
| **`LED_L` (`44 mm` incl. wires)** → `A4988` | **`+1.82 mm`** | Gently bend leads sideways after soldering |
| **`LED_R` (`44 mm` incl. wires)** → `MOSFET` | **`+9.82 mm`** | Ample clearance |
| **`LED_L / LED_R`** → `4×6 cm PCB` | **`+21.39 mm`** | Ample clearance |
| **`4×6 cm PCB` (`9.0 mm` M2 standoffs)** → `DC-005` | **`+22.06 mm`** | Ample clearance |

---

## 4. Electrical & Arduino Nano V3 Pinout Summary (V3.4 / V4.1 Pro)

| Nano V3 Pin | Net / Function | Destination | Technical Note |
| :--- | :--- | :--- | :--- |
| **`D2`** | `STEP` | `A4988` Shield – Yellow row middle | Step pulse (`MS1=MS2=MS3=OFF`, Full-Step) |
| **`~D3`** | `DIR` | `A4988` Shield – Yellow row right | Up/down direction |
| **`D4`** | `EN` | `A4988` Shield – Yellow row left | `LOW` = hold torque, `HIGH` = disable/cool |
| **`~D5`** (PWM) | `VALVE` | `J3` – MOSFET driving 24V SMC valve | Mandatory flyback diode `≥ 40V` / `1N4007` |
| **`~D6, D7, D8`** | `EC_A, EC_B, EC_SW` | `J6` – `EC11` rotary encoder | `INPUT_PULLUP` |
| **`~D10`** | `ESTOP` | `J8` – Cherry MX mechanical E-STOP | `D9` freed (replaced by `AS5600`) |
| **`A0, A1`** | `Green LED, Red LED` | `J10` – 2× `NXD-211 12V` lamps | Via `2× NPN` (`S8050/2N2222`) + `R3/R4 680Ω 1/2W` |
| **`A4, A5`** | `I2C_SDA, I2C_SCL` | Shared `J4` (`OLED`) & `J5` (`AS5600`) | `AS5600 = 0x36`, `OLED = 0x3C` |
| **`3V3`** | `+3.3V` rail | **`J5` – `AS5600` VCC** | **ONLY supply 3.3V to `AS5600`** |
| **`+5V` / `VIN`** | Logic power | `XL4015 OUT+` *(via **`JP_5V`** for 5V)* | **Unplug `JP_5V` when flashing via USB-C** *(V4.1 firmware recommends `7.5V` into `VIN`)* |
| **`GND`** | Common `GND` | Star Ground to 24V PSU negative | Separate high-current ground from OLED/I2C ground |

> **4 Mandatory Electrical Safety Rules:**
> 1. **`OLED GM009605 v4.3`** has reversed pin order: **`1: GND — 2: VDD (+5V) — 3: SCK (A5) — 4: SDA (A4)`**.
> 2. **`D_FLYBACK` (`≥ 40V` Schottky or `1N4007`)**: silver band (`Cathode`) to **`OUT+ (+24V)`** directly at the SMC valve coil.
> 3. **Calibrate `XL4015` unloaded with a multimeter** before connecting logic (`5.00V` if feeding `+5V` via `JP_5V`, or `7.3–7.6V` if feeding `VIN`).
> 4. **Keep `24V` off the `4×6 cm` perfboard** (route `24V` directly to `A4988`, `XL4015`, valve `MOSFET`, and the `680Ω` resistors for the two `NXD-211` lamps).

---

## 5. Mechanical Hardware & Fastener BOM

| Item | Spec / Size | Qty | Notes |
| :--- | :--- | :---: | :--- |
| **Neodymium disc magnets** | **`Ø5 × 2 mm`** (N35/N52) | **20** | `4 pairs` Case 1↔2 + `6 pairs` Case 2↔3 *(mark N↔S polarity before gluing)* |
| **`4×6 cm PCB` screws** | **M2 × 6–8 mm** | 4 | `9.0 mm` standoffs, `Ø1.75 mm` pilot |
| **`A4988 Shield` screws** | M3 self-tap × `6–8 mm` | 4 | `3.5 mm` standoffs, `Ø2.8 mm` pilot |
| **`MOSFET` screws** | M2 / M2.5 × `6 mm` | 4 | `3.5 mm` standoffs, `Ø2.3 mm` pilot |
| **`XL4015 HW-64` screws** | M2.5 / M3 × `6–8 mm` | **2** | 2 diagonal standoffs `19.0 × 34.7 mm`, `Ø2.6 mm` pilot |
| **Rubber feet pads** | Round `Ø10 × 2 mm` (3M tape) | 4 | `Ø10.4 × 1.0 mm` pockets under Case 3 |
| **Hex F–F standoffs *(optional)*** | **`25 mm`** length (matching OEM steel threads) | 3 | Only if rigidly bolting Case 1 all the way to `Z=0` |

---

## 6. 3D Printing Guide (Bambu Lab A1 mini) & Assembly Tips

- **Material:** **PETG** *(recommended for thermal margin near `A4988` & motor)* or **PLA+**.
- **Slicer settings:** **`0.20mm Standard`** *(`0.16mm Optimal` recommended for Case 2's `45°` face)*, **`4 walls`**, **`20% Gyroid`** infill.
- **Orientation & Supports:**
  - `STL_Case_1_Hop_Tren.stl`: open rim `Z=75` flat on build plate → light internal **Tree Support (Auto)** for the `Z=2.5` deck *(widen the 2 cable holes for JST 4P/5P before printing if not yet edited)*.
  - `STL_Case_2_Than_Duoi_Console.stl`: top face `Z=0` flat on build plate → **Support `OFF`** (`1.00%` overhang).
  - `STL_Case_3_Nap_Day.stl`: bottom face flat on build plate → **Support `OFF`**.
- **Bench assembly notes:**
  - If reusing an already-printed **Case 3 V2.2** (upper `XL4015` hole short by `2.2 mm`): fasten the lower screw tightly and secure the upper corner with **hot glue** or foam double-sided tape (avoid CA glue near OLED glass).
  - After using **CA / superglue** on magnets, **air out the enclosure completely** before installing the OLED to prevent white fogging.
  - Fold the `AS5600` ribbon cable straight toward the Case 1 bottom pass-through before closing.
  - When operating inverted, add a tiny drop of glue to retain `STL_1_Screw_Tip_Cap` on the leadscrew tip.
- **Exporting 3 separate `.3mf` bodies from Fusion 360:** right-click root → `Save As Mesh` → `Format: 3MF` → `Structure: One File Per Body` (or export combined and use `Split → To Objects` in Bambu Studio).

---

## 7. Project File Index

| Group | File | Description |
| :--- | :--- | :--- |
| **Solid Enclosure & CAD Code** | [build_case_solid.py](../../build_case_solid.py) | Parametric Build123d script (edit `PARAMS` dict) |
| | [Case_Bom_Dinh_Luong_Solid.step](../../Case_Bom_Dinh_Luong_Solid.step) | 3-body B-Rep solid STEP for Fusion 360 |
| | [Case_Bom_Dinh_Luong_Assembly_Check.step](../../Case_Bom_Dinh_Luong_Assembly_Check.step) | Assembly STEP with 12 component mockups |
| | [STL_Case_1_Hop_Tren.stl](../../STL_Case_1_Hop_Tren.stl) · [STL_Case_2_Than_Duoi_Console.stl](../../STL_Case_2_Than_Duoi_Console.stl) · [STL_Case_3_Nap_Day.stl](../../STL_Case_3_Nap_Day.stl) | 3 watertight STLs ready for Bambu Lab A1 mini |
| | [Case_Bom_Dinh_Luong_Solid_views.png](../../Case_Bom_Dinh_Luong_Solid_views.png) · [Case_Bom_Dinh_Luong_Solid_section_views.png](../../Case_Bom_Dinh_Luong_Solid_section_views.png) | 4-view & quarter cross-section renders |
| **`AS5600` Encoder Mechanics** | [STL_1_Screw_Tip_Cap.stl](../../STL_1_Screw_Tip_Cap.stl) · [STL_2_Lever_Arm.stl](../../STL_2_Lever_Arm.stl) · [STL_3_Motor_Clamp_Mount.stl](../../STL_3_Motor_Clamp_Mount.stl) | 3 printed encoder parts |
| | [AS5600_MotorClamp_V3.glb](../../AS5600_MotorClamp_V3.glb) · [AS5600_MotorClamp_V3.blend](../../AS5600_MotorClamp_V3.blend) | Encoder & motor assembly models |
| **Electronics & Schematics** | [Schematic_PCB_Module_V3.svg](../../Schematic_PCB_Module_V3.svg) | `4×6 cm` perfboard solder map (30-pin Nano V3 layout) |
| | [Schematic_LED_12V_Option.svg](../../Schematic_LED_12V_Option.svg) | Optional dual `NXD-211 12V` LED wiring via `J10` |
| | [Schematic_Wiring_Checklist.md](./Schematic_Wiring_Checklist.md) | Pin-to-pin wiring & ERC checklist |
| **Firmware & Build Logs** | [Firmware_V4_Pro_EN.ino](../../Firmware_V4_Pro_EN/Firmware_V4_Pro_EN.ino) · [Firmware_V4_Pro_Official.ino](../../Firmware_V4_Pro_Official/Firmware_V4_Pro_Official.ino) | Arduino Nano V3 firmware V4.1 Pro (EN & VI) |
| | [Enclosure_Case_Spec_V2.5.md](./Enclosure_Case_Spec_V2.5.md) · [Hardware_Build_Log.md](./Hardware_Build_Log.md) | V2.5 enclosure spec & original hydraulic build log |

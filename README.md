<p align="center">
  <img src="./assets/readme-hero.svg" alt="Haydon Kerk 43F4K & SMC Precision Dosing Pump Assembly" width="100%">
</p>

<p align="center">
  <b>English</b> · <a href="./README.vi.md">Tiếng Việt</a>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Firmware-V4.1_Pro-10B981?style=flat-square" alt="Firmware V4.1 Pro">
  <img src="https://img.shields.io/badge/Enclosure-V2.5_Solid_B--Rep-3B79B8?style=flat-square" alt="Enclosure V2.5 Solid B-Rep">
  <img src="https://img.shields.io/badge/CAD-Build123d_%2B_OpenCASCADE-B8533E?style=flat-square" alt="Build123d + OpenCASCADE">
  <img src="https://img.shields.io/badge/MCU-Arduino_Nano_V3-2A9D8F?style=flat-square" alt="Arduino Nano V3">
  <img src="https://img.shields.io/badge/Print-Bambu_Lab_A1_mini-475569?style=flat-square" alt="Bambu Lab A1 mini">
</p>

<p align="center">
  <a href="#system-overview">Overview</a> ·
  <a href="#open-engineering-questions--feedback-wanted-v5">Feedback Wanted (V5)</a> ·
  <a href="#mechanical-design--v25-solid-enclosure">Mechanical CAD</a> ·
  <a href="#electronics-emc-hardening--pinout">Electrical &amp; EMC</a> ·
  <a href="#firmware-v41-pro">Firmware V4.1 Pro</a> ·
  <a href="#3d-printing--bom">3D Printing &amp; BOM</a> ·
  <a href="#project-structure">Project Structure</a>
</p>

---

> [!NOTE]
> **Built to Learn & Invite Engineering Critique**  
> This repository is **not** pitched as a finished commercial kit. It is an open hardware engineering notebook documenting real trade-offs across **microfluidics, EMC/solenoid noise, closed-loop sensing, code-CAD (`Build123d`), and 8-bit firmware** — published to gather honest feedback and improve **V5**.  
> Spot a flaw or have a better approach? **[Open an Engineering Feedback Issue →](https://github.com/juakev1n/Haydon-Kerk-SMC-Dosing-Pump-Assembly/issues/new?template=engineering-feedback.md)**

---

## System Overview

A standalone **closed-loop precision metering & dosing pump** combining an **Ametek Haydon Kerk 43F4K** non-captive linear stepper actuator, a 3-port **SMC LVM095R-5C-Q (24VDC)** diaphragm isolation valve, and an **AS5600 12-bit magnetic angle encoder** on a 3D-printed lever arm. Control runs directly on an **Arduino Nano V3** with a **GM009605 OLED**, **EC11** rotary encoder, Cherry MX **E-STOP**, and optional dual **NXD-211 12V** status indicators.

| Assembled Envelope | B-Rep Collision Check | Magnetic Seams | Print-Ready STLs |
| :---: | :---: | :---: | :---: |
| **`144.1 × 74.6 × 148.0 mm`** | **`0.000 mm³`** | **`20 / 20 PASS`** | **`3 / 3 Watertight`** |
| Fits inside `180³ mm` A1 mini | 0 overlaps across 12 mockups | `Ø5 × 2 mm` Neodymium (N35/N52) | Verified `is_volume = True` |

```mermaid
flowchart TB
    STEEL["OEM Steel Plate (54.0 × 74.6 mm) + Oil Diaphragm Chamber + SMC 24V Valve"]
    C1["Case 1 · Upper_Motor_Housing (54.0 × 74.6 × 77.2 mm)<br/>43F4K Motor · AS5600 Lever (STL_1/2/3) · 2 EMI-separated wire holes"]
    C2["Case 2 · Lower_Console_Body (144.1 × 74.6 × 70.0 mm)<br/>45° Panel: OLED + 2× NXD-211 LEDs + E-STOP + EC11 · Rear: DC-005 + USB-C"]
    C3["Case 3 · Bottom_Service_Lid (144.1 × 74.6 × 12.0 mm)<br/>14 flat standoffs: 4×6 cm Perfboard (Nano) · A4988 · MOSFET · XL4015 HW-64"]

    MCU["Arduino Nano V3 · Firmware V4.1 Pro<br/>50 kHz I2C + 25 ms Timeout + 9-Clock Recovery + EEPROM Auto-Calib"]

    STEEL --> C1
    C1 -->|"4 magnet pairs Ø5×2 mm"| C2
    C2 -->|"6 magnet pairs Ø5×2 mm"| C3
    MCU -.->|"STEP/DIR/EN + MOSFET"| C1
    C1 -.->|"AS5600 (0x36) · 3.3V"| MCU
    C2 -.->|"OLED (0x3C) · EC11 · E-STOP"| MCU
```

---

## Open Engineering Questions & Feedback Wanted (V5)

These are the exact trade-offs I am currently questioning before freezing **V5**. Any datasheet pointers, war stories, or harsh critiques are genuinely welcome in [Issues](https://github.com/juakev1n/Haydon-Kerk-SMC-Dosing-Pump-Assembly/issues/new?template=engineering-feedback.md)!

| Area | Current V4.1 / V2.5 Choice | What I Want to Learn / Challenge for V5 |
| :--- | :--- | :--- |
| **Electrical / EMC** | `3.3V` AS5600 + `5V` OLED sharing `A4/A5` I2C without a level shifter; single `1N4007` flyback on the 24V SMC coil; software `50 kHz` I2C + 9-clock SCL recovery + SSD1306 register locking | Should V5 add a `BSS138` level shifter, split the buses, or upgrade coil suppression to TVS + RC snubber? |
| **Mechatronics / Kinematics** | 3D-printed lever arm (`STL_2_Lever_Arm`) converting linear leadscrew travel to `~34.5°` AS5600 rotation with a scalar `stepsPerDeg` | Is `arcsin` nonlinearity significant at `0.25 mL/stroke` (worth a LUT?), and how do you eliminate FDM/spring hysteresis? |
| **Fluidics / Sealing** | Rebuilt diaphragm chamber filled with sewing machine oil + **X'traseal Gray RTV Silicone**, leaving expansion headroom to avoid hydraulic lock | What fluid (silicone oil vs mineral oil) and degassing method keeps micro-bubbles from creeping back over months? |
| **Mechanical / DFM** | `20× Ø5×2 mm` Neodymium magnetic seams holding Case 1↔2↔3 together next to a full-step linear stepper | Will magnetic seams hold up under continuous stepper vibration, or should V5 move to captive M3 heat-set inserts? |
| **Firmware / Driver** | ATmega328P + `A4988` (Full-Step, `Vref = 0.35–0.45V`) + AS5600 closed-loop trim + 10-stroke gravimetric calibration | Is `TMC2209` (UART/StealthChop) worth adding to V5, or would upgrading to ESP32/STM32 just over-engineer it? |

---

## Mechanical Design & V2.5 Solid Enclosure

The 3-piece enclosure is authored entirely as **parametric B-Rep solids (`.STEP`)** in **`Build123d 0.12.0` + `OpenCASCADE 7.9.3.1.1`** ([build_case_solid.py](./build_case_solid.py)) so every cutout, standoff, and magnet pocket can be edited from a single `PARAMS` dictionary and re-checked for `0.000 mm³` interference before printing.

<table align="center">
  <tr>
    <td align="center" width="50%">
      <img src="./Case_Bom_Dinh_Luong_Solid_views.png" alt="4-view orthographic and isometric render of V2.5 solid enclosure" width="100%">
      <br><sub><b>4-View Orthographic &amp; Isometric</b> — Solid B-Rep V2.5</sub>
    </td>
    <td align="center" width="50%">
      <img src="./Case_Bom_Dinh_Luong_Solid_section_views.png" alt="Quarter cross-section render checking internal clearances" width="100%">
      <br><sub><b>Quarter Cross-Section</b> — Standoffs &amp; magnet pocket check</sub>
    </td>
  </tr>
</table>

### Three-Piece Enclosure Summary

| Part | Size (`mm`) | Volume | Highlights & Verified Clearances |
| :--- | :---: | :---: | :--- |
| **`Case 1` — `Upper_Motor_Housing`** | `54.0 × 74.6 × 77.2` | `51 760 mm³` | Flush with OEM steel plate (`Z=+75.0` open top), 3 steel standoff sleeves (`Ø9.4 / Ø6.4 mm`), 4 bottom magnet pockets, 2 EMI-separated cable holes (power / I2C). `STL_1` clearance: `+27.0 mm` static / `+12.0 mm` full retract. |
| **`Case 2` — `Lower_Console_Body`** | `144.1 × 74.6 × 70.0` | `74 595 mm³` | **`45°` sloped control face** with FDM compensation (`OLED 25.1×17.4`, `NXD-211 Ø9.8`, `E-STOP 14.05×14.05`, `EC11 Ø7.4`). Rear wall: `DC-005 (9.5×11.5)` & `USB-C (12.5×7.5)`. `5×2` side exhaust vents. |
| **`Case 3` — `Bottom_Service_Lid`** | `144.1 × 74.6 × 12.0` | `33 312 mm³` | `3.0 mm` base plate, `2.2 mm` lip, 6 top magnet pockets, 14 flat standoffs across 3 zones (`4×6` PCB M2 `9.0 mm`, `A4988`, `MOSFET`, `XL4015` 2 diagonal), 5 intake vents & 4 rubber foot recesses (`Ø10.4×1.0 mm`). |

### `AS5600` Closed-Loop Encoder Linkage

- **[STL_1_Screw_Tip_Cap.stl](./STL_1_Screw_Tip_Cap.stl)** (`Ø8.4 × 5.5 mm`, `Ø4.15 mm` bore): Cap over the non-captive leadscrew tip.
- **[STL_2_Lever_Arm.stl](./STL_2_Lever_Arm.stl)** (`21.2 × 10.0 × 5.0 mm`): Lever arm carrying the `Ø4.4 mm` magnet & `Ø4.8 mm` return spring seat.
- **[STL_3_Motor_Clamp_Mount.stl](./STL_3_Motor_Clamp_Mount.stl)** (`47.0 × 56.5 × 32.5 mm`): H-frame clamp embracing the `43F4K` motor & `AS5600` breakout.
- Source assemblies: [AS5600_MotorClamp_V3.blend](./AS5600_MotorClamp_V3.blend) · [AS5600_MotorClamp_V3.glb](./AS5600_MotorClamp_V3.glb).

---

## Electronics, EMC Hardening & Pinout

Official pin mapping shared across the **KiCad / `4×6 cm` perfboard** layout and **[Firmware_V4_Pro_EN.ino](./Firmware_V4_Pro_EN/Firmware_V4_Pro_EN.ino)** / **[Firmware_V4_Pro_Official.ino](./Firmware_V4_Pro_Official/Firmware_V4_Pro_Official.ino)**:

| Nano V3 Pin | Signal | Destination | Engineering Note |
| :--- | :--- | :--- | :--- |
| **`D2`** | `STEP` | `A4988` Shield – `STEP` | Full-step (`MS1=MS2=MS3=OFF`, `Vref = 0.35–0.45V`) |
| **`D3`** | `DIR` | `A4988` Shield – `DIR` | `HIGH` = push / angle down, `LOW` = retract |
| **`D4`** | `EN` | `A4988` Shield – `EN` | `LOW` = enable hold, `HIGH` = release/cool |
| **`D5`** *(PWM)* | `VALVE` | `J3` – MOSFET (`24V` SMC valve) | `HIGH` = discharge `1-NC`, `LOW` = suction `3-NO` |
| **`D6 / D7 / D8`** | `EC_A / EC_B / SW` | `J6` – `EC11` rotary encoder | `INPUT_PULLUP`, `120 µs` glitch filter / `25 ms` debounce |
| **`D9`** | *(Unassigned)* | — | Legacy limit switch removed in favor of `AS5600` |
| **`D10`** | `ESTOP` | `J8` – Cherry MX E-STOP switch | `INPUT_PULLUP`, active-LOW, `50 µs` spike filter |
| **`A0 / A1`** | `LED_GREEN / RED` | `J10` – 2× `NXD-211 12V` lamps | Green solid OK · Red `2 Hz` blink on alarm (via NPN + `680Ω 1/2W`) |
| **`A4 / A5`** | `I2C SDA / SCL` | Shared `OLED (0x3C)` & `AS5600 (0x36)` | Forced `50 kHz`, `25 ms` timeout, `9-clock SCL` bus recovery |
| **`3V3`** | `+3.3V` | `J5` – `AS5600 VCC` | **ONLY `3.3V` for `AS5600` (`R1 = 0Ω`)** |
| **`VIN` / `+5V`** | Logic supply | `XL4015 HW-64` buck | V4.1 recommends **`7.5V` into `VIN`** (or `5.00V` via `JP_5V` unplugged during USB flashing) |
| **`GND`** | Common `GND` | Star Ground to `24V` PSU negative | Keep high-current return separate from OLED/I2C ground |

> [!CAUTION]
> **4 Mandatory Electrical Safety Rules Before Power-Up:**
> 1. **`OLED GM009605 v4.3`** has a reversed header: **`1: GND — 2: VDD (+5V) — 3: SCK (A5) — 4: SDA (A4)`**.
> 2. **`AS5600`** must be powered strictly at **`3.3V`** from the Nano `3V3` pin — **never `5V`**.
> 3. **Flyback diode `1N4007`** (or Schottky `≥ 40V`) across the `24V` SMC valve coil is mandatory: **silver band (`Cathode`) → `+24V`**, unmarked end → `LOAD`.
> 4. **Keep `24V` off the `4×6 cm` perfboard**, and always calibrate **`XL4015`** unloaded with a multimeter before connecting logic (`7.3–7.6V` to `VIN`, or `5.00V` via `JP_5V` with the jumper pulled before USB-C flashing).

<details>
<summary><b>View Full Schematic &amp; Wiring Diagrams (SVG)</b></summary>

<br>

**Full Internal Enclosure Wiring Diagram:**
<p align="center"><img src="./So_do_Di_Day_Full_Trong_Hop.svg" alt="Full internal enclosure wiring diagram" width="100%"></p>

**`4×6 cm` Perfboard Layout (Schematic V3):**
<p align="center"><img src="./Schematic_PCB_Module_V3.svg" alt="Schematic PCB Module V3" width="100%"></p>

**Optional Dual `NXD-211 12V` Indicator Wiring (`J10`):**
<p align="center"><img src="./Schematic_LED_12V_Option.svg" alt="Schematic LED 12V Option" width="100%"></p>

**KiCad Schematic Preview:**
<p align="center"><img src="./Cum_Bom_Dinh_Luong_Schematic_Preview.svg" alt="KiCad Schematic Preview" width="100%"></p>

</details>

---

## Firmware V4.1 Pro

- **English UI / Serial / Comments:** **[Firmware_V4_Pro_EN/Firmware_V4_Pro_EN.ino](./Firmware_V4_Pro_EN/Firmware_V4_Pro_EN.ino)** *(100% identical control logic, pinout, timing, and EEPROM layout)*
- **Original Vietnamese Release:** **[Firmware_V4_Pro_Official/Firmware_V4_Pro_Official.ino](./Firmware_V4_Pro_Official/Firmware_V4_Pro_Official.ino)** *(synced with [code_v2/code_v2.ino](./code_v2/code_v2.ino))*

### Key Features
- **Closed-loop `AS5600` (12-bit):** Reads absolute angle, probes hard upper/lower limits (`autoCalibrateAngles`), computes `stepsPerDeg`, checks stall (`< 1.20°` moved), and trims final position on the last stroke.
- **EMI-hardened I2C:** Forces both `clkDuring` & `clkAfter` to `50 kHz`, enables `25 ms` `Wire` timeout, bit-bangs `9 SCL clocks` + `STOP` to unstick slaves (`recoverI2CBus()`), and locks `SSD1306` registers before every refresh (`lockOledRegisters()`).
- **Noise-filtered inputs:** `120 µs` dual-read filter on `EC11`, `25 ms` confirm on `SW`, `50 µs` spike filter on `E-STOP`.
- **Arduino Libraries:** `Wire`, `EEPROM`, `Adafruit_GFX`, `Adafruit_SSD1306`.

### Serial Monitor Commands (`115200 baud`)

| Cmd | Action |
| :---: | :--- |
| `A` / `a` | Run 2-limit `AS5600` auto-calibration and save to EEPROM |
| `H` / `h` | Move to `HOME` position |
| `D` / `d` | Execute single dose for configured `targetMl` |
| `C` / `c` | Run 10-stroke gravimetric water calibration cycle |
| `P` / `p` | Print current angle, limits, `stepsPerDeg`, and `ml/stroke` |
| `S` / `s` | Emergency stop / abort active cycle |

---

## 3D Printing & BOM

### Bambu Lab A1 mini Slicer Settings
- **Filament:** **PETG** *(recommended near `A4988` & stepper heat)* or **PLA+**.
- **Profile:** `0.20mm Standard` *(`0.16mm Optimal` for Case 2 `45°` face)* · **`4 walls`** · **`20% Gyroid`** infill.
- **Orientation & Supports:**
  - `STL_Case_1_Hop_Tren.stl`: open rim `Z=75` down → light internal **Tree Support (Auto)** for the `Z=2.5` deck.
  - `STL_Case_2_Than_Duoi_Console.stl`: flat top face `Z=0` down → **Support `OFF`**.
  - `STL_Case_3_Nap_Day.stl`: flat bottom down → **Support `OFF`**.

### Mechanical Hardware & Fastener BOM

| Item | Spec | Qty | Location |
| :--- | :--- | :---: | :--- |
| **Neodymium disc magnets** | `Ø5 × 2 mm` (N35 / N52) | **20** | `4 pairs` Case 1↔2 + `6 pairs` Case 2↔3 *(mark N↔S before gluing)* |
| **`4×6 cm PCB` screws** | `M2 × 6–8 mm` | 4 | `9.0 mm` standoffs, `Ø1.75 mm` pilot |
| **`A4988 Shield` screws** | `M3` self-tap `× 6–8 mm` | 4 | `3.5 mm` standoffs, `Ø2.8 mm` pilot |
| **`MOSFET` screws** | `M2 / M2.5 × 6 mm` | 4 | `3.5 mm` standoffs, `Ø2.3 mm` pilot |
| **`XL4015 HW-64` screws** | `M2.5 / M3 × 6–8 mm` | 2 | 2 diagonal standoffs (`19.0 × 34.7 mm`), `Ø2.6 mm` pilot |
| **Rubber feet pads** | `Ø10 × 2 mm` (3M tape) | 4 | `Ø10.4 × 1.0 mm` recesses under Case 3 |
| **Hex F–F standoffs** *(optional)* | `25 mm` length | 3 | Only if rigidly bolting Case 1 through OEM steel threads |

---

## Project Structure

```text
.
├── .github/ISSUE_TEMPLATE/
│   └── engineering-feedback.md              # Structured V5 design review issue template
├── assets/
│   └── readme-hero.svg                      # Self-contained SVG elevation banner
├── docs/en/
│   ├── System_Design_Summary.md             # Full English system summary
│   ├── Enclosure_Case_Spec_V2.5.md          # V2.5 enclosure spec & DFM checks
│   ├── Schematic_Wiring_Checklist.md        # Baseline V3 wiring & ERC checklist
│   └── Hardware_Build_Log.md                # Oil chamber recovery & early bring-up log
├── Firmware_V4_Pro_EN/
│   └── Firmware_V4_Pro_EN.ino               # V4.1 Pro firmware (English UI & comments)
├── Firmware_V4_Pro_Official/
│   └── Firmware_V4_Pro_Official.ino         # V4.1 Pro firmware (Original Vietnamese)
├── code_v2/
│   └── code_v2.ino                          # Synced copy of V4.1 Pro Vietnamese firmware
├── Cum_Bom_Dinh_Luong_EasyEDA_Import/       # KiCad project ready for EasyEDA import
├── Cum_Bom_Dinh_Luong.kicad_{pro,sch,pcb}   # Source KiCad schematic & PCB files
├── build_case_solid.py                      # Parametric Build123d solid CAD script
├── Case_Bom_Dinh_Luong_Solid.step           # 3-body solid B-Rep STEP for Fusion 360
├── Case_Bom_Dinh_Luong_Assembly_Check.step  # Assembly STEP with 12 component mockups
├── STL_Case_{1,2,3}_*.stl                   # 3 watertight enclosure STLs (A1 mini)
├── STL_{1,2,3}_*.stl                        # 3 AS5600 encoder linkage STLs
├── AS5600_*.{blend,glb}                     # Blender & GLB encoder assemblies
├── Case_Amatek 43F4K.3mf                    # OEM reference footprint (3MF)
├── So_do_Di_Day_Full_Trong_Hop.svg          # Full internal wiring diagram
├── Schematic_PCB_Module_V3.svg              # 4×6 cm perfboard wiring diagram
├── Schematic_LED_12V_Option.svg             # Optional dual NXD-211 12V LED schematic
├── Cum_Bom_Dinh_Luong_Schematic_Preview.svg # KiCad schematic preview
├── CONTRIBUTING.md                          # How to submit critiques & V5 ideas
├── README.vi.md                             # Vietnamese README
└── [Tong_Hop_*, Thiet_ke_*, So_do_*, Tài liệu.md]  # Original Vietnamese engineering docs
```

### Detailed Documentation

- **English:** [System_Design_Summary.md](./docs/en/System_Design_Summary.md) · [Enclosure_Case_Spec_V2.5.md](./docs/en/Enclosure_Case_Spec_V2.5.md) · [Schematic_Wiring_Checklist.md](./docs/en/Schematic_Wiring_Checklist.md) · [Hardware_Build_Log.md](./docs/en/Hardware_Build_Log.md) · [CONTRIBUTING.md](./CONTRIBUTING.md)
- **Vietnamese (Original Archive):** [README.vi.md](./README.vi.md) · [Tong_Hop_Thiet_Ke_He_Thong.md](./Tong_Hop_Thiet_Ke_He_Thong.md) · [Thiet_ke_Vo_Hop_Case_Spec.md](./Thiet_ke_Vo_Hop_Case_Spec.md) · [So_do_dau_noi_Schematic.md](./So_do_dau_noi_Schematic.md) · [Tài liệu.md](./Ta%CC%80i%20lie%CC%A3%CC%82u.md) · [Case_Amatek 43F4K.3mf](./Case_Amatek%2043F4K.3mf)

---

<p align="center">
  <sub><b>Developed by Van Thanh Vo</b> · Open Hardware Learning Archive (Haydon Kerk 43F4K &amp; SMC)</sub>
</p>

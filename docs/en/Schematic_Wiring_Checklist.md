# Schematic Wiring & ERC Checklist
## Haydon Kerk 43F4K & SMC Metering Pump Assembly

> [!IMPORTANT]
> **Revision Note:** This checklist documents the complete **baseline V3 schematic architecture** (translated from [`So_do_dau_noi_Schematic.md`](../../So_do_dau_noi_Schematic.md)).  
> In **V3.4 / V4.1 Pro** (current live build), the mechanical `HOME` limit switch on `D9` was **replaced by the `AS5600` closed-loop magnetic encoder** sharing I2C (`A4/A5`, powered strictly from `3V3`), and **two optional `NXD-211 12V` status LEDs** were added on `A0` (Green) and `A1` (Red) via `J10`. See [`System_Design_Summary.md`](./System_Design_Summary.md) and [`Firmware_V4_Pro_EN.ino`](../../Firmware_V4_Pro_EN/Firmware_V4_Pro_EN.ino) for the active V4.1 pinout.

This document compiles the **wire-by-wire Netlist**, **Net Labels**, **conflict-free pin map**, and **ERC checklist** for drawing the schematic in EasyEDA / KiCad / Proteus:
- **Architecture:** Standalone **Arduino Nano V3** core + optional **`ESP32-CAM`** IoT expansion header via UART.
- **Power Tree:** Single **`24VDC` main rail** + **`XL4015` buck converter** stepping down to logic power (`5.00V` via `JP_5V`, or `7.5V` into Nano `VIN` in V4.1 Pro).

---

## 1. System Block Diagram

```mermaid
flowchart LR
    subgraph PWR["POWER STAGE (STAR GROUND)"]
        J24["24VDC Supply (2A-3A)"] --> F1["Fuse F1 (3A)"] --> SWP["Main Switch SW_PWR"]
        SWP -->|"+24V_PWR + C1 (220-470uF)"| RAIL24["+24V_PWR Bus"]
        RAIL24 --> XL["XL4015 Buck (5.00V)"]
        XL -->|"+5V_SYS"| RAIL5["+5V_SYS Bus"]
    end

    subgraph CORE["CORE: ARDUINO NANO V3 & ACTUATORS"]
        NANO["Arduino Nano V3 (ATmega328P)"]
        RAIL5 -->|"Via Jumper JP_5V"| NANO

        NANO -->|"STEP(D2), DIR(D3), EN(D4)"| SHIELD["A4988 Shield"]
        RAIL24 -->|"VIN"| SHIELD
        RAIL5 -->|"5V Logic"| SHIELD
        SHIELD -->|"2B/2A Blue-Green, 1A/1B Red"| MOTOR["Haydon Kerk 43F4K"]

        NANO -->|"VALVE_PWM (D5)"| MOS["MOSFET LR7843 / AOD4184 (Opto)"]
        RAIL24 -->|"DC+"| MOS
        MOS -->|"OUT+/OUT- + D_FLYBACK (Schottky >=40V)"| VALVE["SMC LVM095R-5C-Q (24VDC)"]

        NANO <-->|"I2C: SDA(A4), SCL(A5)"| OLED["OLED GM009605 v4.3 (GND-VDD-SCK-SDA)"]
        RAIL5 --> OLED

        ENC["Rotary Encoder KY-040 / EC11"] -->|"CLK(D6), DT(D7), SW(D8)"| NANO
        HOME["HOME Limit Switch (KW11-3Z, legacy)"] -->|"NO -> D9 (GND)"| NANO
        ESTOP["Keycap E-STOP (Mech Switch)"] -->|"D10 (GND)"| NANO
    end

    subgraph IOT["OPTIONAL IoT EXPANSION: ESP32-CAM (Via JP_CAM)"]
        style IOT stroke-dasharray: 5 5
        CAM["ESP32-CAM (Wi-Fi + Camera)"]
        RAIL5 -->|"5V + C_CAM 470uF"| CAM
        CAM -->|"GPIO14 (TX 3.3V) -> D11"| NANO
        NANO -->|"D12 (TX 5V) -> 1k/2k Divider -> GPIO15 (RX)"| CAM
    end
```

---

## 2. Master Pinout & Net Labels (Arduino Nano V3 — Baseline V3 Schematic)

| Nano V3 Pin | Direction | Net Label | Destination | Technical Note |
| :--- | :--- | :--- | :--- | :--- |
| **`D0 (RX)`** | — | *(Unused)* | Leave open | Reserved for USB flashing & Serial Monitor |
| **`D1 (TX)`** | — | *(Unused)* | Leave open | Reserved for USB flashing & Serial Monitor |
| **`D2`** | OUT | `STEP_A4988` | `A4988` Shield – Yellow middle (`STEP`) | Step pulse output |
| **`~D3`** | OUT | `DIR_A4988` | `A4988` Shield – Yellow right (`DIR`) | Direction control |
| **`D4`** | OUT | `EN_A4988` | `A4988` Shield – Yellow left (`EN`) | `LOW` = hold torque; `HIGH` = disable/cool |
| **`~D5`** *(PWM)* | OUT | `VALVE_PWM` | MOSFET `LR7843`/`AOD4184` (`PWM`/`IN+`) | Supports Peak & Hold PWM for 24V SMC valve |
| **`~D6`** | IN | `ENC_CLK` | Rotary Encoder `CLK` (or `A`) | `INPUT_PULLUP` |
| **`D7`** | IN | `ENC_DT` | Rotary Encoder `DT` (or `B`) | `INPUT_PULLUP` |
| **`D8`** | IN | `ENC_SW` | Rotary Encoder button `SW` | Pulls to `GND` (`INPUT_PULLUP`) |
| **`~D9`** | IN | `HOME_SW` | Legacy `KW11-3Z` limit switch (`NO`) | Freed in V3.4/V4.1 (replaced by `AS5600`) |
| **`~D10`** | IN | `ESTOP_SW` | Cherry MX keycap E-STOP switch | Pulls to `GND` (`INPUT_PULLUP`) |
| **`~D11`** *(Opt)* | IN | `CAM_TX_TO_NANO_RX` | `ESP32-CAM` `GPIO14` (via `JP_CAM`) | `SoftwareSerial RX` (3.3V triggers 5V HIGH) |
| **`D12`** *(Opt)* | OUT | `NANO_TX_5V` | `R1 (1kΩ)` voltage divider → `GPIO15` | `SoftwareSerial TX` (level-shifted to `3.3V`) |
| **`D13`** | — | *(Spare)* | `LED_BUILTIN` | Available status indicator |
| **`A4`** | BIDIR | `I2C_SDA` | OLED `GM009605 v4.3` – Pin 4 (`SDA`) | Shared with `AS5600` (`0x36`) in V3.4+ |
| **`A5`** | OUT | `I2C_SCL` | OLED `GM009605 v4.3` – Pin 3 (`SCK`) | Shared with `AS5600` (`0x36`) in V3.4+ |
| **`A0–A3, A6–A7`** | — | *(Spare)* | `A0/A1` used for Green/Red LEDs in V4.1 | `A2–A3, A6–A7` spare for pH/TDS/level sensors |
| **`+5V`** | PWR | `+5V_SYS` | `XL4015` output **via Jumper `JP_5V`** | Unplug `JP_5V` before plugging USB-C into Nano |
| **`GND`** | PWR | `GND` | Common `GND` bus (Star Ground) | Single star point at 24V input |

---

## 3. Block-by-Block Pin-to-Pin Wiring Checklist

### Block 1: Main `24VDC` Supply & `XL4015` Buck (`24V → 5.0V`)
- [ ] **24VDC input:** Adapter/PSU `+` into **`J_24V_IN`** → fuse **`F1 (3A)`** → main switch **`SW_PWR`** → net **`+24V_PWR`**.
- [ ] **Input return:** PSU `-` into **`J_24V_IN`** `-` → straight to **`GND` Star Ground**.
- [ ] **Bulk decoupling `C1`:** Electrolytic **`220µF–470µF / 35V` (`50V` preferred)** across **`+24V_PWR`** and **`GND`** right after `SW_PWR`.
- [ ] **3 branches from `+24V_PWR`:**
  - [ ] Branch 1 → **`VIN`** screw terminal on `A4988` shield.
  - [ ] Branch 2 → **`IN+`** of **`XL4015`** buck converter.
  - [ ] Branch 3 → **`DC+`** (`VIN+`) of the opto-isolated MOSFET valve module.
- [ ] **`XL4015` buck stage:**
  - [ ] `IN+` ← **`+24V_PWR`**, `IN-` ← **`GND`**.
  - [ ] `OUT+` → **`+5V_SYS`** *(Always verify `5.00V` unloaded with a multimeter before connecting loads!)*.
  - [ ] `OUT-` → **`GND`**.
- [ ] **Branches from `+5V_SYS`:**
  - [ ] Branch 1 → Nano **`+5V`** via **2-pin isolation jumper `JP_5V`**.
  - [ ] Branch 2 → `A4988` shield **Red row (`V`)**.
  - [ ] Branch 3 → OLED `GM009605 v4.3` pin 2 (**`VDD`**).
  - [ ] Branch 4 → `KY-040` encoder **`+`/`VCC`** *(skip if using bare 5-pin **`EC11`** encoder)*.
  - [ ] Branch 5 *(optional IoT)* → `ESP32-CAM` **`5V`** (via `JP_CAM`).

### Block 2: `Haydon Kerk 43F4K` Stepper & `A4988` Shield
- [ ] **Motor power terminal (top-left green domino):** left (`VIN`) ← **`+24V_PWR`**, right (`GND`) ← **`GND`**.
- [ ] **Logic headers (bottom-right 3 rows):** Yellow middle (`STEP`) ← **`D2`**, Yellow right (`DIR`) ← **`~D3`**, Yellow left (`EN`) ← **`D4`**, Red (`V`) ← **`+5V_SYS`**, Black (`G`) ← **`GND`**.
- [ ] **4-pin white motor connector (`2B - 2A - 1A - 1B` left-to-right):**
  - [ ] `2B` & `2A` → Coil pair A (Green/Blue pair on `43F4K`).
  - [ ] `1A` & `1B` → Coil pair B (Red pair on `43F4K`).
- [ ] **Microstep DIP switches (`MS3 - MS2 - MS1`):**
  - [ ] Max thrust / Full-Step (used in V4.1 Pro): **`0 - 0 - 0`** (`200 steps/rev`).
  - [ ] Quiet microstepping option: **`1 - 1 - 1`** (`1/16`, `3200 steps/rev`).

### Block 3: `SMC LVM095R-5C-Q (24VDC)` Valve & MOSFET Driver
- [ ] **Opto input side (`LR7843` / `AOD4184` module):** `PWM` (`IN+`) ← **`~D5`**, `GND` (`IN-`) ← **`GND`**.
- [ ] **24VDC output side:** `DC+` ← **`+24V_PWR`**, `DC-` ← **`GND`**, `OUT+` → valve Red (`+`), `OUT-` → valve Black (`-`).
- [ ] **Flyback diode `D_FLYBACK` (MANDATORY to prevent OLED/I2C hangs):**
  - [ ] Choose a **Schottky diode rated `≥ 40V`** (`1N5819`, `SS14`, `SS34`, `SB560` — **NEVER use `20V` `1N5817`**) or a **`1N4007`**.
  - [ ] Wire in antiparallel directly across the valve coil (`OUT+` / `OUT-`): **silver band (`Cathode`)** → **`OUT+ (+24V)`**, unmarked end (`Anode`) → **`OUT-`**.
- [ ] **Hydraulic port mapping (matches firmware logic):**
  - [ ] Port **`3 (NO)`** (right, black collar): Suction inlet (open when de-energized).
  - [ ] Port **`2 (COM)`** (bottom center): Connected internally to the diaphragm chamber.
  - [ ] Port **`1 (NC)`** (left, yellow tip): Metered discharge (opens only when `D5` drives `24V`).

### Block 4: Local User Interface & Safety Switches
- [ ] **OLED `GM009605 v4.3` (REVERSED pin order — `GND` is pin 1!):**
  - [ ] Pin 1 (**`GND`**) → **`GND`**, Pin 2 (**`VDD`**) ← **`+5V_SYS`**, Pin 3 (**`SCK`**) ← **`A5`**, Pin 4 (**`SDA`**) ↔ **`A4`**.
- [ ] **Rotary Encoder:**
  - *Option A — `KY-040` module:* `CLK→D6`, `DT→D7`, `SW→D8`, `+→+5V_SYS`, `GND→GND`.
  - *Option B — bare 5-pin `EC11` (no 5V needed):* 3-pin group `A→D6`, `C→GND`, `B→D7`; 2-pin switch `SW1→D8`, `SW2→GND`.
- [ ] **Legacy `HOME` switch (`KW11-3Z`, replaced by `AS5600` in V3.4+):** `COM→GND`, `NO→D9`, optional `100nF` debounce cap to `GND`.
- [ ] **`E-STOP` button (Cherry MX mechanical switch):** pin 1 → **`D10`**, pin 2 → **`GND`**, optional `100nF` debounce cap to `GND`.

### Block 5 *(Optional IoT Expansion)*: `ESP32-CAM` UART Bridge
Uses **`GPIO14` (`U1TXD`)** and **`GPIO15` (`U1RXD`)** so `GPIO1/GPIO3` stay free for flashing via `ESP32-CAM-MB`, brought out on a removable 4-pin header **`JP_CAM`**:
- [ ] **Power:** `5V` ← **`+5V_SYS`**, `GND` → **`GND`**, plus **`470µF/10V`** electrolytic + **`100nF`** ceramic directly across `5V`/`GND` to prevent Wi-Fi brownouts.
- [ ] **`ESP32-CAM → Nano` (`3.3V → 5V` direct):** `GPIO14` → **`~D11`**.
- [ ] **`Nano → ESP32-CAM` (`5V → 3.3V` voltage divider mandatory):** `D12` → `R1 (1kΩ)` → `NANO_TX_3V3` (`GPIO15`), with `R2 (2kΩ)` from `NANO_TX_3V3` to **`GND`**:
  $$V_{\text{RX\_ESP32}} = 5\text{V} \times \frac{2\text{k}\Omega}{1\text{k}\Omega + 2\text{k}\Omega} = 3.33\text{V}$$

---

## 4. Passive & Protection BOM

| RefDes | Component | Value / Spec | Qty | Purpose |
| :--- | :--- | :--- | :---: | :--- |
| **`F1`** | Main fuse | `3A` (slow-blow or PTC) | 1 | `24VDC` short-circuit / overcurrent protection |
| **`SW_PWR`** | Main power switch | Toggle/rocker `≥ 3A` | 1 | Master power cutoff |
| **`JP_5V`** | 5V isolation jumper | `2P 2.54mm` header + shunt | 1 | Disconnect `XL4015` when flashing Nano via USB |
| **`JP_CAM`** | Optional IoT header | `4P 2.54mm` header | 1 | Detachable `ESP32-CAM` link |
| **`D_FLYBACK`** | Flyback diode | Schottky `≥ 40V` (`1N5819`/`SS14`/`SS34`) or `1N4007` | 1 | Suppresses inductive kickback from 24V SMC coil |
| **`R1` / `R2`** | Divider resistors | `1kΩ` / `2kΩ` (or `2.2kΩ`), `1/4W` | 1 ea | Shifts `D12` TX `5V → 3.33V` for `ESP32-CAM` |
| **`C1`** | 24V bulk cap | `220–470µF / 35V` (`50V` preferred) | 1 | Absorbs stepper/valve switching transients |
| **`C_CAM`** | ESP32-CAM bulk cap | `470µF / 10–16V` | 1 | Prevents Wi-Fi + camera brownout resets |
| **`C_HOME, C_ESTOP, C_CAM2`** | Ceramic bypass/debounce | `100nF (104) / 50V` | 3 | Switch glitch filtering & HF decoupling |

---

## 5. Pre-Power-On ERC & Safety Checklist

- [ ] **OLED `GM009605 v4.3`:** Verify pin 1 is **`GND`** and pin 2 is **`VDD (+5V)`** — do NOT reuse generic `VCC–GND` OLED footprints.
- [ ] **`D_FLYBACK` polarity:** Silver band (`Cathode`) faces **`OUT+ (+24V)`**; reversing it shorts `24V` through the MOSFET!
- [ ] **Diode voltage rating:** Confirmed **`≥ 40V`** Schottky or `1N4007` (never `20V` `1N5817` on a `24V` rail).
- [ ] **`XL4015` pre-check:** Adjusted unloaded with multimeter before closing `JP_5V` (or powering `VIN`).
- [ ] **USB backfeed protection:** Confirm `JP_5V` is unplugged whenever USB-C is connected to the Nano.
- [ ] **UART level shifting:** `D12` (`5V`) passes through `1kΩ / 2kΩ` divider before reaching `ESP32-CAM GPIO15`.
- [ ] **Star Ground:** Route high-current `A4988` and `MOSFET` ground returns directly to the `24V` negative terminal / `C1`, never daisy-chained through thin OLED/I2C ground traces.
- [ ] **`A4988 Vref`:** Limit coil current to `70–80%` of rated `43F4K` current (`0.35–0.45V` in V4.1 Pro) to protect the RTV-sealed diaphragm chamber.

# Hardware Build Log: Hydraulic Diaphragm Chamber & Early Bring-Up
## Haydon Kerk 43F4K & SMC LVM095R-5C-Q Metering Pump

> [!NOTE]
> Translated from the original Vietnamese build log [`Tài liệu.md`](../../Ta%CC%80i%20lie%CC%A3%CC%82u.md). This document captures **Phase 1 & Phase 2** (rebuilding the oil-coupled diaphragm chamber, preventing hydraulic lock, and initial no-load stepper testing) before the closed-loop `AS5600` encoder and V2.5 enclosure were added.

---

## 1. Initial System BOM

| # | Component | Key Specs | Role |
| :-: | :--- | :--- | :--- |
| 1 | **Linear stepper motor** | Ametek Haydon Kerk **43F4K** (Size 17, 4-wire bipolar: Red & Green/Blue pairs, *Non-captive* shaft) | Generates axial thrust against the hydraulic diaphragm |
| 2 | **Microfluidic solenoid valve** | **SMC LVM095R-5C-Q** (`24VDC`, chemical-isolation diaphragm) | Directs suction & discharge strokes synchronized with the motor |
| 3 | **Microcontroller** | **Arduino Nano V3.0** (`ATmega328P`, USB-C, CH340) | Step pulse generation & valve control |
| 4 | **Stepper driver** | **A4988** (with aluminum heatsink) | Drives the two bipolar coils |
| 5 | **Driver expansion shield** | **DRV8825 / A4988 Shield** (`100µF/35V` onboard cap, `RST–SLP` tied, microstep DIP switches) | Clean interface between Nano, power rail, and motor |
| 6 | **DC power supply** | `12–24VDC` (initially bench-tested at **`12V`**, later moved to **`24VDC`**) | Motor power (and `24VDC` SMC valve in later stages) |
| 7 | **Mechanical & sealing consumables** | Sewing machine oil (light hydraulic medium), **X'traseal Gray RTV Silicone**, isopropyl alcohol | Transmits piston force to the diaphragm and seals the oil cavity |

---

## 2. Build Log

### Phase 1: Oil Chamber Recovery & Gray RTV Silicone Sealing
- **Hydraulic medium:** Used **sewing machine oil** inside the intermediate chamber to transmit axial force from the piston/shaft evenly onto the flexible diaphragm.
- **Degassing & preventing hydraulic lock:**
  - Filled oil slowly while tapping/tilting the housing to bleed trapped micro-bubbles from underneath the diaphragm (any trapped air compresses and causes dosing inaccuracy).
  - Left a deliberate expansion gap instead of overfilling to `100%` of the rim — tightening the flange on an overfilled cavity creates backpressure that blows out uncured RTV or jams the diaphragm.
- **X'traseal Gray RTV Silicone sealing sequence:**
  - Degreased both flange faces and the sealing groove thoroughly with alcohol to remove residual oil film.
  - Applied a continuous bead of Gray RTV along the groove, mated the housing lid, and **snugged two retaining screws immediately** to maintain even clamping pressure while curing.
  - Waited **24 hours** for full depth cure before installing the leadscrew and performing a white-paper-towel leak check.

### Phase 2: Initial Wiring & No-Load Stepper Test
- Identified the two bipolar coil pairs of the Haydon Kerk 43F4K (**Red pair** and **Green/Blue pair**).
- Wired **Arduino Nano V3**, **A4988 Shield**, **12V DC supply**, and **43F4K motor**.
- Flashed via Arduino IDE (`Arduino Nano` / `ATmega328P (Old Bootloader)`).
- **Result:** With 5V USB-C logic and 12V motor power, the rotor spun smoothly forward and reverse without stalling, vibration, or overheating.

---

## 3. Initial Bring-Up Pinout (`A4988` Shield)

> For the complete V3/V4.1 closed-loop wiring, see [`Schematic_Wiring_Checklist.md`](./Schematic_Wiring_Checklist.md) and [`System_Design_Summary.md`](./System_Design_Summary.md).

- **Nano `D2` → Yellow middle (`STEP`)**
- **Nano `~D3` → Yellow right (`DIR`)**
- **Nano `D4` → Yellow left (`EN`)** (`LOW` = enabled/holding)
- **Nano `+5V` → Red row (`V`)**
- **Nano `GND` → Black row (`G`)**
- **Green screw terminal (`12–24V`):** left `VIN` ← `+12V` (later `+24V`), right `GND` ← `-`
- **4-pin motor header (`2B – 2A – 1A – 1B`):** `2B/2A` → Green/Blue pair, `1A/1B` → Red pair
- **DIP switches (`MS3–MS2–MS1`):** `0–0–0` (Full Step, `200 steps/rev` for maximum linear thrust)

---

## 4. Original Bring-Up Test Sketch (Arduino C++)

```cpp
// Early no-load test sketch (before AS5600 encoder & SMC valve integration)
const int stepPin = 2;  // D2 -> STEP
const int dirPin  = 3;  // D3 -> DIR
const int enPin   = 4;  // D4 -> EN

const int stepsPerRev = 200;   // Full Step (MS1=MS2=MS3=0)
const int stepDelay   = 2000;  // Half-pulse delay (us)

void setup() {
  pinMode(stepPin, OUTPUT);
  pinMode(dirPin, OUTPUT);
  pinMode(enPin, OUTPUT);
  digitalWrite(enPin, LOW); // Enable A4988 (active LOW)
}

void loop() {
  digitalWrite(dirPin, HIGH);
  for (int i = 0; i < stepsPerRev; i++) {
    digitalWrite(stepPin, HIGH); delayMicroseconds(stepDelay);
    digitalWrite(stepPin, LOW);  delayMicroseconds(stepDelay);
  }
  delay(800);

  digitalWrite(dirPin, LOW);
  for (int i = 0; i < stepsPerRev; i++) {
    digitalWrite(stepPin, HIGH); delayMicroseconds(stepDelay);
    digitalWrite(stepPin, LOW);  delayMicroseconds(stepDelay);
  }
  delay(800);
}
```

---

## 5. Key Mechanical Limits & Operating Notes

1. **Hard stroke limit:** Without the leadscrew installed, the rotor spins freely. Once installed inside the pump head, travel is strictly bounded by leadscrew thread length and diaphragm depth. Over-driving risks **puncturing the diaphragm, cracking the internal plastic nut, or ejecting the leadscrew**.
2. **Homing & soft limits:** Convert axial stroke to steps via:
   $$\text{Steps} = \frac{\text{Stroke (mm)}}{\text{Lead (mm/rev)}} \times 200$$
   *(In later V3.4/V4.1 revisions, this was replaced with closed-loop `AS5600` angle feedback and automatic stall-limit probing.)*
3. **Safe power sequencing:** Power **on** USB/logic 5V first → motor 12/24V second; power **off** motor 12/24V first → USB/logic second. Never unplug/replug the motor connector while energized.

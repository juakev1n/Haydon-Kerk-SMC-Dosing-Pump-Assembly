/*
 * ============================================================================
 *  PRECISION METERING & DOSING PUMP - HAYDON KERK 43F4K & SMC LVM095R
 *  VERSION: V4.1 PRO OFFICIAL RELEASE (ENGLISH EDITION)
 * ============================================================================
 *
 *  [ OFFICIAL PINOUT - MATCHES SCHEMATIC V3 / ARDUINO NANO V3 ]
 *    D2  -> A4988 STEP      (Step pulse, Full-Step MS1=MS2=MS3=OFF)
 *    D3  -> A4988 DIR       (HIGH = Push down / angle down, LOW = Retract)
 *    D4  -> A4988 EN        (LOW = Enable motor, HIGH = Release/cool)
 *    D5  -> MOSFET PWM      (HIGH = Open discharge 1-NC, LOW = Suction 3-NO)
 *    D6  -> EC11 A / CLK    (INPUT_PULLUP, 120us glitch filter)
 *    D7  -> EC11 B / DT     (INPUT_PULLUP, 120us glitch filter)
 *    D8  -> EC11 SW         (INPUT_PULLUP, 25ms confirm / 3 consecutive samples)
 *    D9  -> (Unassigned - mechanical limit switch replaced by AS5600)
 *    D10 -> E-STOP          (INPUT_PULLUP, pull GND = emergency stop, 50us filter)
 *    A0  -> GREEN LED (J10[1]) Solid ON when system is healthy
 *    A1  -> RED LED   (J10[2]) Blinks 2Hz on E-STOP / fault
 *    A4  -> I2C SDA         (OLED 0x3C + AS5600 0x36 @ TRUE 50 kHz)
 *    A5  -> I2C SCL         (25ms Wire timeout + 9-clock SCL bus recovery)
 *
 *  [ VERIFIED HARDWARE PARAMETERS ]
 *    - XL4015 (24V -> logic): Set OUT = 7.5V (7.3V - 7.6V) directly into
 *                             Nano VIN -> onboard AMS1117 outputs clean 5.00V.
 *    - A4988 driver:          MS1=MS2=MS3=OFF (Full-Step), Vref = 0.35 - 0.45V.
 *    - AS5600 encoder:        Powered at 3.3V from Nano 3V3 (R1=0 ohm), addr 0x36.
 *    - OLED GM009605 v4.3:    VDD = 5.00V + 220uF Low-ESR & 100nF ceramic cap
 *                             close to header (pin order: GND-VDD-SCK-SDA).
 *    - SMC LVM095R 24V valve: Mandatory 1N4007 flyback diode (silver band -> +24V,
 *                             black end -> LOAD) to prevent I2C noise hangs.
 *
 *  [ SERIAL MONITOR COMMANDS (115200 BAUD) ]
 *    A / a : Run 2-limit AS5600 auto-calibration (saves to EEPROM)
 *    H / h : Move to HOME position
 *    D / d : Dose once for configured target volume (mL)
 *    C / c : Run 10-stroke water calibration cycle
 *    P / p : Print current angle, limits & EEPROM parameters
 *    S / s : Emergency stop / abort active cycle
 * ============================================================================
 */

#include <Wire.h>
#include <EEPROM.h>
#include <avr/pgmspace.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ================= 1. OFFICIAL PIN DEFINITIONS (MATCHES SCHEMATIC V3) ========
const uint8_t PIN_STEP      = 2;   // A4988 STEP
const uint8_t PIN_DIR       = 3;   // A4988 DIR (HIGH = Push/angle down, LOW = Retract/angle up)
const uint8_t PIN_EN        = 4;   // A4988 EN  (LOW = Enable, HIGH = Disable/cool)
const uint8_t PIN_VALVE     = 5;   // MOSFET 24V SMC Valve
const uint8_t PIN_ENC_A     = 6;   // EC11 A / CLK
const uint8_t PIN_ENC_B     = 7;   // EC11 B / DT
const uint8_t PIN_ENC_SW    = 8;   // EC11 Push button SW
const uint8_t PIN_ESTOP     = 10;  // E-STOP button (D9 unassigned)
const uint8_t PIN_LED_GREEN = A0;  // Green LED (J10[1]): Solid ON when OK
const uint8_t PIN_LED_RED   = A1;  // Red LED   (J10[2]): 2Hz blink on E-STOP / fault

const bool VALVE_INVERT     = false; // Set true if suction / discharge tubing is swapped

// ================= 2. SPEED, I2C & PHASE TIMING CONSTANTS ====================
const uint8_t  AS5600_ADDR     = 0x36;
const uint32_t I2C_CLOCK_HZ    = 50000UL;
const uint32_t I2C_TIMEOUT_US  = 25000UL;
const int      START_DELAY_US  = 1900;
const int      DEFAULT_FAST_US = 600;
const int      RAMP_MAX_STEPS  = 70;
const int      FLUID_SETTLE_MS = 25;
const int      VALVE_SWITCH_MS = 20;

// ================= 3. OLED & EEPROM CONFIG (100% COMPATIBLE LAYOUT) ==========
// Force both clkDuring & clkAfter = 50 kHz (prevents library default 400 kHz!)
Adafruit_SSD1306 display(128, 64, &Wire, -1, I2C_CLOCK_HZ, I2C_CLOCK_HZ);
bool oledOk = false;

struct Config {
  uint8_t  magic;
  float    mlPerStroke;
  float    targetMl;
  uint16_t fastDelayUs;
  float    angHome;      // Updated automatically by menu item 7 (AUTO CALIB ANGLE)
  float    angMaxPush;   // Updated automatically by menu item 7 (AUTO CALIB ANGLE)
  float    stepsPerDeg;  // Computed automatically by menu item 7 (AUTO CALIB ANGLE)
};
Config cfg;

enum MenuState : uint8_t { MENU_MAIN, EDIT_TARGET_ML, EDIT_SPEED, CALIB_WAIT_INPUT };
enum StatusId : uint8_t {
  ST_READY, ST_HOMING, ST_HOME_OK, ST_DOSING,
  ST_DONE, ST_CONT, ST_STOPPED, ST_CALIB_RUN, ST_CALIB_IN,
  ST_AUTOCAL_ANG, ST_ANG_OK, ST_SAVED, ST_ESTOP,
  ST_ERR_AS5600, ST_ERR_LIMIT, ST_ERR_STALL
};

MenuState uiState  = MENU_MAIN;
StatusId  statusId = ST_READY;
int8_t    menuIdx  = 0;
const int8_t MENU_COUNT = 7;

const int8_t ENC_TABLE[16] PROGMEM = {
  0, -1,  1,  0,
  1,  0,  0, -1,
 -1,  0,  0,  1,
  0,  1, -1,  0
};
uint8_t lastEncState = 0;
int8_t  encAccum     = 0;
unsigned long lastBtnMs = 0;
unsigned long lastUiMs  = 0;
bool uiDirty = true;

void drawUI();
void saveConfig();

// ================= 4. STATUS LEDS, E-STOP FILTER, I2C, AS5600 & VALVE ========
bool isAlarmState() {
  return (statusId == ST_ESTOP || statusId == ST_ERR_AS5600 ||
          statusId == ST_ERR_LIMIT || statusId == ST_ERR_STALL);
}

void updateIndicatorLeds() {
  if (isAlarmState()) {
    digitalWrite(PIN_LED_GREEN, LOW);
    digitalWrite(PIN_LED_RED, ((millis() / 250) % 2 == 0) ? HIGH : LOW);
  } else {
    digitalWrite(PIN_LED_GREEN, HIGH);
    digitalWrite(PIN_LED_RED, LOW);
  }
}

bool isEstopActive() {
  if (digitalRead(PIN_ESTOP) != LOW) return false;
  delayMicroseconds(50); // Reject 24V switching spikes, ~0.05ms emergency response
  return (digitalRead(PIN_ESTOP) == LOW);
}

void setValveDischarge(bool discharge) {
  bool level = discharge ^ VALVE_INVERT;
  digitalWrite(PIN_VALVE, level ? HIGH : LOW);
}

void safeOutputOff() {
  digitalWrite(PIN_EN, HIGH);
  setValveDischarge(false);
}

void recoverI2CBus() {
  Wire.clearWireTimeoutFlag();
  Wire.end();

  // Emit 9 open-drain SCL pulses to release any slave holding SDA LOW
  pinMode(A4, INPUT_PULLUP); // SDA
  pinMode(A5, INPUT_PULLUP); // SCL
  delayMicroseconds(10);
  for (uint8_t i = 0; i < 9; i++) {
    pinMode(A5, OUTPUT);
    digitalWrite(A5, LOW);
    delayMicroseconds(10);
    pinMode(A5, INPUT_PULLUP);
    delayMicroseconds(10);
  }
  // Generate STOP condition (SDA LOW -> SCL HIGH -> SDA HIGH)
  pinMode(A4, OUTPUT);
  digitalWrite(A4, LOW);
  delayMicroseconds(10);
  pinMode(A5, INPUT_PULLUP);
  delayMicroseconds(10);
  pinMode(A4, INPUT_PULLUP);
  delayMicroseconds(10);

  Wire.begin();
  Wire.setClock(I2C_CLOCK_HZ);
  Wire.setWireTimeout(I2C_TIMEOUT_US, true);
}

bool i2cPing(uint8_t addr) {
  Wire.clearWireTimeoutFlag();
  Wire.beginTransmission(addr);
  bool ok = (Wire.endTransmission() == 0);
  if (Wire.getWireTimeoutFlag()) {
    recoverI2CBus();
    return false;
  }
  return ok;
}

float readAngleFast() {
  long sum = 0;
  uint8_t valid = 0;
  bool sawTimeout = false;
  for (uint8_t i = 0; i < 2; i++) {
    Wire.clearWireTimeoutFlag();
    Wire.beginTransmission(AS5600_ADDR);
    Wire.write(0x0C);
    if (Wire.endTransmission(false) == 0 &&
        Wire.requestFrom(AS5600_ADDR, (uint8_t)2) == 2) {
      uint16_t hi = Wire.read();
      uint16_t lo = Wire.read();
      if (Wire.getWireTimeoutFlag()) {
        Wire.clearWireTimeoutFlag();
        sawTimeout = true;
        continue;
      }
      sum += (((hi & 0x0F) << 8) | lo);
      valid++;
    } else {
      if (Wire.getWireTimeoutFlag()) {
        Wire.clearWireTimeoutFlag();
        sawTimeout = true;
      }
    }
  }
  if (valid == 0) {
    if (sawTimeout) recoverI2CBus();
    return -1.0f;
  }
  return (sum / (float)valid) * (360.0f / 4096.0f);
}

float readAngleSafe() {
  for (uint8_t i = 0; i < 3; i++) {
    float a = readAngleFast();
    if (a >= 0.0f) return a;
    delay(5);
  }
  return -1.0f;
}

bool isAbortPressed(bool allowEncBtn = false) {
  if (isEstopActive()) return true;
  if (allowEncBtn && digitalRead(PIN_ENC_SW) == LOW) return true;
  if (Serial.available()) {
    char c = Serial.peek();
    if (c == 's' || c == 'S') { Serial.read(); return true; }
  }
  return false;
}

bool waitAbortableMs(uint16_t ms, bool allowEncBtn = false) {
  unsigned long t0 = millis();
  while (millis() - t0 < ms) {
    if (isAbortPressed(allowEncBtn)) return false;
  }
  return true;
}

void printStatusText(Print& out, StatusId id) {
  switch (id) {
    case ST_READY:       out.print(F("READY")); break;
    case ST_HOMING:      out.print(F("HOMING...")); break;
    case ST_HOME_OK:     out.print(F("HOME OK!")); break;
    case ST_DOSING:      out.print(F("DOSING...")); break;
    case ST_DONE:        out.print(F("DOSE COMPLETE!")); break;
    case ST_CONT:        out.print(F("CONT (PRESS=STOP)")); break;
    case ST_STOPPED:     out.print(F("STOPPED!")); break;
    case ST_CALIB_RUN:   out.print(F("10X CALIB RUNNING...")); break;
    case ST_CALIB_IN:    out.print(F("SET ML -> PRESS SAVE")); break;
    case ST_AUTOCAL_ANG: out.print(F("PROBING LIMITS...")); break;
    case ST_ANG_OK:      out.print(F("ANGLE CALIB OK!")); break;
    case ST_SAVED:       out.print(F("SAVED TO EEPROM!")); break;
    case ST_ESTOP:       out.print(F("E-STOP TRIGGERED!")); break;
    case ST_ERR_AS5600:  out.print(F("AS5600 I2C ERROR!")); break;
    case ST_ERR_LIMIT:   out.print(F("LIMIT EXCEEDED!")); break;
    case ST_ERR_STALL:   out.print(F("SHAFT STALL ERROR!")); break;
  }
}

void emergencyShutdown(StatusId reason) {
  safeOutputOff();
  statusId = reason;
  digitalWrite(PIN_LED_GREEN, LOW);
  digitalWrite(PIN_LED_RED, HIGH);
  Serial.print(F("!!! STOP: "));
  printStatusText(Serial, reason);
  Serial.println();
  uiDirty = true;
}

void lockOledRegisters() {
  // Hard-anchor SSD1306 display registers against EMI-induced scroll/flip/blank
  display.ssd1306_command(0x2E);
  display.ssd1306_command(0x20); display.ssd1306_command(0x00);
  display.ssd1306_command(0x40);
  display.ssd1306_command(0xD3); display.ssd1306_command(0x00);
  display.ssd1306_command(0xA4);
  display.ssd1306_command(0xA6);
  display.ssd1306_command(0xAF);
}

void showBootSplash() {
  if (!oledOk) return;
  display.clearDisplay();
  display.drawRect(0, 0, 128, 64, SSD1306_WHITE);
  display.drawLine(4, 22, 123, 22, SSD1306_WHITE);
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(13, 9);
  display.print(F("HAYDON KERK & SMC"));
  display.setCursor(10, 30);
  display.print(F("CLOSED-LOOP DOSING"));
  display.setCursor(13, 46);
  display.print(F("V4.1 PRO OFFICIAL"));
  lockOledRegisters();
  display.display();
  if (Wire.getWireTimeoutFlag()) {
    recoverI2CBus();
  }
  delay(700);
}

// ================= 5. RAMPED BURST & CLOSED-LOOP STROKE ======================
bool runBurstSmooth(long totalSteps, bool pushDown, int fastD, bool allowEncBtn = false) {
  if (totalSteps <= 0) return true;
  int startD = (START_DELAY_US > fastD) ? START_DELAY_US : fastD;
  long ramp  = totalSteps / 3;
  if (ramp > RAMP_MAX_STEPS) ramp = RAMP_MAX_STEPS;
  if (ramp < 1) ramp = 1;

  digitalWrite(PIN_DIR, pushDown ? HIGH : LOW);
  delayMicroseconds(20);

  uint8_t encLowHits = 0;
  for (long i = 0; i < totalSteps; i++) {
    if (isEstopActive()) {
      emergencyShutdown(ST_ESTOP);
      return false;
    }
    if (allowEncBtn && (i & 31) == 0) {
      if (digitalRead(PIN_ENC_SW) == LOW) {
        encLowHits++;
        if (encLowHits >= 3) {
          safeOutputOff();
          return false;
        }
      } else {
        encLowHits = 0;
      }
    }

    int d = fastD;
    if (i < ramp) {
      d = startD - (int)((long)(startD - fastD) * i / ramp);
    } else if (i >= totalSteps - ramp) {
      d = fastD + (int)((long)(startD - fastD) * (i - (totalSteps - ramp)) / ramp);
    }

    digitalWrite(PIN_STEP, HIGH);
    delayMicroseconds(d);
    digitalWrite(PIN_STEP, LOW);
    delayMicroseconds(d);
  }
  return true;
}

bool strokeToAngleFast(float targetDeg, bool allowEncBtn = false, bool preciseTrim = false) {
  float hardTop = cfg.angHome + 1.80f;
  float hardBot = cfg.angMaxPush - 2.00f;

  if (targetDeg > cfg.angHome + 0.4f) targetDeg = cfg.angHome + 0.4f;
  if (targetDeg < cfg.angMaxPush - 0.4f) targetDeg = cfg.angMaxPush - 0.4f;

  float startDeg = readAngleSafe();
  if (startDeg < 260.0f || startDeg > 358.0f) {
    emergencyShutdown(ST_ERR_AS5600);
    return false;
  }

  float err = startDeg - targetDeg;
  if (fabs(err) <= 0.25f) return true;

  bool pushDown = (err > 0.0f);
  if ((pushDown && startDeg <= hardBot) ||
      (!pushDown && startDeg >= hardTop)) {
    emergencyShutdown(ST_ERR_LIMIT);
    return false;
  }

  long steps = (long)(fabs(err) * cfg.stepsPerDeg + 0.5f);
  if (steps < 1) return true;

  if (!runBurstSmooth(steps, pushDown, (int)cfg.fastDelayUs, allowEncBtn)) {
    safeOutputOff();
    if (statusId != ST_ESTOP && !isEstopActive()) statusId = ST_STOPPED;
    return false;
  }

  float endDeg = readAngleSafe();
  if (endDeg < 260.0f || endDeg > 358.0f) {
    emergencyShutdown(ST_ERR_AS5600);
    return false;
  }
  if (steps > 120) {
    float moved = pushDown ? (startDeg - endDeg) : (endDeg - startDeg);
    if (moved < 1.20f) {
      emergencyShutdown(ST_ERR_STALL);
      return false;
    }
  }
  if (preciseTrim) {
    float remErr = endDeg - targetDeg;
    if (fabs(remErr) > 0.40f) {
      long trimSteps = (long)(fabs(remErr) * cfg.stepsPerDeg + 0.5f);
      if (trimSteps > 60) trimSteps = 60;
      if (!runBurstSmooth(trimSteps, (remErr > 0.0f), 900, allowEncBtn)) {
        safeOutputOff();
        if (statusId != ST_ESTOP && !isEstopActive()) statusId = ST_STOPPED;
        return false;
      }
    }
  }
  return true;
}

// ================= 6. AUTO-PROBE & CALIBRATE BOTH ANGLE LIMITS ===============
bool autoCalibrateAngles() {
  const int     PROBE_STEPS    = 35;
  const int     PROBE_DELAY_US = 1200;
  const uint8_t MAX_PROBES     = 45;

  statusId = ST_AUTOCAL_ANG;
  drawUI();
  Serial.println(F("=== STARTING AS5600 ANGLE AUTO-CALIB ==="));

  setValveDischarge(false);
  digitalWrite(PIN_EN, LOW);
  delay(40);

  float bestTop = readAngleSafe();
  if (bestTop < 260.0f || bestTop > 358.0f) {
    emergencyShutdown(ST_ERR_AS5600);
    return false;
  }

  uint8_t stallCnt = 0;
  for (uint8_t k = 0; k < MAX_PROBES; k++) {
    if (isAbortPressed(false)) { emergencyShutdown(ST_ESTOP); return false; }
    if (!runBurstSmooth(PROBE_STEPS, false, PROBE_DELAY_US, false)) {
      safeOutputOff();
      return false;
    }
    delay(25);
    float cur = readAngleSafe();
    if (cur < 260.0f || cur > 358.0f) {
      emergencyShutdown(ST_ERR_AS5600);
      return false;
    }
    if ((cur - bestTop) >= 0.25f) {
      bestTop = cur;
      stallCnt = 0;
    } else {
      stallCnt++;
      if (stallCnt >= 3) break;
    }
  }
  float topHard = bestTop;

  long  linearSteps  = 0;
  float linearDegSum = 0.0f;
  float bestBot      = bestTop;
  float prev         = readAngleSafe();
  if (prev < 260.0f || prev > 358.0f) {
    emergencyShutdown(ST_ERR_AS5600);
    return false;
  }
  stallCnt = 0;
  for (uint8_t k = 0; k < MAX_PROBES; k++) {
    if (isAbortPressed(false)) { emergencyShutdown(ST_ESTOP); return false; }
    if (!runBurstSmooth(PROBE_STEPS, true, PROBE_DELAY_US, false)) {
      safeOutputOff();
      return false;
    }
    delay(25);
    float cur = readAngleSafe();
    if (cur < 260.0f || cur > 358.0f) {
      emergencyShutdown(ST_ERR_AS5600);
      return false;
    }
    float stepD = prev - cur;
    prev = cur;
    if (k >= 2 && stepD >= 0.60f && stepD <= 3.50f) {
      linearSteps += PROBE_STEPS;
      linearDegSum += stepD;
    }
    if ((bestBot - cur) >= 0.25f) {
      bestBot = cur;
      stallCnt = 0;
    } else {
      stallCnt++;
      if (stallCnt >= 3 && k >= 4) break;
    }
  }
  float botHard = bestBot;
  float rawSpan = topHard - botHard;

  if (rawSpan < 15.0f || rawSpan > 65.0f) {
    emergencyShutdown(ST_ERR_STALL);
    return false;
  }

  cfg.angHome    = topHard - 1.50f;
  cfg.angMaxPush = botHard + 1.80f;
  if (linearDegSum > 10.0f) {
    cfg.stepsPerDeg = (float)linearSteps / linearDegSum;
  }
  saveConfig();

  Serial.print(F("Peak: ")); Serial.print(topHard, 2);
  Serial.print(F(" | Bot: ")); Serial.print(botHard, 2);
  Serial.print(F(" -> HOME=")); Serial.print(cfg.angHome, 2);
  Serial.print(F(" | MAX_PUSH=")); Serial.print(cfg.angMaxPush, 2);
  Serial.print(F(" | Step/Deg=")); Serial.println(cfg.stepsPerDeg, 2);

  delay(50);
  if (!strokeToAngleFast(cfg.angHome, false, true)) {
    safeOutputOff();
    uiDirty = true;
    return false;
  }
  safeOutputOff();

  statusId = ST_ANG_OK;
  uiDirty = true;
  return true;
}

// ================= 7. PUMPING & CALIBRATION CYCLES ===========================
bool autoHome() {
  statusId = ST_HOMING;
  drawUI();
  digitalWrite(PIN_EN, LOW);
  setValveDischarge(false);
  delay(VALVE_SWITCH_MS);
  bool ok = strokeToAngleFast(cfg.angHome, false, true);
  safeOutputOff();
  if (ok) statusId = ST_HOME_OK;
  uiDirty = true;
  return ok;
}

bool executeOnePumpStroke(float targetAngle, bool isLastCycle, bool allowEncBtn) {
  setValveDischarge(true);
  if (!waitAbortableMs(VALVE_SWITCH_MS, allowEncBtn)) { safeOutputOff(); return false; }
  if (!strokeToAngleFast(targetAngle, allowEncBtn, isLastCycle)) { safeOutputOff(); return false; }
  if (!waitAbortableMs(FLUID_SETTLE_MS, allowEncBtn)) { safeOutputOff(); return false; }

  setValveDischarge(false);
  if (!waitAbortableMs(VALVE_SWITCH_MS, allowEncBtn)) { safeOutputOff(); return false; }
  if (!strokeToAngleFast(cfg.angHome, allowEncBtn, isLastCycle)) { safeOutputOff(); return false; }
  if (!waitAbortableMs(FLUID_SETTLE_MS, allowEncBtn)) { safeOutputOff(); return false; }

  return true;
}

bool doseVolumeMl(float volumeMl) {
  if (volumeMl <= 0.001f) return true;
  float span = cfg.angHome - cfg.angMaxPush;

  statusId = ST_DOSING;
  drawUI();
  digitalWrite(PIN_EN, LOW);

  float cur = readAngleSafe();
  if (cur < 260.0f || cur > 358.0f) {
    emergencyShutdown(ST_ERR_AS5600);
    return false;
  }
  if (fabs(cur - cfg.angHome) > 0.7f) {
    setValveDischarge(false);
    delay(VALVE_SWITCH_MS);
    if (!strokeToAngleFast(cfg.angHome, false, false)) {
      safeOutputOff();
      uiDirty = true;
      return false;
    }
    delay(FLUID_SETTLE_MS);
  }

  float remaining = volumeMl;
  while (remaining > 0.002f) {
    if (isAbortPressed(false)) {
      emergencyShutdown(isEstopActive() ? ST_ESTOP : ST_STOPPED);
      return false;
    }

    bool isLast  = (remaining <= cfg.mlPerStroke + 0.002f);
    float thisMl = isLast ? remaining : cfg.mlPerStroke;
    float frac   = thisMl / cfg.mlPerStroke;
    if (frac > 1.0f) frac = 1.0f;
    float targetAngle = cfg.angHome - (frac * span);

    if (!executeOnePumpStroke(targetAngle, isLast, false)) {
      safeOutputOff();
      uiDirty = true;
      return false;
    }
    remaining -= thisMl;
  }

  safeOutputOff();
  statusId = ST_DONE;
  uiDirty = true;
  return true;
}

void runContinuous() {
  statusId = ST_CONT;
  drawUI();
  while (digitalRead(PIN_ENC_SW) == LOW) delay(5);
  delay(80);

  digitalWrite(PIN_EN, LOW);
  float cur = readAngleSafe();
  if (cur < 260.0f || cur > 358.0f) {
    emergencyShutdown(ST_ERR_AS5600);
    return;
  }
  if (fabs(cur - cfg.angHome) > 0.7f) {
    setValveDischarge(false);
    delay(VALVE_SWITCH_MS);
    if (!strokeToAngleFast(cfg.angHome, true, false)) {
      safeOutputOff();
      uiDirty = true;
      return;
    }
  }

  while (true) {
    if (isAbortPressed(true)) {
      if (isEstopActive()) emergencyShutdown(ST_ESTOP);
      break;
    }
    if (!executeOnePumpStroke(cfg.angMaxPush, false, true)) break;
  }

  safeOutputOff();
  if (statusId == ST_CONT) statusId = ST_STOPPED;
  while (digitalRead(PIN_ENC_SW) == LOW) delay(5);
  delay(150);
  uiDirty = true;
}

bool runCalibration10Strokes() {
  statusId = ST_CALIB_RUN;
  drawUI();

  digitalWrite(PIN_EN, LOW);
  setValveDischarge(false);
  delay(VALVE_SWITCH_MS);
  if (!strokeToAngleFast(cfg.angHome, false, true)) {
    safeOutputOff();
    uiDirty = true;
    return false;
  }
  delay(60);

  for (uint8_t k = 1; k <= 10; k++) {
    if (!executeOnePumpStroke(cfg.angMaxPush, (k == 10), false)) {
      safeOutputOff();
      uiDirty = true;
      return false;
    }
  }

  safeOutputOff();
  statusId = ST_CALIB_IN;
  uiDirty = true;
  return true;
}

// ================= 8. EEPROM & OLED UI =======================================
void saveConfig() {
  cfg.magic = 0xA8;
  EEPROM.put(0, cfg);
}

void loadConfig() {
  EEPROM.get(0, cfg);
  if (cfg.magic != 0xA8 || isnan(cfg.mlPerStroke) || cfg.mlPerStroke < 0.01f || cfg.mlPerStroke > 10.0f ||
      cfg.fastDelayUs < 400 || cfg.fastDelayUs > 2000 ||
      isnan(cfg.angHome) || cfg.angHome < 280.0f || cfg.angHome > 356.0f ||
      (cfg.angHome - cfg.angMaxPush) < 10.0f) {
    cfg.magic       = 0xA8;
    cfg.mlPerStroke = 0.250f;
    cfg.targetMl    = 0.50f;
    cfg.fastDelayUs = DEFAULT_FAST_US;
    cfg.angHome     = 337.50f;
    cfg.angMaxPush  = 303.00f;
    cfg.stepsPerDeg = 23.87f;
    saveConfig();
  }
}

void drawUI() {
  if (!oledOk) return;
  float ang = readAngleSafe();
  float span = cfg.angHome - cfg.angMaxPush;
  float pct  = 0.0f;
  if (ang >= 0.0f && span > 0.1f) {
    pct = (cfg.angHome - ang) * 100.0f / span;
    if (pct < 0.0f) pct = 0.0f;
    if (pct > 100.0f) pct = 100.0f;
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.print(F("Ang:"));
  if (ang < 0.0f) {
    display.print(F("ERR"));
  } else {
    display.print(ang, 1);
    display.print(F(" (")); display.print((int)pct); display.print(F("%)"));
  }

  display.setCursor(0, 10);
  display.print(F("Dose:")); display.print(cfg.targetMl, 2);
  display.print(F("ml|")); display.print(cfg.fastDelayUs); display.print(F("us"));
  display.drawLine(0, 19, 127, 19, SSD1306_WHITE);

  if (uiState == MENU_MAIN) {
    int8_t start = (menuIdx > 2) ? (menuIdx - 2) : 0;
    for (int8_t i = 0; i < 3 && (start + i) < MENU_COUNT; i++) {
      int8_t idx = start + i;
      int16_t y = 22 + i * 11;
      if (idx == menuIdx) {
        display.fillRect(0, y - 1, 128, 10, SSD1306_WHITE);
        display.setTextColor(SSD1306_BLACK);
      } else {
        display.setTextColor(SSD1306_WHITE);
      }
      display.setCursor(2, y);
      switch (idx) {
        case 0: display.print(F("1. SINGLE DOSE")); break;
        case 1: display.print(F("2. CONTINUOUS RUN")); break;
        case 2: display.print(F("3. SET VOLUME (ML)")); break;
        case 3: display.print(F("4. SPEED: ")); display.print(cfg.fastDelayUs); display.print(F(" us")); break;
        case 4: display.print(F("5. AUTO HOME")); break;
        case 5: display.print(F("6. 10X WATER CALIB")); break;
        case 6: display.print(F("7. AUTO CALIB ANGLE")); break;
      }
    }
    display.setTextColor(SSD1306_WHITE);
  } else if (uiState == EDIT_TARGET_ML) {
    display.setCursor(0, 23);
    display.print(F("TURN TO SET VOLUME:"));
    display.setTextSize(2);
    display.setCursor(8, 35);
    display.print(cfg.targetMl, 2); display.print(F(" ml"));
    display.setTextSize(1);
  } else if (uiState == EDIT_SPEED) {
    display.setCursor(0, 23);
    display.print(F("SPEED (LOW=FAST):"));
    display.setTextSize(2);
    display.setCursor(12, 35);
    display.print(cfg.fastDelayUs); display.print(F(" us"));
    display.setTextSize(1);
  } else if (uiState == CALIB_WAIT_INPUT) {
    display.setCursor(0, 23);
    display.print(F("10-STROKE TOTAL ML:"));
    display.setTextSize(2);
    display.setCursor(8, 35);
    display.print(cfg.mlPerStroke * 10.0f, 2); display.print(F("ml"));
    display.setTextSize(1);
  }

  display.setCursor(0, 56);
  printStatusText(display, statusId);
  lockOledRegisters();
  display.display();
  if (Wire.getWireTimeoutFlag()) {
    recoverI2CBus();
  }
}

bool isEncBtnConfirmed() {
  unsigned long t0 = millis();
  while (millis() - t0 < 25) {
    if (digitalRead(PIN_ENC_SW) != LOW) return false;
  }
  return true;
}

int8_t pollEncoder() {
  uint8_t cur = ((digitalRead(PIN_ENC_A) == HIGH) ? 2 : 0) |
                ((digitalRead(PIN_ENC_B) == HIGH) ? 1 : 0);
  if (cur == (lastEncState & 0x03)) return 0;
  delayMicroseconds(120);
  uint8_t cur2 = ((digitalRead(PIN_ENC_A) == HIGH) ? 2 : 0) |
                 ((digitalRead(PIN_ENC_B) == HIGH) ? 1 : 0);
  if (cur2 != cur) return 0; // Reject high-frequency EMI glitches on D6/D7
  lastEncState = ((lastEncState << 2) | cur2) & 0x0F;
  encAccum += (int8_t)pgm_read_byte(&ENC_TABLE[lastEncState]);
  if (encAccum >= 4)  { encAccum = 0; return +1; }
  if (encAccum <= -4) { encAccum = 0; return -1; }
  return 0;
}

// ================= 9. SETUP & LOOP ===========================================
void setup() {
  pinMode(PIN_STEP, OUTPUT);
  pinMode(PIN_DIR, OUTPUT);
  pinMode(PIN_EN, OUTPUT);
  pinMode(PIN_VALVE, OUTPUT);
  pinMode(PIN_LED_GREEN, OUTPUT);
  pinMode(PIN_LED_RED, OUTPUT);
  pinMode(PIN_ENC_A, INPUT_PULLUP);
  pinMode(PIN_ENC_B, INPUT_PULLUP);
  pinMode(PIN_ENC_SW, INPUT_PULLUP);
  pinMode(PIN_ESTOP, INPUT_PULLUP);

  safeOutputOff();
  digitalWrite(PIN_LED_GREEN, HIGH);
  digitalWrite(PIN_LED_RED, LOW);

  Serial.begin(115200);
  delay(350);
  Wire.begin();
  Wire.setClock(I2C_CLOCK_HZ);
  Wire.setWireTimeout(I2C_TIMEOUT_US, true);

  loadConfig();

  uint8_t oledAddr = 0x3C;
  if (!i2cPing(0x3C) && i2cPing(0x3D)) oledAddr = 0x3D;
  if (i2cPing(oledAddr) && display.begin(SSD1306_SWITCHCAPVCC, oledAddr)) {
    oledOk = true;
  }

  lastEncState = ((digitalRead(PIN_ENC_A) == HIGH) ? 2 : 0) |
                 ((digitalRead(PIN_ENC_B) == HIGH) ? 1 : 0);

  Serial.println(F("=== PRECISION DOSING PUMP V4.1 PRO OFFICIAL ==="));
  Serial.println(F("Cmds: A=AutoCal H=Home D=Dose C=Calib10X P=Info S=Stop"));

  showBootSplash();
  drawUI();
}

void loop() {
  updateIndicatorLeds();

  if (isEstopActive()) {
    if (statusId != ST_ESTOP) {
      emergencyShutdown(ST_ESTOP);
    }
  }

  int8_t step = pollEncoder();
  if (step != 0) {
    if (isAlarmState()) statusId = ST_READY; // Rotate EC11 to clear Red alarm -> Green ON
    if (uiState == MENU_MAIN) {
      menuIdx += step;
      if (menuIdx < 0) menuIdx = MENU_COUNT - 1;
      if (menuIdx >= MENU_COUNT) menuIdx = 0;
    } else if (uiState == EDIT_TARGET_ML) {
      cfg.targetMl += step * 0.05f;
      if (cfg.targetMl < 0.05f) cfg.targetMl = 0.05f;
      if (cfg.targetMl > 50.0f) cfg.targetMl = 50.0f;
    } else if (uiState == EDIT_SPEED) {
      int spd = (int)cfg.fastDelayUs + step * 50;
      if (spd < 450)  spd = 450;
      if (spd > 1600) spd = 1600;
      cfg.fastDelayUs = (uint16_t)spd;
    } else if (uiState == CALIB_WAIT_INPUT) {
      float total10 = cfg.mlPerStroke * 10.0f + step * 0.05f;
      if (total10 < 0.10f) total10 = 0.10f;
      if (total10 > 50.0f) total10 = 50.0f;
      cfg.mlPerStroke = total10 / 10.0f;
    }
    uiDirty = true;
  }

  if (digitalRead(PIN_ENC_SW) == LOW && (millis() - lastBtnMs > 250) && isEncBtnConfirmed()) {
    lastBtnMs = millis();
    while (digitalRead(PIN_ENC_SW) == LOW) delay(5);

    if (isAlarmState()) {
      statusId = ST_READY; // Press EC11 to reset alarm
      uiDirty = true;
      return;
    }

    if (uiState == MENU_MAIN) {
      if (menuIdx == 0)      doseVolumeMl(cfg.targetMl);
      else if (menuIdx == 1) runContinuous();
      else if (menuIdx == 2) uiState = EDIT_TARGET_ML;
      else if (menuIdx == 3) uiState = EDIT_SPEED;
      else if (menuIdx == 4) autoHome();
      else if (menuIdx == 5) {
        if (runCalibration10Strokes()) uiState = CALIB_WAIT_INPUT;
      }
      else if (menuIdx == 6) autoCalibrateAngles();
    } else {
      saveConfig();
      statusId = ST_SAVED;
      uiState = MENU_MAIN;
    }
    uiDirty = true;
  }

  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'a' || c == 'A') autoCalibrateAngles();
    else if (c == 'h' || c == 'H') autoHome();
    else if (c == 'd' || c == 'D') doseVolumeMl(cfg.targetMl);
    else if (c == 'c' || c == 'C') {
      if (runCalibration10Strokes()) uiState = CALIB_WAIT_INPUT;
    } else if (c == 'p' || c == 'P') {
      float a = readAngleSafe();
      Serial.print(F("Ang: "));
      if (a < 0.0f) Serial.print(F("ERR"));
      else Serial.print(a, 2);
      Serial.print(F(" | HOME=")); Serial.print(cfg.angHome, 2);
      Serial.print(F(" | MAX_PUSH=")); Serial.print(cfg.angMaxPush, 2);
      Serial.print(F(" | Step/Deg=")); Serial.print(cfg.stepsPerDeg, 2);
      Serial.print(F(" | ml/stroke=")); Serial.println(cfg.mlPerStroke, 3);
    }
  }

  if (uiDirty || (millis() - lastUiMs > 500)) {
    lastUiMs = millis();
    uiDirty = false;
    drawUI();
  }
}

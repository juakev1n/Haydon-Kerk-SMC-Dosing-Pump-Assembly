/*
 * ============================================================================
 *  CUM BOM DINH LUONG CHINH XAC - HAYDON KERK 43F4K & SMC LVM095R
 *  PHIEN BAN: V4.1 PRO OFFICIAL RELEASE
 * ============================================================================
 *
 *  [ SO DO CHAN CHINH THUC - KHOP SCHEMATIC V3 / ARDUINO NANO V3 ]
 *    D2  -> A4988 STEP      (Xung buoc, Full-Step MS1=MS2=MS3=OFF)
 *    D3  -> A4988 DIR       (HIGH = Day xuong / goc giam, LOW = Hut len)
 *    D4  -> A4988 EN        (LOW = Bat dong co, HIGH = Tha long)
 *    D5  -> MOSFET PWM      (HIGH = Mo van xa 1-NC, LOW = Van hut 3-NO)
 *    D6  -> EC11 A / CLK    (INPUT_PULLUP, loc gai 120us)
 *    D7  -> EC11 B / DT     (INPUT_PULLUP, loc gai 120us)
 *    D8  -> EC11 SW         (INPUT_PULLUP, loc giu 25ms / dung 3 mau lien tiep)
 *    D9  -> (Bo trong - da loai bo cong tac hanh trinh)
 *    D10 -> E-STOP          (INPUT_PULLUP, keo GND = dung khan cap, co loc 50us)
 *    A0  -> LED XANH (J10[1]) Luon sang khi he thong binh thuong
 *    A1  -> LED DO   (J10[2]) Nhay 2Hz khi E-STOP / loi he thong
 *    A4  -> I2C SDA         (OLED 0x3C + AS5600 0x36 @ 50 kHz THAT SU)
 *    A5  -> I2C SCL         (Wire timeout 25ms + tu nha bus 9 xung SCL)
 *
 *  [ THONG SO PHAN CUNG CHUAN DA CHOT ]
 *    - XL4015 (24V -> logic): Chinh OUT = 7.5V (7.3V - 7.6V) cap rieng vao
 *                             chan VIN Nano -> AMS1117 xuat 5.00V phang li.
 *    - A4988 driver:          MS1=MS2=MS3=OFF (Full-Step), Vref = 0.35 - 0.45V.
 *    - AS5600 encoder:        Cap 3.3V tu chan 3V3 Nano (R1=0 ohm), dia chi 0x36.
 *    - OLED GM009605 v4.3:    VDD = 5.00V, kem tu hoa 220uF Low-ESR + tu gom 104
 *                             han sat chan OLED (thu tu chan: GND-VDD-SCK-SDA).
 *    - Van SMC LVM095R 24V:   Bat buoc diode dap xung 1N4007 (vach bac -> +24V,
 *                             dau den -> LOAD) chong nhieu cao ap danh treo I2C.
 *
 *  [ LENH SERIAL MONITOR (115200 BAUD) ]
 *    A / a : Chay Auto-Calib 2 bien goc AS5600 (luu EEPROM)
 *    H / h : Ve vi tri HOME
 *    D / d : Bom 1 lan theo luong mL da dat
 *    C / c : Chay chu trinh Calib nuoc 10 nhip
 *    P / p : In thong so goc hien tai & du lieu EEPROM
 *    S / s : Dung khan cap / ngat chu trinh dang chay
 * ============================================================================
 */

#include <Wire.h>
#include <EEPROM.h>
#include <avr/pgmspace.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ================= 1. KHAI BAO CHAN CHINH THUC (KHOP SCHEMATIC V3) ===========
const uint8_t PIN_STEP      = 2;   // A4988 STEP
const uint8_t PIN_DIR       = 3;   // A4988 DIR (HIGH = Day xuong/goc giam, LOW = Hut len/goc tang)
const uint8_t PIN_EN        = 4;   // A4988 EN  (LOW = Bat, HIGH = Tha long)
const uint8_t PIN_VALVE     = 5;   // MOSFET Van SMC 24V
const uint8_t PIN_ENC_A     = 6;   // EC11 A / CLK
const uint8_t PIN_ENC_B     = 7;   // EC11 B / DT
const uint8_t PIN_ENC_SW    = 8;   // EC11 Nut nhan SW
const uint8_t PIN_ESTOP     = 10;  // Nut dung khan cap E-STOP (D9 bo trong)
const uint8_t PIN_LED_GREEN = A0;  // Den Xanh (J10[1]): Luon sang khi he thong OK
const uint8_t PIN_LED_RED   = A1;  // Den Do   (J10[2]): Nhay 2Hz khi E-STOP / loi

const bool VALVE_INVERT     = false; // Doi true neu ong HUT / XA bi nguoc

// ================= 2. HANG SO TOC DO, I2C & CHUYEN PHA =======================
const uint8_t  AS5600_ADDR     = 0x36;
const uint32_t I2C_CLOCK_HZ    = 50000UL;
const uint32_t I2C_TIMEOUT_US  = 25000UL;
const int      START_DELAY_US  = 1900;
const int      DEFAULT_FAST_US = 600;
const int      RAMP_MAX_STEPS  = 70;
const int      FLUID_SETTLE_MS = 25;
const int      VALVE_SWITCH_MS = 20;

// ================= 3. OLED & CAU HINH EEPROM (GIU NGUYEN 100%) ===============
// Ep ca clkDuring & clkAfter = 50 kHz (tranh thu vien mac dinh day len 400 kHz!)
Adafruit_SSD1306 display(128, 64, &Wire, -1, I2C_CLOCK_HZ, I2C_CLOCK_HZ);
bool oledOk = false;

struct Config {
  uint8_t  magic;
  float    mlPerStroke;
  float    targetMl;
  uint16_t fastDelayUs;
  float    angHome;      // Tu cap nhat khi chay 7. AUTO CALIB GOC
  float    angMaxPush;   // Tu cap nhat khi chay 7. AUTO CALIB GOC
  float    stepsPerDeg;  // Tu tinh khi chay 7. AUTO CALIB GOC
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

// ================= 4. DEN BAO, LOC E-STOP, I2C, AS5600 & VAN =================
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
  delayMicroseconds(50); // Loc gai nhieu 24V gia, phan hoi khan cap ~0.05ms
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

  // Phat 9 xung SCL kieu open-drain de nha slave dang giu SDA = LOW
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
  // Tao xung STOP (SDA LOW -> SCL HIGH -> SDA HIGH)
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
    case ST_READY:       out.print(F("SAN SANG")); break;
    case ST_HOMING:      out.print(F("DANG VE HOME...")); break;
    case ST_HOME_OK:     out.print(F("VE HOME OK!")); break;
    case ST_DOSING:      out.print(F("DANG BOM...")); break;
    case ST_DONE:        out.print(F("BOM XONG!")); break;
    case ST_CONT:        out.print(F("LIEN TUC (BAM=DUNG)")); break;
    case ST_STOPPED:     out.print(F("DA DUNG!")); break;
    case ST_CALIB_RUN:   out.print(F("CALIB 10 NHIP...")); break;
    case ST_CALIB_IN:    out.print(F("NHAP ML -> BAM LUU")); break;
    case ST_AUTOCAL_ANG: out.print(F("DO GOC TREN/DUOI...")); break;
    case ST_ANG_OK:      out.print(F("CALIB GOC XONG!")); break;
    case ST_SAVED:       out.print(F("DA LUU EEPROM!")); break;
    case ST_ESTOP:       out.print(F("E-STOP DUNG!")); break;
    case ST_ERR_AS5600:  out.print(F("LOI I2C AS5600!")); break;
    case ST_ERR_LIMIT:   out.print(F("CHAM GIOI HAN!")); break;
    case ST_ERR_STALL:   out.print(F("KET TRUC (STALL)!")); break;
  }
}

void emergencyShutdown(StatusId reason) {
  safeOutputOff();
  statusId = reason;
  digitalWrite(PIN_LED_GREEN, LOW);
  digitalWrite(PIN_LED_RED, HIGH);
  Serial.print(F("!!! DUNG: "));
  printStatusText(Serial, reason);
  Serial.println();
  uiDirty = true;
}

void lockOledRegisters() {
  // Neo cung thanh ghi SSD1306 chong nhay khung / cuon rac / tat man do nhieu I2C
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

// ================= 5. CHAY 1 HOI DUT KHOAT + CLOSED-LOOP =====================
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

// ================= 6. TU DONG DO & CALIB 2 BIEN GOC ==========================
bool autoCalibrateAngles() {
  const int     PROBE_STEPS    = 35;
  const int     PROBE_DELAY_US = 1200;
  const uint8_t MAX_PROBES     = 45;

  statusId = ST_AUTOCAL_ANG;
  drawUI();
  Serial.println(F("=== BAT DAU AUTO-CALIB GOC AS5600 ==="));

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

  Serial.print(F("Dinh: ")); Serial.print(topHard, 2);
  Serial.print(F(" | Day: ")); Serial.print(botHard, 2);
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

// ================= 7. CAC CHU TRINH BOM LIEN MACH ============================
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

// ================= 8. EEPROM & HIEN THI OLED =================================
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
  display.print(F("Goc:"));
  if (ang < 0.0f) {
    display.print(F("ERR"));
  } else {
    display.print(ang, 1);
    display.print(F(" (")); display.print((int)pct); display.print(F("%)"));
  }

  display.setCursor(0, 10);
  display.print(F("Bom:")); display.print(cfg.targetMl, 2);
  display.print(F("ml | ")); display.print(cfg.fastDelayUs); display.print(F("us"));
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
        case 0: display.print(F("1. BOM 1 LAN")); break;
        case 1: display.print(F("2. CHAY LIEN TUC")); break;
        case 2: display.print(F("3. CHINH LUONG ML")); break;
        case 3: display.print(F("4. TOC DO: ")); display.print(cfg.fastDelayUs); display.print(F(" us")); break;
        case 4: display.print(F("5. VE HOME (AS5600)")); break;
        case 5: display.print(F("6. CALIB NUOC 10X")); break;
        case 6: display.print(F("7. AUTO CALIB GOC")); break;
      }
    }
    display.setTextColor(SSD1306_WHITE);
  } else if (uiState == EDIT_TARGET_ML) {
    display.setCursor(0, 23);
    display.print(F("XOAY CHINH ML BOM:"));
    display.setTextSize(2);
    display.setCursor(8, 35);
    display.print(cfg.targetMl, 2); display.print(F(" ml"));
    display.setTextSize(1);
  } else if (uiState == EDIT_SPEED) {
    display.setCursor(0, 23);
    display.print(F("TOC DO (NHO=NHANH):"));
    display.setTextSize(2);
    display.setCursor(12, 35);
    display.print(cfg.fastDelayUs); display.print(F(" us"));
    display.setTextSize(1);
  } else if (uiState == CALIB_WAIT_INPUT) {
    display.setCursor(0, 23);
    display.print(F("TONG ML CUA 10 NHIP:"));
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
  if (cur2 != cur) return 0; // Bo qua gai nhieu cao tan tren D6/D7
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

  Serial.println(F("=== BOM DINH LUONG V4.1 PRO OFFICIAL RELEASE ==="));
  Serial.println(F("Lenh: A=CalibGoc H=Home D=Bom C=Calib10X P=Info S=Dung"));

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
    if (isAlarmState()) statusId = ST_READY; // Xoay EC11 de xoa canh bao Do -> bat lai Xanh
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
      statusId = ST_READY; // Bam EC11 de reset canh bao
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
      Serial.print(F("Goc: "));
      if (a < 0.0f) Serial.print(F("ERR"));
      else Serial.print(a, 2);
      Serial.print(F(" | HOME=")); Serial.print(cfg.angHome, 2);
      Serial.print(F(" | MAX_PUSH=")); Serial.print(cfg.angMaxPush, 2);
      Serial.print(F(" | Step/Deg=")); Serial.print(cfg.stepsPerDeg, 2);
      Serial.print(F(" | ml/nhip=")); Serial.println(cfg.mlPerStroke, 3);
    }
  }

  if (uiDirty || (millis() - lastUiMs > 500)) {
    lastUiMs = millis();
    uiDirty = false;
    drawUI();
  }
}

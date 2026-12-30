# CHECKLIST SƠ ĐỒ ĐẤU NỐI & VẼ SCHEMATIC: CỤM BƠM ĐỊNH LƯỢNG HAYDON KERK & SMC

Tài liệu này tổng hợp chuẩn **Netlist từng dây**, **Net Label**, **quy hoạch chân không xung đột** và **checklist kiểm tra lỗi ERC** để vẽ Schematic hoàn chỉnh (EasyEDA / KiCad / Proteus) cho hệ thống bơm định lượng:
- **Kiến trúc:** Khối lõi **Arduino Nano V3** (chạy độc lập đầy đủ chức năng) + **Khối mở rộng IoT tùy chọn `ESP32-CAM`** giao tiếp qua UART.
- **Hệ thống nguồn:** **Nguồn tổng `24VDC` duy nhất** + mạch hạ áp **`XL4015` (`24V → 5.0V`)** nuôi toàn bộ mạch điều khiển.

---

## 1. Sơ Đồ Khối Tổng Thể (System Block Diagram)

```mermaid
flowchart LR
    subgraph PWR["KHỐI NGUỒN (STAR GROUND)"]
        J24["Nguồn 24VDC (2A-3A)"] --> F1["Cầu chì F1 (3A)"] --> SWP["Công tắc tổng SW_PWR"]
        SWP -->|"+24V_PWR + C1 (220-470uF)"| RAIL24["Bus +24V_PWR"]
        RAIL24 --> XL["Buck XL4015 (Chỉnh 5.00V)"]
        XL -->|"+5V_SYS"| RAIL5["Bus +5V_SYS"]
    end

    subgraph CORE["KHỐI LÕI: ARDUINO NANO V3 & CƠ CẤU CHẤP HÀNH"]
        NANO["Arduino Nano V3 (ATmega328P)"]
        RAIL5 -->|"Qua Jumper JP_5V"| NANO

        NANO -->|"STEP(D2), DIR(D3), EN(D4)"| SHIELD["Đế mở rộng A4988"]
        RAIL24 -->|"VIN"| SHIELD
        RAIL5 -->|"Logic 5V"| SHIELD
        SHIELD -->|"2B/2A Xanh, 1A/1B Đỏ"| MOTOR["Haydon Kerk 43F4K"]

        NANO -->|"VALVE_PWM (D5)"| MOS["MOSFET LR7843 / AOD4184 (Opto)"]
        RAIL24 -->|"DC+"| MOS
        MOS -->|"OUT+/OUT- + D_FLYBACK (Schottky ≥40V)"| VALVE["Van SMC LVM095R-5C-Q (24VDC)"]

        NANO <-->|"I2C: SDA(A4), SCL(A5)"| OLED["OLED GM009605 v4.3 (GND-VDD-SCK-SDA)"]
        RAIL5 --> OLED

        ENC["Rotary Encoder KY-040 / EC11"] -->|"CLK(D6), DT(D7), SW(D8)"| NANO
        HOME["Limit Switch HOME (KW11-3Z)"] -->|"NO -> D9 (GND)"| NANO
        ESTOP["Keycap E-STOP (Switch cơ)"] -->|"D10 (GND)"| NANO
    end

    subgraph IOT["KHỐI MỞ RỘNG TÙY CHỌN: IoT & LIVESTREAM (Gắn qua Header JP_CAM)"]
        style IOT stroke-dasharray: 5 5
        CAM["ESP32-CAM (Wi-Fi + Camera)"]
        RAIL5 -->|"5V + C_CAM 470uF"| CAM
        CAM -->|"GPIO14 (TX 3.3V) -> D11"| NANO
        NANO -->|"D12 (TX 5V) -> Cầu phân áp 1kΩ/2kΩ -> GPIO15 (RX)"| CAM
    end
```

---

## 2. Bảng Quy Hoạch Chân Tổng Thể (`Master Pinout & Net Labels` — Arduino Nano V3)

> [!NOTE]
> Dùng trực tiếp cột **Net Label (Schematic)** khi vẽ dây trong EasyEDA / KiCad để tránh rối dây giao cắt và đảm bảo không trùng chân nào trên Arduino Nano.

| Chân Nano V3 | Hướng | Net Label (Schematic) | Kết nối đích | Ghi chú kỹ thuật |
| :--- | :--- | :--- | :--- | :--- |
| **`D0 (RX)`** | — | *(Không dùng)* | Để trống | Dành riêng cho USB nạp code & Serial Monitor debug |
| **`D1 (TX)`** | — | *(Không dùng)* | Để trống | Dành riêng cho USB nạp code & Serial Monitor debug |
| **`D2`** | OUT | `STEP_A4988` | Đế A4988 – Hàng Vàng chân giữa (`STEP`) | Xuất xung bước điều khiển motor |
| **`~D3`** | OUT | `DIR_A4988` | Đế A4988 – Hàng Vàng chân phải (`DIR`) | Đảo chiều tịnh tiến lên/xuống |
| **`D4`** | OUT | `EN_A4988` | Đế A4988 – Hàng Vàng chân trái (`EN`) | `LOW` = Bật giữ lực; `HIGH` = Thả lỏng chống nóng |
| **`~D5`** *(PWM)* | OUT | `VALVE_PWM` | Module MOSFET `LR7843`/`AOD4184` (`PWM`/`IN+`) | Hỗ trợ băm xung Peak & Hold cho van SMC 24V |
| **`~D6`** | IN | `ENC_CLK` | Rotary Encoder chân `CLK` (hoặc `A`) | Đọc xung xoay (dùng `INPUT_PULLUP`) |
| **`D7`** | IN | `ENC_DT` | Rotary Encoder chân `DT` (hoặc `B`) | Đọc chiều xoay (dùng `INPUT_PULLUP`) |
| **`D8`** | IN | `ENC_SW` | Rotary Encoder chân nút nhấn `SW` | Nối `GND` khi bấm (dùng `INPUT_PULLUP`) |
| **`~D9`** | IN | `HOME_SW` | Công tắc hành trình `KW11-3Z` (chân `NO`) | Chân `COM` nối `GND`, dùng `INPUT_PULLUP` |
| **`~D10`** | IN | `ESTOP_SW` | Nút dừng khẩn cấp Keycap bàn phím cơ | Chân còn lại nối `GND`, dùng `INPUT_PULLUP` |
| **`~D11`** *(Opt)* | IN | `CAM_TX_TO_NANO_RX` | `ESP32-CAM` chân `GPIO14` (qua `JP_CAM`) | `SoftwareSerial RX` (3.3V kích hợp lệ mức HIGH 5V) |
| **`D12`** *(Opt)* | OUT | `NANO_TX_5V` | Đầu vào `R1 (1kΩ)` cầu phân áp → `GPIO15` | `SoftwareSerial TX` (hạ áp xuống `3.3V` cho ESP32) |
| **`D13`** | — | *(Dự phòng)* | `LED_BUILTIN` | Có thể tận dụng báo trạng thái chạy |
| **`A4`** | BIDIR | `I2C_SDA` | OLED `GM009605 v4.3` – Chân 4 (`SDA`) | I2C Data |
| **`A5`** | OUT | `I2C_SCL` | OLED `GM009605 v4.3` – Chân 3 (`SCK`) | I2C Clock |
| **`A0–A3, A6–A7`** | — | *(Dự phòng)* | Để trống | Mở rộng cảm biến pH / TDS / mực nước |
| **`+5V`** | PWR | `+5V_SYS` | Đầu ra `XL4015` **qua Jumper `JP_5V`** | Rút `JP_5V` khi cắm cáp USB nạp code vào Nano |
| **`GND`** | PWR | `GND` | Bus `GND` chung (Star Ground) | Nối chung tất cả các khối |

---

## 3. Checklist Đấu Nối Chi Tiết Từng Khối (Pin-to-Pin Netlist)

### Khối 1: Nguồn Tổng `24VDC` & Hạ Áp `XL4015 (24V → 5.0V)`
- [ ] **Ngõ vào 24VDC:** Cực dương Adapter/Nguồn tổ ong `24VDC (2A–3A)` vào chân `+` domino/jack **`J_24V_IN`** → qua cầu chì **`F1 (3A)`** → qua công tắc nguồn tổng **`SW_PWR`** → tạo Net **`+24V_PWR`**.
- [ ] **Mass nguồn tổng:** Cực âm nguồn `24VDC` vào chân `-` của **`J_24V_IN`** → nối thẳng vào điểm gốc **`GND` (Star Ground)**.
- [ ] **Tụ lọc nguồn tổng `C1`:** Mắc tụ hóa **`220µF – 470µF / 35V` (khuyên dùng `50V`)** giữa **`+24V_PWR`** (`+`) và **`GND`** (`-`) ngay sau công tắc `SW_PWR`.
- [ ] **Phân nhánh bus `+24V_PWR` (3 nhánh):**
  - [ ] Nhánh 1 → Domino **`VIN`** trên Đế mở rộng A4988.
  - [ ] Nhánh 2 → Chân **`IN+`** của module hạ áp **`XL4015`**.
  - [ ] Nhánh 3 → Chân **`DC+`** (hoặc `VIN+`) của Module MOSFET lái van SMC.
- [ ] **Mạch hạ áp `XL4015`:**
  - [ ] `XL4015 IN+` ← **`+24V_PWR`**, `XL4015 IN-` ← **`GND`**.
  - [ ] `XL4015 OUT+` → tạo Net **`+5V_SYS`** *(Bắt buộc chỉnh biến trở đo đúng `5.00V` bằng VOM trước khi cắm tải!)*.
  - [ ] `XL4015 OUT-` → **`GND`**.
- [ ] **Phân nhánh bus `+5V_SYS`:**
  - [ ] Nhánh 1 → Chân **`+5V` Arduino Nano** đi qua **Jumper cách ly 2 chân `JP_5V`**.
  - [ ] Nhánh 2 → **Hàng Đỏ (`V`)** trên Đế mở rộng A4988.
  - [ ] Nhánh 3 → Chân 2 (**`VDD`**) trên màn hình OLED `GM009605 v4.3`.
  - [ ] Nhánh 4 → Chân **`+` / `VCC`** của module Rotary Encoder `KY-040` *(nếu dùng công tắc xoay **`EC11` rời 5 chân** thì bỏ qua nhánh này, không cần cấp 5V)*.
  - [ ] Nhánh 5 *(Khối IoT tùy chọn)* → Chân **`5V`** trên `ESP32-CAM` (qua Header `JP_CAM`).

---

### Khối 2: Động Cơ Bước `Haydon Kerk 43F4K` & `Đế Mở Rộng A4988`
- [ ] **Nguồn động lực Đế A4988 (Domino xanh lá góc trên trái):**
  - [ ] Lỗ trái (**`VIN`**) ← **`+24V_PWR`**.
  - [ ] Lỗ phải (**`GND`**) ← **`GND`**.
- [ ] **Tín hiệu điều khiển (Cụm 3 hàng góc dưới phải):**
  - [ ] Hàng Vàng – chân giữa (**`STEP`**) ← **`D2`** (`STEP_A4988`).
  - [ ] Hàng Vàng – chân phải (**`DIR`**) ← **`~D3`** (`DIR_A4988`).
  - [ ] Hàng Vàng – chân trái (**`EN`**) ← **`D4`** (`EN_A4988`).
  - [ ] Hàng Đỏ (**`V`** – 1 chân bất kỳ) ← **`+5V_SYS`**.
  - [ ] Hàng Đen (**`G`** – 1 chân bất kỳ) ← **`GND`**.
- [ ] **Giắc cắm motor 4 chân màu trắng (`2B - 2A - 1A - 1B` từ trái sang phải):**
  - [ ] Chân **`2B`** & **`2A`** → **Cặp dây Xanh** của motor Haydon Kerk `43F4K`.
  - [ ] Chân **`1A`** & **`1B`** → **Cặp dây Đỏ** của motor Haydon Kerk `43F4K`.
- [ ] **Cấu hình công tắc DIP vi bước (`MS3 - MS2 - MS1` bên trái đế):**
  - [ ] Chế độ test nhanh / lực đẩy cực đại: **`0 - 0 - 0`** (Full-Step, `200 bước/vòng`).
  - [ ] Chế độ chạy mượt khuyến nghị: **`1 - 1 - 1`** (1/16 Microstep, `3200 bước/vòng`).

---

### Khối 3: Van Điện Từ `SMC LVM095R-5C-Q (24VDC)` & Mạch Công Suất MOSFET
- [ ] **Phía tín hiệu điều khiển (Opto Input) trên Module MOSFET (`LR7843` / `AOD4184`):**
  - [ ] Chân **`PWM`** (hoặc `IN+` / `SIG`) ← **`~D5`** (`VALVE_PWM`).
  - [ ] Chân **`GND`** (hoặc `IN-`) ← **`GND`**.
- [ ] **Phía đóng/ngắt công suất `24VDC`:**
  - [ ] Chân **`DC+`** ← **`+24V_PWR`**.
  - [ ] Chân **`DC-`** ← **`GND`**.
  - [ ] Chân **`OUT+`** → Dây Đỏ (`+`) cuộn hút van **SMC LVM095R-5C-Q**.
  - [ ] Chân **`OUT-`** → Dây Đen (`-`) cuộn hút van **SMC LVM095R-5C-Q**.
- [ ] **Diode dập xung ngược `D_FLYBACK` (BẮT BUỘC chống treo OLED/Arduino):**
  - [ ] Chọn **Diode Schottky sẵn có chịu áp `≥ 40V`** (`1N5819`, `SS14`, `SS34`, `SB560`... — **TUYỆT ĐỐI KHÔNG dùng `1N5817` loại `20V`**; nếu không có Schottky `≥ 40V` thì thay bằng `1N4007`).
  - [ ] Mắc song song sát 2 cực cuộn dây van (`OUT+` và `OUT-`):
    - **Đầu có vạch bạc/trắng (`Cathode`)** → nối về **`OUT+`** (`+24V`).
    - **Đầu không có vạch (`Anode`)** → nối về **`OUT-`**.
- [ ] **Ghi chú ánh xạ 3 cổng thủy lực trên bản vẽ Schematic (để khớp Firmware):**
  - [ ] Cổng **`3 (NO)`** (bên phải, đai đen): Đường Hút (mở tự nhiên khi van ngắt điện).
  - [ ] Cổng **`2 (COM)`** (ở giữa mặt đáy): Ăn ngầm vào buồng màng bơm.
  - [ ] Cổng **`1 (NC)`** (bên trái, đầu vàng): Đường Xả định lượng (chỉ mở khi `D5` kích `24V`).

---

### Khối 4: Giao Diện Cục Bộ & Công Tắc An Toàn
- [ ] **Màn hình OLED `GM009605 v4.3` (LƯU Ý THỨ TỰ CHÂN ĐẶC BIỆT `GND` ĐỨNG ĐẦU):**
  - [ ] Chân 1 (**`GND`**) → **`GND`**.
  - [ ] Chân 2 (**`VDD`**) ← **`+5V_SYS`**.
  - [ ] Chân 3 (**`SCK`**) ← **`A5`** (`I2C_SCL`).
  - [ ] Chân 4 (**`SDA`**) ↔ **`A4`** (`I2C_SDA`).
- [ ] **Rotary Encoder (Chọn 1 trong 2 kiểu đóng gói dưới đây):**
  - *Kiểu A — Module **`KY-040`** (5 chân):*
    - [ ] `CLK` → **`~D6`** (`ENC_CLK`).
    - [ ] `DT` → **`D7`** (`ENC_DT`).
    - [ ] `SW` → **`D8`** (`ENC_SW`).
    - [ ] `+` (VCC) ← **`+5V_SYS`**.
    - [ ] `GND` → **`GND`**.
  - *Kiểu B — Núm **`EC11` rời** (5 chân cơ học, không cần nguồn 5V):*
    - [ ] Nhóm 3 chân – Chân bìa trái (**`A`**) → **`~D6`** (`ENC_CLK`).
    - [ ] Nhóm 3 chân – Chân giữa (**`C`**) → **`GND`**.
    - [ ] Nhóm 3 chân – Chân bìa phải (**`B`**) → **`D7`** (`ENC_DT`).
    - [ ] Nhóm 2 chân – Chân 1 (**`SW1`**) → **`D8`** (`ENC_SW`).
    - [ ] Nhóm 2 chân – Chân 2 (**`SW2`**) → **`GND`**.
- [ ] **Công tắc hành trình `HOME` (`Micro Switch KW11-3Z`):**
  - [ ] Chân **`COM`** → **`GND`**.
  - [ ] Chân **`NO`** (Thường mở) → **`~D9`** (`HOME_SW`). *(Chân `NC` bỏ trống)*.
  - [ ] *(Khuyên thêm khi vẽ PCB/Schematic)* Mắc tụ gốm lọc dội/chống nhiễu **`C_HOME (100nF)`** song song giữa **`HOME_SW`** (`D9`) và **`GND`**.
- [ ] **Nút dừng khẩn cấp `E-STOP` (Switch bàn phím cơ 2 chân + Keycap):**
  - [ ] Chân 1 → **`~D10`** (`ESTOP_SW`).
  - [ ] Chân 2 → **`GND`**.
  - [ ] *(Khuyên thêm khi vẽ PCB/Schematic)* Mắc tụ gốm chống nhiễu **`C_ESTOP (100nF)`** song song giữa **`ESTOP_SW`** (`D10`) và **`GND`**.

---

### Khối 5 *(Mở Rộng IoT Tùy Chọn)*: Ghép Đôi `ESP32-CAM` Qua UART
> Dùng **`GPIO14` (TX)** và **`GPIO15` (RX)** trên `ESP32-CAM` làm cổng UART1 để giữ trống hoàn toàn `GPIO1/GPIO3` (`U0TXD/U0RXD`) cho đế nạp `ESP32-CAM-MB`. Vẽ qua Header 4 chân **`JP_CAM`** (`5V`, `GND`, `CAM_TX`, `CAM_RX`) để có thể cắm/rút rời khối IoT bất cứ lúc nào.

- [ ] **Nguồn nuôi `ESP32-CAM` (chống sập nguồn Brownout khi phát Wi-Fi + Camera):**
  - [ ] Chân **`5V`** của `ESP32-CAM` (qua chân 1 `JP_CAM`) ← **`+5V_SYS`**.
  - [ ] Chân **`GND`** của `ESP32-CAM` (qua chân 2 `JP_CAM`) → **`GND`**.
  - [ ] Mắc song song cặp tụ lọc **`C_CAM (tụ hóa 470µF/10V)`** + **`C_CAM2 (tụ gốm 100nF)`** sát ngay chân `5V` và `GND` của `ESP32-CAM`.
- [ ] **Chiều truyền `ESP32-CAM → Arduino Nano` (`3.3V → 5V` nối thẳng):**
  - [ ] Chân **`GPIO14` (`U1TXD`)** của `ESP32-CAM` (qua chân 3 `JP_CAM`) → **`~D11`** (`CAM_TX_TO_NANO_RX`).
- [ ] **Chiều truyền `Arduino Nano → ESP32-CAM` (`5V → 3.3V` BẮT BUỘC QUA CẦU PHÂN ÁP):**
  - [ ] Chân **`D12`** (`NANO_TX_5V`) → đầu 1 của điện trở **`R1 (1kΩ)`**.
  - [ ] Đầu 2 của **`R1 (1kΩ)`** → tạo Net **`NANO_TX_3V3`** (nối qua chân 4 `JP_CAM` vào chân **`GPIO15` (`U1RXD`)** của `ESP32-CAM`).
  - [ ] Từ Net **`NANO_TX_3V3`** nối qua điện trở **`R2 (2kΩ)`** → xuống **`GND`**.
  - *Kiểm tra toán học cầu phân áp:*
    $$V_{\text{RX\_ESP32}} = 5\text{V} \times \frac{R_2}{R_1 + R_2} = 5 \times \frac{2\text{k}\Omega}{1\text{k}\Omega + 2\text{k}\Omega} = 3.33\text{V}$$

---

## 4. Danh Sách Linh Kiện Phụ Trợ Trên Schematic (Passive & Protection BOM)

| Ký hiệu Schematic | Tên linh kiện | Giá trị / Thông số | Số lượng | Chức năng |
| :--- | :--- | :--- | :--- | :--- |
| **`F1`** | Cầu chì nguồn tổng | `3A` (chậm hoặc tự phục hồi) | 1 | Bảo vệ quá dòng/ngắn mạch đầu vào `24VDC` |
| **`SW_PWR`** | Công tắc nguồn tổng | Công tắc gạt/bập bênh `≥ 3A` | 1 | Ngắt/mở toàn bộ cụm bơm |
| **`JP_5V`** | Jumper cách ly nguồn `5V` | Header đực `2P - 2.54mm` + Nắp nối | 1 | Rút nắp khi cắm cáp Type-C nạp code cho Nano |
| **`JP_CAM`** | Header kết nối khối IoT | Header `4P - 2.54mm` | 1 | Cắm/rút rời module `ESP32-CAM` |
| **`D_FLYBACK`** | Diode dập xung ngược | Schottky **`≥ 40V`** (`1N5819` / `SS14` / `SS34`) hoặc `1N4007` | 1 | Dập xung cảm ứng cuộn hút van SMC `24V` |
| **`R1`** | Điện trở cầu phân áp trên | `1kΩ` – `1/4W` (1% hoặc 5%) | 1 | Hạ áp tín hiệu `TX` từ `D12` Nano (`5V → 3.3V`) |
| **`R2`** | Điện trở cầu phân áp dưới | `2kΩ` (hoặc `2.2kΩ`) – `1/4W` | 1 | Hạ áp tín hiệu `TX` từ `D12` Nano (`5V → 3.3V`) |
| **`C1`** | Tụ hóa lọc nguồn `24V` | `220µF – 470µF / 35V` (khuyên `50V`) | 1 | Ổn định áp `24V` khi motor và van đóng/ngắt |
| **`C_CAM`** | Tụ hóa lọc nguồn `ESP32-CAM` | `470µF / 10V` (hoặc `16V`) | 1 | Chống sập nguồn Brownout khi bật Wi-Fi + Camera |
| **`C_HOME, C_ESTOP, C_CAM2`** | Tụ gốm chống dội / lọc nhiễu | `100nF (104)` – `50V` | 3 | Chống nhiễu giả cho `D9`, `D10` và lọc cao tần cho `ESP32-CAM` |

---

## 5. Checklist Kiểm Tra Lỗi Schematic & An Toàn Trước Khi Đóng Điện (ERC Checklist)

- [ ] **Check OLED `GM009605 v4.3`:** Chân 1 phải là **`GND`**, chân 2 là **`VDD (+5V)`** (tuyệt đối không dùng footprint OLED đại trà có thứ tự `VCC - GND` ở chân 1-2!).
- [ ] **Check cực tính `D_FLYBACK`:** Vạch bạc (`Cathode`) hướng về **`OUT+ (+24V)`**, nếu vẽ ngược sẽ ngắn mạch nguồn `24V` qua MOSFET ngay khi mở van!
- [ ] **Check điện áp Diode Schottky:** Xác nhận đúng mã **`≥ 40V`** (`1N5819`, `SS14`, `SS34`, `SB560`...), không dùng `1N5817` (`20V`) trên đường `24V`.
- [ ] **Check nguồn `XL4015` trước khi ghép tải:** Đảm bảo có ghi chú test chỉnh `OUT+ = 5.00V` không tải trước khi đóng Jumper `JP_5V`.
- [ ] **Check xung đột nguồn khi nạp code Nano:** Có **`JP_5V`** để ngắt đường `+5V_SYS` từ `XL4015` khỏi chân `+5V` của Arduino Nano mỗi khi cắm cáp Type-C máy tính.
- [ ] **Check mức logic UART `ESP32-CAM`:** Chân `D12` của Nano (`5V`) **bắt buộc** đi qua cầu phân áp `R1 (1kΩ)` / `R2 (2kΩ)` trước khi vào `GPIO15 (RX)` của `ESP32-CAM`.
- [ ] **Check đi dây Mass (Star Ground):** Dây `GND` công suất từ Đế A4988 và MOSFET hồi thẳng về cực âm nguồn `24V` (hoặc tụ `C1`), không đi chung đường mạch nhỏ với `GND` của màn hình OLED và công tắc `HOME/E-STOP` để tránh nhiễu động cơ làm treo màn hình.
- [ ] **Check `Vref` driver A4988:** Giới hạn dòng motor ở mức `70–80%` dòng định mức của Haydon Kerk `43F4K` để bảo vệ buồng keo RTV và màng bơm khỏi quá áp.

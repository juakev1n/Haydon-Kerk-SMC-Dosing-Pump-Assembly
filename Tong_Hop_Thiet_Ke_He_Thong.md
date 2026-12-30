# TỔNG HỢP THIẾT KẾ HỆ THỐNG (MASTER SUMMARY)
## Cụm Bơm Định Lượng Haydon Kerk 43F4K & SMC (Closed-Loop V3.4 · Vỏ Hộp Solid V2.5)

> **Cập nhật cuối:** 23/12/2026  
> **Trạng thái cơ khí:** `RELEASED (V2.5)` — Khối đặc **B-Rep Solid `.STEP`** dựng bằng **`Build123d 0.12.0` + `OpenCASCADE 7.9.3.1.1`**, **0 va chạm**, **20/20 hốc nam châm OK**, **3/3 file `.STL` kín nước (`watertight = True`)** cho **Bambu Lab A1 mini**.  
> **Trạng thái điện / firmware:** `V3.4` (chạy độc lập bằng `Arduino Nano V3` + vòng kín `AS5600` + `OLED GM009605` + `EC11` + `E-STOP` + tùy chọn 2 đèn `NXD-211 12V`).

---

## 1. Tổng Quan Kiến Trúc Hệ Thống

```mermaid
flowchart TB
    STEEL["Tấm thép nguyên bản (54.0 × 74.6 mm) + Buồng màng bơm + Van SMC 24V (làm nắp trên)"]
    C1["CASE 1 — Upper_Motor_Housing (54.0 × 74.6 × 77.2 mm)<br/>• Mở nắp trên tại Z=+75.0 (tấm thép đậy kín)<br/>• Chứa Motor 43F4K + STL_1/2/3 + Encoder AS5600<br/>• 4 hốc nam châm đáy Ø5.2×2.2 + 2 lỗ thông dây chống nhiễu"]
    C2["CASE 2 — Lower_Console_Body (144.1 × 74.6 × 70.0 mm)<br/>• Mặt nghiêng 45°: [LED Xanh] [OLED 25.1×17.4] [LED Đỏ] / [E-STOP] [EC11]<br/>• Vách sau: DC-005 (9.5×11.5) + Cửa sổ USB-C (12.5×7.5, Z=-43.7)<br/>• 4 hốc nam châm trên + 6 hốc dưới + khe thoát gió 5×2"]
    C3["CASE 3 — Bottom_Service_Lid (144.1 × 74.6 × 12.0 mm)<br/>• Tấm đáy dày 3.0 mm + gờ định vị 2.2 mm + 6 hốc nam châm trên<br/>• 14 trụ bắt mạch 3 vùng phẳng: PCB 4×6 (4×M2 cao 9 mm), A4988, MOSFET, XL4015 (2 trụ chéo)<br/>• 5 khe hút gió dưới A4988 + 4 hốc chân cao su Ø10.4×1.0"]

    STEEL --> C1 -->|"4 cặp nam châm Ø5×2"| C2 -->|"6 cặp nam châm Ø5×2"| C3
```

### Cấu hình phần cứng lõi
- **Động cơ tuyến tính:** `Ametek Haydon Kerk 43F4K` (`42.3 × 42.3 × 34.0 mm`, 4 dây lưỡng cực: cặp Đỏ & cặp Xanh, trục vít me *Non-captive*).
- **Van vi lưu:** `SMC LVM095R-5C-Q` (`24VDC`, 3 cổng: `3 NO` hút, `2 COM` buồng bơm, `1 NC` xả).
- **Cơ cấu Encoder vòng kín `AS5600`:**
  - `STL_1_Screw_Tip_Cap.stl` (`Ø8.4 × 5.5 mm`, lỗ `Ø4.15 mm`) chụp đầu trục vít me.
  - `STL_2_Lever_Arm.stl` (`21.2 × 10.0 × 5.0 mm`) tay đòn gắn nam châm `Ø4.4 mm` & lò xo `Ø4.8 mm`.
  - `STL_3_Motor_Clamp_Mount.stl` (`47.0 × 56.5 × 32.5 mm`) khung kẹp chữ H ôm thân motor & bo `AS5600`.
- **Khối điều khiển & nguồn:** `Arduino Nano V3` (ATmega328P, USB-C) trên bo lỗ **`40 × 60 mm`** · Driver **`A4988`** + đế mở rộng (`42 × 42 mm`) · Hạ áp **`XL4015 HW-64`** (`24V → 5.00V`, **`24.0 × 54.0 mm`**) · Module **`MOSFET` Opto** (`34 × 17 mm`) · **`OLED GM009605`** · Nút **`E-STOP`** (switch cơ Cherry MX) · Núm **`EC11`** · **`2× Đèn báo NXD-211 12V`** (Xanh/Đỏ) · Jack nguồn **`DC-005`**.

---

## 2. Đặc Tả Cơ Khí Bộ Vỏ 3 Mảnh (V2.5 — Solid B-Rep)

- **Kích thước tổng thể lắp hoàn chỉnh:** **`144.1 × 74.6 × 148.0 mm`** (`X:[-92.0, +52.1]`, `Y:[-72.6, +2.0]`, `Z:[-73.0, +75.0]`).
- **Tất cả 3 mảnh nằm gọn trong khổ in `180 × 180 × 180 mm` của Bambu Lab A1 mini.**
- **Chuẩn tọa độ:** `Z = 0.0` (mặt ghép Case 1 ↔ Case 2) · `Z = -70.0` (mặt ghép Case 2 ↔ Case 3) · `Z = -73.0` (mặt đáy ngoài).

### 2.1. Case 1 — `Upper_Motor_Housing` (`54.0 × 74.6 × 77.2 mm`, `51 760 mm³`)
- **Bám khít khổ tấm thép nguyên bản `54.0 × 74.6 mm`** (`X:[-1.9, +52.1]`, `Y:[-72.6, +2.0]`), thành **`2.0 mm`** (lòng trong **`50.0 × 70.6 × 72.5 mm`**), **mở nắp trên hoàn toàn tại `Z = +75.0`** để tấm thép làm nắp đậy.
- **3 ống trụ thép zin:** `(3.20, -3.20)`, `(45.30, -3.20)`, `(10.20, -67.80)` — đường kính ngoài `Ø9.4 mm`, lỗ xuyên `Ø6.40 mm`, hốc đáy `Ø7.60 × 6.10 mm` (`Z:[0, 6.1]`).
- **Gờ định vị đáy:** cao `2.2 mm`, thành `1.8 mm`, khe hở lắp trượt `0.25 mm`/cạnh trong lỗ mở mặt trên Case 2 (`X:[7.5, 42.5]`, `Y:[-62.0, -8.5]`).
- **4 hốc nam châm `Ø5.20 × 2.20 mm` (hướng xuống ở `Z = 0.0`):** `(47.0, -14.0)`, `(47.0, -64.0)`, `(2.5, -53.0)`, `(2.5, -18.0)`.
- **2 lỗ thông dây tách riêng (chống nhiễu EMI):**
  - Công suất (4 dây motor + 2 dây van SMC): hiện `Ø14.0 mm` tại `(32.0, -51.5)`.
  - Tín hiệu `AS5600` (5 dây I2C): hiện `Ø9.0 mm` tại `(16.5, -22.0)`.
  - > **Lưu ý trước khi in Case 1 với giắc `JST XH2.54`:** nên nới trong Fusion 360 trước khi in:
    > - **Lỗ trái (Encoder 5P JST):** khe **`17.5 × 8.0 mm`** *(hoặc kéo lỗ tròn **`Ø17.5–18.0 mm`**)*.
    > - **Lỗ phải (Motor 4P JST + 2 dây van):** khe **`16.0 × 9.0 mm`** *(hoặc kéo lỗ tròn **`Ø16.0 mm`**, dịch tâm vào trong `1.5–2 mm` để không lẹm vào gờ lồng)*.

### 2.2. Case 2 — `Lower_Console_Body` (`144.1 × 74.6 × 70.0 mm`, `74 595 mm³`)
- **Phẳng cạnh tuyệt đối `74.6 mm`**, thành **`2.2 mm`** (`inner Y:[-70.4, -0.2]`, `inner X:[-89.8, +49.9]`), kéo dài về trước `-X` tới `-92.0 mm`, **cao `70.0 mm`** (đã nâng `+5 mm` để 2 đèn `NXD-211` dài `44 mm` không cấn `A4988`).
- **Mặt nghiêng điều khiển `45°`** (từ `(-92, -50)` lên `(-42, 0)`, dài mặt nghiêng `70.71 mm`, đã bù trừ hao FDM **`+0.4–0.5 mm`**):

| Linh kiện | Vị trí (`u` dọc nghiêng, `v` ngang từ giữa) | Kích thước lỗ & hốc (V2.5) | Ghi chú lắp đặt |
| :--- | :---: | :--- | :--- |
| **`OLED GM009605`** | `u = 48.0, v = 0.0` | Cửa sổ **`25.1 × 17.4 mm`** · Viền âm `27.2 × 19.5 × 0.5 mm` *(gờ đặc `1.4 mm`)* · Hốc PCB sau **`25.2 × 27.5 × 4.2 mm`** + khe thoát 4 mối hàn `14.0 × 5.0 mm` | Bo `24.7 × 27.0 mm`, kính `24.7 × 17.0 mm`, dán **keo nến** mặt sau thẩm mỹ không lộ ốc |
| **`2× Đèn NXD-211 12V`** | `u = 56.5, v = ±24.0` | Lỗ xuyên **`Ø9.8 mm`** · Bậc sau **`Ø12.1 mm`** · Gờ chặn trước **`1.1 mm`** | Đèn vòm `Ø9.4` nhô `3 mm`, thân đen `Ø11.7`, dài `31 mm + 13 mm` dây hàn |
| **`E-STOP` (Cherry MX)** | `u = 18.5, v = -17.0` | Lỗ vuông **`14.05 × 14.05 mm`** · Tấm cài dày **`1.50 mm`** · Hốc ôm keycap `20.4 × 20.4 × 0.7 mm` | Bấm "tách" khóa chặt chuẩn switch cơ (không nới rộng!) |
| **`EC11` Rotary** | `u = 18.5, v = +17.0` | Lỗ ren **`Ø7.4 mm`** · Hốc ôm núm `Ø21.0 × 0.8 mm` · Rãnh chống xoay `3.2 × 1.8 mm` | `+0.4 mm` bù độ co lỗ tròn trên mặt nghiêng `45°` |

- **Vách sau (`+X = 52.1 mm`):**
  - **`DC-005` 24V** tại `(Y = -7.5, Z = -18.0)`: **lỗ chữ nhật `9.5 × 11.5 mm`** (`+0.5 mm` trên thân `9×11`), viền âm bo góc ngoài `11.5 × 13.5 × 0.6 mm`, hộp đỡ mặt trong `9.5 × 11.5 × 13.0 mm` kèm gân vát `45°` tự đỡ khi in úp.
  - **`USB-C` Arduino Nano** tại `(Y = -35.3, Z = -43.7)`: khe bo tròn **`12.5 × 7.5 mm`** + hốc cổ cáp `15.8 × 10.6 × 0.8 mm` *(khớp số đo thước kẹp `21.3 + 5.0 = 26.3 mm` từ mặt trong Case 3)*.
- **Tản nhiệt & tháo nắp:** 5×2 khe thoát gió đứng (`2.6 × 16.0 mm`) hai bên hông tại `X ∈ [-54, -28], Z = -49.0`; rãnh cạy nắp kín đáo ở đáy vách sau.
- **Nam châm:** 4 hốc trên (`Z = 0.0`, hướng lên) khớp Case 1 + 6 hốc dưới (`Z = -70.0`, hướng xuống) tại `(47.0, -3.8)`, `(47.0, -66.8)`, `(-15.0, -3.8)`, `(-15.0, -66.8)`, `(-87.0, -3.8)`, `(-87.0, -66.8)`.

### 2.3. Case 3 — `Bottom_Service_Lid` (`144.1 × 74.6 × 12.0 mm`, `33 312 mm³`)
- Tấm phẳng dày **`3.0 mm`** (chừa **`0.8 mm`** đáy đặc dưới 6 hốc nam châm `2.2 mm` hướng lên tại `Z = -70.0`), gờ định vị `2.2 mm` khoét khuyết tránh boss nam châm.
- **14 trụ bắt mạch bố trí phẳng 3 vùng (không chồng tầng, không cấn nam châm):**

| Bo mạch | Tâm `(X, Y)` mm | Kích thước bo | Kiểu & bước lỗ | Cao trụ | Đường kính trụ / lỗ mồi | Cỡ ốc |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| **`PCB 4×6 cm` (Nano)** | `(+18.0, -35.3)` | `60 × 40 mm` | 4 góc (`55.0 × 35.0 mm`) | **`9.0 mm`** | `Ø5.2 / Ø1.75 mm` | **M2** |
| **`Đế A4988`** | `(-40.5, -44.0)` | `42 × 42 mm` | 4 góc (`36.0 × 36.0 mm`) | `3.5 mm` | `Ø6.2 / Ø2.8 mm` | M3 tự tarô |
| **`MOSFET` van SMC** | `(-39.0, -11.5)` | `34 × 17 mm` | 4 góc (`29.0 × 12.0 mm`) | `3.5 mm` | `Ø5.4 / Ø2.3 mm` | M2 / M2.5 |
| **`XL4015 HW-64`** | `(-75.0, -35.3)` | **`24 × 54 mm`** *(xoay dọc Y)* | **2 lỗ chéo (`19.0 × 34.7 mm`)** *(chéo tâm–tâm `39.56 mm` / mép trong `36.56 mm`)* | `3.5 mm` | `Ø5.6 / Ø2.6 mm` | M2.5 / M3 |

- **Thông gió & chân đế:** 5 khe hút gió đáy (`2.8 × 26.0 mm`) ngay dưới `A4988`; 4 hốc dán chân cao su chống trượt `Ø10.4 × 1.0 mm` tại `(36.0, -10.0)`, `(36.0, -60.6)`, `(-76.0, -10.0)`, `(-76.0, -60.6)`.

---

## 3. Kết Quả Kiểm Chứng Va Chạm & Khoảng Hở (V2.5)

- **B-Rep & Mesh:** `3/3` solid hợp lệ (`invalid_solid_count = 0`), cả **3 file `.STL` in rời đều `watertight = True`, `is_volume = True`**.
- **Va chạm:** `case_overlaps = []` (**`0.000 mm³`**) · `mockup_overlaps = []` (**`0.000 mm³`** trên cả 12 khối linh kiện).
- **Hốc nam châm:** **`magnet_pocket_check: 20 / 20 PASS`** (`failed: []`).

### Bảng khoảng hở thực tế (đo bằng OpenCASCADE & mesh thật)

| Cặp kiểm tra | Khoảng hở thực tế | Ghi chú |
| :--- | :---: | :--- |
| **`STL_1_Screw_Tip_Cap`** → đáy Case 1 (`72.5 mm`) | **`+27.0 mm` tĩnh / `+12.0 mm` lùi hết `+15 mm`** | Chấm 1 giọt keo nhẹ cố định vào đầu trục khi chạy lật ngược |
| **`STL_2_Lever_Arm`** → đáy Case 1 (`72.5 mm`) | **`+20.8 mm` tĩnh / `+11.9 mm` xoay `45°`** | Không cấn khi chạy hết hành trình |
| **`STL_3_Motor_Clamp_Mount`** → đáy Case 1 | **`+11.1 mm`** | `rot=0°`: `P1=+2.53`, `P2=+3.08`, `P3=+3.07 mm`; vách `[+1.50,+1.50,+3.85,+10.25] mm` |
| **`AS5600` + đầu chân header** → đáy Case 1 | **`+7.25 mm`** *(hàn ngang thực tế **`~+14 mm`**)* | Gập bó dây bẹ hướng lên về phía lỗ đáy trước khi úp hộp |
| **`LED_L` (`44 mm` gồm dây)** → `A4988` | **`+1.82 mm`** | Nhớ uốn dây dẫn nhẹ sang ngang sau khi hàn |
| **`LED_R` (`44 mm` gồm dây)** → `MOSFET` | **`+9.82 mm`** | Rất thoáng |
| **`LED_L / LED_R`** → `PCB 4×6` | **`+21.39 mm`** | Rất thoáng |
| **`PCB 4×6` (trụ M2 `9.0 mm`)** → `DC-005` | **`+22.06 mm`** | Rất thoáng |

---

## 4. Tóm Tắt Điện & Pinout Arduino Nano V3 (Firmware V3.4)

| Chân Nano V3 | Net / Chức năng | Kết nối đích | Ghi chú kỹ thuật |
| :--- | :--- | :--- | :--- |
| **`D2`** | `STEP` | Đế `A4988` – Hàng Vàng giữa | Xung bước |
| **`~D3`** | `DIR` | Đế `A4988` – Hàng Vàng phải | Đảo chiều lên/xuống |
| **`D4`** | `EN` | Đế `A4988` – Hàng Vàng trái | `LOW` = giữ lực, `HIGH` = thả lỏng |
| **`~D5`** (PWM) | `VAN` | `J3` – MOSFET lái van SMC `24V` | Kèm diode dập xung ngược `≥ 40V` / `1N4007` |
| **`~D6, D7, D8`** | `EC_A, EC_B, EC_SW` | `J6` – Núm xoay `EC11` | `INPUT_PULLUP` |
| **`~D10`** | `ESTOP` | `J8` – Nút dừng khẩn cấp Switch cơ | `D9` bỏ trống (thay bằng `AS5600`) |
| **`A0, A1`** | `LED Xanh, LED Đỏ` | `J10` – 2 đèn `NXD-211 12V` | Qua `2× NPN` (`S8050/2N2222`) + `R3/R4 680Ω 1/2W` |
| **`A4, A5`** | `I2C_SDA, I2C_SCL` | Chung `J4` (`OLED`) & `J5` (`AS5600`) | Địa chỉ `AS5600 = 0x36` |
| **`3V3`** | `+3.3V` riêng | **`J5` – `AS5600` VCC** | **TUYỆT ĐỐI CHỈ CẤP 3.3V cho `AS5600`** |
| **`+5V`** | `+5V_SYS` | `XL4015 OUT+` qua **`JP_5V`** | **Rút `JP_5V` khi cắm USB-C nạp code!** |
| **`GND`** | `GND` chung | Star Ground hồi về cực âm nguồn `24V` | Tách đường mass công suất khỏi mass OLED/I2C |

> **4 lưu ý an toàn điện bắt buộc:**
> 1. **`OLED GM009605 v4.3`** có thứ tự chân ngược: **`1: GND — 2: VDD (+5V) — 3: SCK (A5) — 4: SDA (A4)`**.
> 2. **Diode dập xung `D_FLYBACK` (`≥ 40V` Schottky hoặc `1N4007`)**: vạch bạc (`Cathode`) nối về **`OUT+ (+24V)`** ngay sát đầu cuộn hút van SMC.
> 3. **Chỉnh `XL4015` đúng `5.00V` bằng VOM không tải** trước khi đóng jumper `JP_5V`.
> 4. **Không đưa nguồn `24V` lên bo lỗ `4×6 cm`** (giữ `24V` đi riêng vào đế `A4988`, `XL4015`, `MOSFET` van và trở `680Ω` của 2 đèn `NXD-211`).

---

## 5. BOM Phụ Kiện Cơ Khí & Ốc Vít

| Hạng mục | Thông số / Kích thước | Số lượng | Ghi chú |
| :--- | :--- | :---: | :--- |
| **Nam châm Neodymium tròn** | **`Ø5 × 2 mm`** (N35/N52) | **20 viên** | `4 cặp` Case 1↔2 + `6 cặp` Case 2↔3 *(đánh dấu cực N↔S trước khi dán keo)* |
| **Ốc bắt `PCB 4×6 cm`** | **M2 × 6–8 mm** | 4 con | Trụ cao `9.0 mm`, lỗ mồi `Ø1.75 mm` |
| **Ốc bắt đế `A4988`** | M3 tự tarô × `6–8 mm` | 4 con | Trụ `3.5 mm`, lỗ mồi `Ø2.8 mm` |
| **Ốc bắt `MOSFET`** | M2 / M2.5 × `6 mm` | 4 con | Trụ `3.5 mm`, lỗ mồi `Ø2.3 mm` |
| **Ốc bắt `XL4015 HW-64`** | M2.5 / M3 × `6–8 mm` | **2 con** | 2 trụ chéo `19.0 × 34.7 mm`, lỗ mồi `Ø2.6 mm` |
| **Đệm cao su chân đế** | Tròn `Ø10 × 2 mm` (dán 3M) | 4 miếng | Hốc `Ø10.4 × 1.0 mm` mặt dưới Case 3 |
| **Trụ nối lục giác cái–cái *(tùy chọn)*** | Dài **`25 mm`** (khớp ren 3 trụ thép zin) | 3 cái | Nếu muốn siết cứng Case 1 tận đáy `Z=0` |

---

## 6. Hướng Dẫn In 3D (Bambu Lab A1 mini) & Mẹo Lắp Ráp

- **Vật liệu:** **PETG** *(khuyến nghị chịu nhiệt gần `A4988` & motor)* hoặc **PLA+**.
- **Thông số slicer:** Layer **`0.20mm Standard`** *(gợi ý `0.16mm Optimal` cho Case 2 để mặt nghiêng `45°` mịn đẹp)*, **`4 walls`**, infill **`20% Gyroid`**.
- **Tư thế đặt bàn & Support:**
  - `STL_Case_1_Hop_Tren.stl`: viền miệng phẳng `Z=75` úp bàn in → bật **Tree Support (Auto)** nhẹ bên trong để đỡ sàn đáy `Z=2.5` *(nhớ nới 2 lỗ dây JST 4P/5P trước khi in nếu chưa sửa)*.
  - `STL_Case_2_Than_Duoi_Console.stl`: mặt trên `Z=0` úp bàn in → **Tắt support (`OFF`)** (`1.00%` overhang).
  - `STL_Case_3_Nap_Day.stl`: mặt đáy phẳng úp bàn in → **Tắt support (`OFF`)**.
- **Mẹo lắp ráp thực tế:**
  - Nếu dùng bản **Case 3 V2.2 đã in sẵn** (lỗ trên `XL4015` hụt `2.2 mm`): siết chặt 1 ốc ở lỗ dưới, đầu trên cố định bằng **keo nến** hoặc băng keo xốp 2 mặt (tốt hơn 502 và không làm mờ mặt kính OLED).
  - Dùng **keo 502** dán nam châm thì phải **mở hộp cho bay hết hơi keo** rồi mới đậy kính OLED vào.
  - Gập bó dây bẹ `AS5600` hướng thẳng lên về phía lỗ thông dây đáy Case 1 trước khi úp xuống.
  - Khi chạy máy lật ngược, chấm 1 giọt keo nhỏ cố định `STL_1_Screw_Tip_Cap` vào đầu trục vít me.
- **Xuất `.3mf` thành 3 model rời trong Fusion 360:** chuột phải file gốc → `Save As Mesh` → `Format: 3MF` → `Structure: One File Per Body` (hoặc xuất 1 file chung rồi trong Bambu Studio chuột phải → `Split → To Objects`).

---

## 7. Danh Mục File Trong Dự Án

| Nhóm | File | Mô tả |
| :--- | :--- | :--- |
| **Vỏ hộp Solid & Code** | [build_case_solid.py](./build_case_solid.py) | Mã nguồn tham số Build123d (chỉnh trong dict `PARAMS`) |
| | [Case_Bom_Dinh_Luong_Solid.step](./Case_Bom_Dinh_Luong_Solid.step) | File Solid B-Rep 3 body cho Fusion 360 |
| | [Case_Bom_Dinh_Luong_Assembly_Check.step](./Case_Bom_Dinh_Luong_Assembly_Check.step) | Bản lắp kèm 12 khối mô phỏng linh kiện |
| | [STL_Case_1_Hop_Tren.stl](./STL_Case_1_Hop_Tren.stl) · [STL_Case_2_Than_Duoi_Console.stl](./STL_Case_2_Than_Duoi_Console.stl) · [STL_Case_3_Nap_Day.stl](./STL_Case_3_Nap_Day.stl) | 3 file `.STL` sẵn sàng slice in trên Bambu Lab A1 mini |
| | [Case_Bom_Dinh_Luong_Solid_views.png](./Case_Bom_Dinh_Luong_Solid_views.png) · [Case_Bom_Dinh_Luong_Solid_section_views.png](./Case_Bom_Dinh_Luong_Solid_section_views.png) | Ảnh 4 góc & mặt cắt `quarter` kiểm tra |
| **Cơ khí Encoder `AS5600`** | [STL_1_Screw_Tip_Cap.stl](./STL_1_Screw_Tip_Cap.stl) · [STL_2_Lever_Arm.stl](./STL_2_Lever_Arm.stl) · [STL_3_Motor_Clamp_Mount.stl](./STL_3_Motor_Clamp_Mount.stl) | 3 chi tiết in 3D cụm encoder |
| | [AS5600_MotorClamp_V3.glb](./AS5600_MotorClamp_V3.glb) · [AS5600_MotorClamp_V3.blend](./AS5600_MotorClamp_V3.blend) | Mô hình lắp ráp encoder & motor |
| **Điện & Sơ đồ** | [Schematic_PCB_Module_V3.svg](./Schematic_PCB_Module_V3.svg) | Sơ đồ hàn bo lỗ `4×6 cm` (đúng thứ tự 30 chân Nano V3) |
| | [Schematic_LED_12V_Option.svg](./Schematic_LED_12V_Option.svg) | Sơ đồ đấu chờ 2 đèn `NXD-211 12V` qua `J10` |
| | [So_do_dau_noi_Schematic.md](./So_do_dau_noi_Schematic.md) | Checklist đấu nối từng dây & ERC |
| **Firmware & Log** | [code_v2.ino](./code_v2/code_v2.ino) | Firmware Arduino Nano V3 (V3.4) |
| | [Thiet_ke_Vo_Hop_Case_Spec.md](./Thiet_ke_Vo_Hop_Case_Spec.md) · [Tài liệu.md](./Ta%CC%80i%20lie%CC%A3%CC%82u.md) | Đặc tả vỏ hộp V2.5 & nhật ký lắp ráp ban đầu |

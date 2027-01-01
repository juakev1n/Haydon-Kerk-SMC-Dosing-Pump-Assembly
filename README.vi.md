<p align="center">
  <img src="./assets/readme-hero.svg" alt="Haydon Kerk 43F4K & SMC Precision Dosing Pump Assembly" width="100%">
</p>

<p align="center">
  <a href="./README.md">English</a> · <b>Tiếng Việt</b>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Firmware-V4.1_Pro-10B981?style=flat-square" alt="Firmware V4.1 Pro">
  <img src="https://img.shields.io/badge/Enclosure-V2.5_Solid_B--Rep-3B79B8?style=flat-square" alt="Enclosure V2.5 Solid B-Rep">
  <img src="https://img.shields.io/badge/CAD-Build123d_%2B_OpenCASCADE-B8533E?style=flat-square" alt="Build123d + OpenCASCADE">
  <img src="https://img.shields.io/badge/MCU-Arduino_Nano_V3-2A9D8F?style=flat-square" alt="Arduino Nano V3">
  <img src="https://img.shields.io/badge/Print-Bambu_Lab_A1_mini-475569?style=flat-square" alt="Bambu Lab A1 mini">
</p>

<p align="center">
  <a href="#-tổng-quan-hệ-thống">Tổng quan</a> ·
  <a href="#-thiết-kế-cơ-khí--vỏ-hộp-v25">Cơ khí &amp; CAD</a> ·
  <a href="#-điện-tử--pinout-arduino-nano-v3">Sơ đồ điện &amp; Pinout</a> ·
  <a href="#-firmware-v41-pro">Firmware V4.1 Pro</a> ·
  <a href="#-hướng-dẫn-in-3d--bom">In 3D &amp; BOM</a> ·
  <a href="#-cấu-trúc-dự-án">Cấu trúc dự án</a>
</p>

---

## Tổng quan hệ thống

Kho lưu trữ trọn bộ thiết kế **Cụm Bơm Định Lượng Chính Xác (Closed-Loop Precision Dosing Pump)** sử dụng động cơ tuyến tính **Ametek Haydon Kerk 43F4K**, van vi lưu 3 cổng **SMC LVM095R-5C-Q (24VDC)** và vòng kín phản hồi vị trí bằng encoder từ **AS5600 (12-bit)**. Hệ thống chạy độc lập trên **Arduino Nano V3** với giao diện **OLED GM009605**, núm xoay **EC11**, nút dừng khẩn cấp **E-STOP** (switch cơ Cherry MX) và tùy chọn 2 đèn báo trạng thái **NXD-211 12V**.

| Kích thước tổng thể | Kiểm tra va chạm (B-Rep) | Giao diện nam châm | Tệp in 3D (`.STL`) |
| :---: | :---: | :---: | :---: |
| **`144.1 × 74.6 × 148.0 mm`** | **`0.000 mm³`** | **`20 / 20 PASS`** | **`3 / 3 Watertight`** |
| Gọn trong khổ `180³ mm` A1 mini | 0 giao cắt trên 12 khối linh kiện | Ø5 × 2 mm Neodymium (N35/N52) | Sẵn sàng slice, `is_volume = True` |

```mermaid
flowchart TB
    STEEL["Tấm thép nguyên bản (54.0 × 74.6 mm) + Buồng màng bơm + Van SMC 24V"]
    C1["Case 1 · Upper_Motor_Housing (54.0 × 74.6 × 77.2 mm)<br/>Motor 43F4K · Cơ cấu AS5600 (STL_1/2/3) · 2 lỗ dây chống nhiễu EMI"]
    C2["Case 2 · Lower_Console_Body (144.1 × 74.6 × 70.0 mm)<br/>Mặt nghiêng 45°: OLED + 2× LED NXD-211 + E-STOP + EC11 · Vách sau: DC-005 + USB-C"]
    C3["Case 3 · Bottom_Service_Lid (144.1 × 74.6 × 12.0 mm)<br/>14 trụ bắt mạch phẳng: PCB 4×6 (Nano) · A4988 · MOSFET · XL4015 HW-64"]

    MCU["Arduino Nano V3 · Firmware V4.1 Pro<br/>I2C 50 kHz + Timeout 25 ms + Auto-Calib EEPROM"]

    STEEL --> C1
    C1 -->|"4 cặp nam châm Ø5×2 mm"| C2
    C2 -->|"6 cặp nam châm Ø5×2 mm"| C3
    MCU -.->|"STEP/DIR/EN + MOSFET"| C1
    C1 -.->|"AS5600 (0x36) · 3.3V"| MCU
    C2 -.->|"OLED (0x3C) · EC11 · E-STOP"| MCU
```

---

## Thiết kế cơ khí & Vỏ hộp V2.5

Bộ vỏ 3 mảnh được dựng hoàn toàn dưới dạng **khối đặc tham số B-Rep Solid (`.STEP`)** bằng **`Build123d 0.12.0` + `OpenCASCADE 7.9.3.1.1`** ([build_case_solid.py](./build_case_solid.py)), đảm bảo độ chính xác kích thước cho Fusion 360 và xuất trực tiếp `.STL` kín nước cho in 3D FDM.

<table align="center">
  <tr>
    <td align="center" width="50%">
      <img src="./Case_Bom_Dinh_Luong_Solid_views.png" alt="4 góc nhìn Orthographic và Isometric bộ vỏ V2.5" width="100%">
      <br><sub><b>4-View Orthographic &amp; Isometric</b> — Solid B-Rep V2.5</sub>
    </td>
    <td align="center" width="50%">
      <img src="./Case_Bom_Dinh_Luong_Solid_section_views.png" alt="Mặt cắt quarter kiểm tra khoảng hở bên trong" width="100%">
      <br><sub><b>Quarter Cross-Section</b> — Kiểm tra trụ bắt mạch &amp; hốc nam châm</sub>
    </td>
  </tr>
</table>

### Thông số 3 mảnh vỏ hộp

| Mảnh vỏ | Kích thước (`mm`) | Thể tích | Đặc điểm chính & khoảng hở đã kiểm chứng |
| :--- | :---: | :---: | :--- |
| **`Case 1` — `Upper_Motor_Housing`** | `54.0 × 74.6 × 77.2` | `51 760 mm³` | Khớp khít khổ tấm thép zin, mở nắp trên tại `Z = +75.0`, 3 ống trụ thép `Ø9.4 / Ø6.4 mm`, 4 hốc nam châm đáy, 2 lỗ thông dây tách biệt (Công suất / I2C). Khoảng hở `STL_1` `+27.0 mm` tĩnh / `+12.0 mm` lùi hết. |
| **`Case 2` — `Lower_Console_Body`** | `144.1 × 74.6 × 70.0` | `74 595 mm³` | Mặt nghiêng điều khiển **`45°`** đã bù hao FDM (`OLED 25.1×17.4`, `NXD-211 Ø9.8`, `E-STOP 14.05×14.05`, `EC11 Ø7.4`). Vách sau có `DC-005 (9.5×11.5)` & `USB-C (12.5×7.5)`. 5×2 khe thoát gió đứng. |
| **`Case 3` — `Bottom_Service_Lid`** | `144.1 × 74.6 × 12.0` | `33 312 mm³` | Đáy dày `3.0 mm`, gờ định vị `2.2 mm`, 6 hốc nam châm trên, 14 trụ bắt mạch 3 vùng phẳng (PCB `4×6` M2 cao `9.0 mm`, `A4988`, `MOSFET`, `XL4015` 2 trụ chéo), 5 khe hút gió & 4 hốc chân cao su `Ø10.4×1.0 mm`. |

### Cụm cơ khí Encoder vòng kín `AS5600`

- **[STL_1_Screw_Tip_Cap.stl](./STL_1_Screw_Tip_Cap.stl)** (`Ø8.4 × 5.5 mm`, lỗ `Ø4.15 mm`): Chụp đầu trục vít me *Non-captive*.
- **[STL_2_Lever_Arm.stl](./STL_2_Lever_Arm.stl)** (`21.2 × 10.0 × 5.0 mm`): Tay đòn gắn nam châm hướng trục `Ø4.4 mm` & lò xo `Ø4.8 mm`.
- **[STL_3_Motor_Clamp_Mount.stl](./STL_3_Motor_Clamp_Mount.stl)** (`47.0 × 56.5 × 32.5 mm`): Khung kẹp chữ H ôm thân động cơ `43F4K` & bo `AS5600`.
- Mô hình lắp ráp nguồn Blender: [AS5600_MotorClamp_V3.blend](./AS5600_MotorClamp_V3.blend) · [AS5600_MotorClamp_V3.glb](./AS5600_MotorClamp_V3.glb).

---

## Điện tử & Pinout Arduino Nano V3

Sơ đồ chân chính thức đồng bộ giữa mạch **KiCad / Bo lỗ `4×6 cm`** và **[Firmware_V4_Pro_Official.ino](./Firmware_V4_Pro_Official/Firmware_V4_Pro_Official.ino)**:

| Chân Nano V3 | Tín hiệu | Kết nối đích | Ghi chú kỹ thuật |
| :--- | :--- | :--- | :--- |
| **`D2`** | `STEP` | Đế `A4988` – `STEP` | Xung bước (`MS1=MS2=MS3=OFF`, Full-Step, `Vref = 0.35–0.45V`) |
| **`D3`** | `DIR` | Đế `A4988` – `DIR` | `HIGH` = Đẩy xuống / góc giảm, `LOW` = Hút lên |
| **`D4`** | `EN` | Đế `A4988` – `EN` | `LOW` = Bật động cơ (giữ lực), `HIGH` = Thả lỏng |
| **`D5`** *(PWM)* | `VALVE` | `J3` – MOSFET lái van SMC `24V` | `HIGH` = Mở van xả `1-NC`, `LOW` = Van hút `3-NO` |
| **`D6 / D7 / D8`** | `EC_A / EC_B / SW` | `J6` – Núm xoay `EC11` | `INPUT_PULLUP`, lọc gai `120 µs` / chống dội `25 ms` |
| **`D9`** | *(Bỏ trống)* | — | Đã thay công tắc hành trình bằng phản hồi vòng kín `AS5600` |
| **`D10`** | `ESTOP` | `J8` – Nút dừng khẩn cấp Cherry MX | `INPUT_PULLUP`, kéo `GND` dừng khẩn cấp, lọc `50 µs` |
| **`A0 / A1`** | `LED_GREEN / RED` | `J10` – 2 đèn `NXD-211 12V` | Xanh sáng khi OK · Đỏ nháy `2 Hz` khi E-STOP / lỗi (qua NPN + `680Ω 1/2W`) |
| **`A4 / A5`** | `I2C SDA / SCL` | Chung `OLED (0x3C)` & `AS5600 (0x36)` | Tốc độ `50 kHz`, timeout `25 ms`, tự nhả bus `9 xung SCL` |
| **`3V3`** | `+3.3V` | `J5` – `AS5600 VCC` | **Chỉ cấp `3.3V` cho `AS5600` (`R1 = 0Ω`)** |
| **`VIN` / `+5V`** | Nguồn logic | `XL4015 HW-64` | Chỉnh `7.5V` vào `VIN` (hoặc `5.00V` qua `JP_5V` theo thiết kế V3 — rút jumper khi nạp USB-C) |
| **`GND`** | Mass chung | Star Ground về cực âm nguồn `24V` | Tách đường mass công suất khỏi mass OLED/I2C |

> [!CAUTION]
> **4 quy tắc an toàn điện bắt buộc trước khi cấp nguồn:**
> 1. **`OLED GM009605 v4.3`** có thứ tự chân ngược so với màn thông thường: **`1: GND — 2: VDD (+5V) — 3: SCK (A5) — 4: SDA (A4)`**.
> 2. **`AS5600`** bắt buộc cấp **`3.3V`** từ chân `3V3` của Arduino Nano — **tuyệt đối không cấp `5V`**.
> 3. **Diode dập xung `1N4007`** (bắt buộc gắn sát cuộn hút van SMC `24V`): **vạch bạc (`Cathode`) → `+24V`**, đầu đen → `LOAD` để tránh xung cao áp đánh treo bus I2C.
> 4. **Không đưa nguồn `24V` lên bo lỗ `4×6 cm`** và luôn đo kiểm điện áp ra của **`XL4015`** bằng đồng hồ VOM không tải trước khi nối vào Nano (`7.3–7.6V` vào `VIN` theo bản V4.1 Pro, hoặc `5.00V` nếu dùng jumper `JP_5V` và nhớ **rút `JP_5V` khi cắm USB-C nạp code**).

<details>
<summary><b>Xem bộ sơ đồ nguyên lý &amp; sơ đồ đi dây (SVG)</b></summary>

<br>

**Sơ đồ đi dây tổng thể trong hộp:**
<p align="center"><img src="./So_do_Di_Day_Full_Trong_Hop.svg" alt="Sơ đồ đi dây full trong hộp" width="100%"></p>

**Sơ đồ hàn bo lỗ `4×6 cm` (Schematic V3):**
<p align="center"><img src="./Schematic_PCB_Module_V3.svg" alt="Schematic PCB Module V3" width="100%"></p>

**Tùy chọn đấu nối 2 đèn báo `NXD-211 12V` qua `J10`:**
<p align="center"><img src="./Schematic_LED_12V_Option.svg" alt="Schematic LED 12V Option" width="100%"></p>

**Bản xem trước KiCad Schematic:**
<p align="center"><img src="./Cum_Bom_Dinh_Luong_Schematic_Preview.svg" alt="KiCad Schematic Preview" width="100%"></p>

</details>

---

## Firmware V4.1 Pro

Mã nguồn chính: **[Firmware_V4_Pro_Official/Firmware_V4_Pro_Official.ino](./Firmware_V4_Pro_Official/Firmware_V4_Pro_Official.ino)** *(lưu ý: [code_v2/code_v2.ino](./code_v2/code_v2.ino) hiện được đồng bộ hoàn toàn với bản V4.1 Pro)*.

- **Phản hồi vòng kín `AS5600`:** Đọc góc tuyệt đối 12-bit, tự động hiệu chuẩn 2 biên hành trình và lưu EEPROM.
- **Chống treo I2C công nghiệp:** Bus `50 kHz`, `Wire` timeout `25 ms` kèm cơ chế tự phát `9 xung SCL` giải phóng bus khi nhiễu van/motor.
- **Lọc nhiễu phần cứng bằng phần mềm:** Lọc gai `120 µs` cho `EC11`, chống dội `25 ms` cho nút nhấn `SW`, lọc `50 µs` cho `E-STOP`.
- **Thư viện Arduino cần cài:** `Wire`, `EEPROM`, `Adafruit_GFX`, `Adafruit_SSD1306`.

### Bảng lệnh Serial Monitor (`115200 baud`)

| Lệnh | Chức năng |
| :---: | :--- |
| `A` / `a` | Chạy Auto-Calib 2 biên góc `AS5600` và lưu vào EEPROM |
| `H` / `h` | Di chuyển cụm bơm về vị trí `HOME` |
| `D` / `d` | Bơm 1 chu kỳ theo thể tích `mL` đã cài đặt |
| `C` / `c` | Chạy chu trình hiệu chuẩn nước `10 nhịp` |
| `P` / `p` | In thông số góc hiện tại và dữ liệu EEPROM |
| `S` / `s` | Dừng khẩn cấp / ngắt chu trình đang chạy |

---

## Hướng dẫn In 3D & BOM

### Thông số Slicer đề xuất (`Bambu Lab A1 mini`)

- **Vật liệu:** **PETG** *(khuyến nghị chịu nhiệt gần `A4988` & động cơ)* hoặc **PLA+**.
- **Cài đặt chung:** Layer **`0.20mm Standard`** *(`0.16mm Optimal` cho Case 2 để mặt nghiêng `45°` mịn)* · **`4 walls`** · Infill **`20% Gyroid`**.
- **Tư thế đặt bàn in:**
  - `STL_Case_1_Hop_Tren.stl`: úp viền miệng `Z = 75` xuống bàn → bật **Tree Support (Auto)** nhẹ đỡ sàn đáy `Z = 2.5`.
  - `STL_Case_2_Than_Duoi_Console.stl`: úp mặt phẳng trên `Z = 0` xuống bàn → **Tắt Support (`OFF`)**.
  - `STL_Case_3_Nap_Day.stl`: đặt mặt đáy phẳng xuống bàn → **Tắt Support (`OFF`)**.

### Danh mục phụ kiện cơ khí & ốc vít (BOM)

| Hạng mục | Thông số kỹ thuật | Số lượng | Vị trí sử dụng |
| :--- | :--- | :---: | :--- |
| **Nam châm Neodymium tròn** | `Ø5 × 2 mm` (N35 / N52) | **20 viên** | `4 cặp` Case 1↔2 + `6 cặp` Case 2↔3 *(đánh dấu cực N↔S trước khi dán)* |
| **Ốc bắt `PCB 4×6 cm`** | `M2 × 6–8 mm` | 4 | 4 trụ cao `9.0 mm`, lỗ mồi `Ø1.75 mm` |
| **Ốc bắt đế `A4988`** | `M3` tự tarô `× 6–8 mm` | 4 | 4 trụ cao `3.5 mm`, lỗ mồi `Ø2.8 mm` |
| **Ốc bắt module `MOSFET`** | `M2 / M2.5 × 6 mm` | 4 | 4 trụ cao `3.5 mm`, lỗ mồi `Ø2.3 mm` |
| **Ốc bắt `XL4015 HW-64`** | `M2.5 / M3 × 6–8 mm` | 2 | 2 trụ chéo `19.0 × 34.7 mm`, lỗ mồi `Ø2.6 mm` |
| **Đệm cao su chân đế** | Tròn `Ø10 × 2 mm` (dán 3M) | 4 | 4 hốc `Ø10.4 × 1.0 mm` mặt dưới Case 3 |
| **Trụ lục giác cái–cái** *(tùy chọn)* | Dài `25 mm` | 3 | Siết cứng Case 1 qua 3 trụ thép nguyên bản |

---

## Cấu trúc dự án

```text
.
├── assets/
│   └── readme-hero.svg                      # Banner đồ họa SVG cho README
├── Firmware_V4_Pro_Official/
│   └── Firmware_V4_Pro_Official.ino         # Firmware Arduino Nano V3 (V4.1 Pro Official)
├── code_v2/
│   └── code_v2.ino                          # Bản đồng bộ mã nguồn firmware V4.1 Pro
├── Cum_Bom_Dinh_Luong_EasyEDA_Import/       # Dự án KiCad bản nhập EasyEDA
├── Cum_Bom_Dinh_Luong.kicad_{pro,sch,pcb}   # Thiết kế mạch KiCad gốc
├── build_case_solid.py                      # Script tham số Build123d (chỉnh trong dict PARAMS)
├── Case_Bom_Dinh_Luong_Solid.step           # Khối đặc B-Rep 3 mảnh vỏ cho Fusion 360
├── Case_Bom_Dinh_Luong_Assembly_Check.step  # Bản lắp ráp kèm 12 khối mô phỏng linh kiện
├── STL_Case_{1,2,3}_*.stl                   # 3 file STL vỏ hộp kín nước cho A1 mini
├── STL_{1,2,3}_*.stl                        # 3 file STL cơ cấu encoder AS5600
├── AS5600_*.{blend,glb}                     # Mô hình Blender & GLB cụm kẹp encoder
├── Case_Amatek 43F4K.3mf                    # File tham chiếu kích thước gốc (3MF)
├── So_do_Di_Day_Full_Trong_Hop.svg          # Sơ đồ đi dây tổng thể trong hộp
├── Schematic_PCB_Module_V3.svg              # Sơ đồ hàn bo lỗ 4×6 cm
├── Schematic_LED_12V_Option.svg             # Sơ đồ đấu 2 đèn NXD-211 12V
├── Cum_Bom_Dinh_Luong_Schematic_Preview.svg # Ảnh xem trước mạch KiCad
├── Tong_Hop_Thiet_Ke_He_Thong.md            # Tổng hợp thiết kế hệ thống (Master Summary)
├── Thiet_ke_Vo_Hop_Case_Spec.md             # Đặc tả kỹ thuật chi tiết vỏ hộp V2.5
├── So_do_dau_noi_Schematic.md               # Checklist đấu nối từng dây & ERC
└── Tài liệu.md                              # Nhật ký thiết kế & lắp ráp ban đầu
```

### Tài liệu tham chiếu chi tiết

- [Tong_Hop_Thiet_Ke_He_Thong.md](./Tong_Hop_Thiet_Ke_He_Thong.md) — Tài liệu tổng hợp toàn bộ cơ khí, điện, kiểm chứng va chạm và mẹo lắp ráp.
- [Thiet_ke_Vo_Hop_Case_Spec.md](./Thiet_ke_Vo_Hop_Case_Spec.md) — Đặc tả kích thước chi tiết vỏ hộp V2.5.
- [So_do_dau_noi_Schematic.md](./So_do_dau_noi_Schematic.md) — Checklist đấu nối dây và kiểm tra ERC.
- [Tài liệu.md](./Ta%CC%80i%20lie%CC%A3%CC%82u.md) — Ghi chép & nhật ký lắp ráp ban đầu.
- [Case_Amatek 43F4K.3mf](./Case_Amatek%2043F4K.3mf) — File tham chiếu khung vỏ nguyên bản.

---

<p align="center">
  <sub><b>Developed by Van Thanh Vo</b> · Haydon Kerk 43F4K &amp; SMC Dosing Pump Hardware &amp; Firmware Archive</sub>
</p>

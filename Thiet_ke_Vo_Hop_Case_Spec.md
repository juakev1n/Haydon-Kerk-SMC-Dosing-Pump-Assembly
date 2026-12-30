# ĐẶC TẢ THIẾT KẾ VỎ HỘP (CASE SPEC — SOLID `.STEP` & `.STL`)
## Cụm Bơm Định Lượng Haydon Kerk 43F4K & SMC (Closed-Loop V3.4)

> **Trạng thái:** `RELEASED (V2.5)` — Đã chốt toàn bộ kích thước in thử thực tế: bù trừ hao FDM (`0.4 mm` nozzle) cho Case 2 và chỉnh lại bước lỗ dọc **`XL4015 HW-64` từ `32.5` → `34.7 mm`** (`19.0 × 34.7 mm`, đường chéo tâm-tâm **`39.56 mm`** / mép-trong **`36.56 mm`**) khớp đúng thực tế.  
> **Nhân CAD:** `Build123d 0.12.0` + `OpenCASCADE 7.9.3.1.1` (mã nguồn tham số: [build_case_solid.py](./build_case_solid.py)).

---

## 1. Danh sách file bàn giao

| File | Định dạng | Mục đích sử dụng |
| :--- | :--- | :--- |
| [Case_Bom_Dinh_Luong_Solid.step](./Case_Bom_Dinh_Luong_Solid.step) | Solid `.STEP` (3 body) | Mở và kéo/sửa trực tiếp trong **Autodesk Fusion 360** (không lưới tam giác) |
| [Case_Bom_Dinh_Luong_Assembly_Check.step](./Case_Bom_Dinh_Luong_Assembly_Check.step) | Solid `.STEP` (assembly) | Bản lắp kèm 10 khối mô phỏng linh kiện bên trong để kiểm tra khe hở |
| [STL_Case_1_Hop_Tren.stl](./STL_Case_1_Hop_Tren.stl) | `.STL` (`54.0 × 74.6 × 77.2 mm`) | Mảnh 1 — Hộp Trên **mở nắp** (xoay sẵn viền miệng phẳng `Z=75` úp bàn in) |
| [STL_Case_2_Than_Duoi_Console.stl](./STL_Case_2_Than_Duoi_Console.stl) | `.STL` (`144.1 × 74.6 × 70.0 mm`) | Mảnh 2 — Thân Dưới liền Console `45°` (**nâng `+5 mm`**, đủ cho 2 đèn `44 mm`, **0% support**) |
| [STL_Case_3_Nap_Day.stl](./STL_Case_3_Nap_Day.stl) | `.STL` (`144.1 × 74.6 × 12.0 mm`) | Mảnh 3 — Nắp Đáy từ tính + **14 trụ bắt mạch** (4 trụ PCB M2 cao `9.0 mm` + 2 trụ chéo XL4015, **0% support**) |
| [build_case_solid.py](./build_case_solid.py) | Python (`Build123d`) | Toàn bộ thông số nằm trong dict `PARAMS` ở đầu file |

---

## 2. Kích thước tổng thể V2.0 (Bám khít khổ tấm thép `54.0 × 74.6 mm`)

- **Kích thước tổng thể lắp hoàn chỉnh:** **`144.1 × 74.6 × 148.0 mm`** (`X:[-92.0, +52.1]`, `Y:[-72.6, +2.0]`, `Z:[-73.0, +75.0]`).
- **Tất cả 3 mảnh nằm gọn trong khổ in `180 × 180 × 180 mm` của Bambu Lab A1 mini.**

| Mảnh | Thể tích nhựa (`mm³`) | Kích thước bao (`mm`) | Độ dày thành (`p50` / `p01`) | Đặc điểm chính |
| :--- | :---: | :---: | :---: | :--- |
| **`Upper_Motor_Housing`** | `51 947` | `54.0 × 74.6 × 77.2` | `2.0` / `1.50 mm` | **Mở nắp hoàn toàn tại `Z=+75.0`** (tấm thép làm nắp đậy); giữ nguyên **khổ `54.0 × 74.6 mm`** & 3 trụ thép gốc `(3.2,-3.2)`, `(45.3,-3.2)`, `(10.2,-67.8)` với hốc đáy `Ø7.6 × 6.1 mm`; cao lòng `72.5 mm`; 2 lỗ dây tách riêng (`Ø14` công suất tại `(32.0,-51.5)`, `Ø9` I2C tại `(16.5,-22.0)`); gờ định vị đáy `2.2 mm` + 4 hốc nam châm `Ø5.2 × 2.2 mm` |
| **`Lower_Console_Body`** | `74 595` | `144.1 × 74.6 × 70.0` | `2.2` / `1.40 mm` | **Phẳng cạnh `74.6 mm`**, kéo dài `-X` tới `-92.0 mm`, **cao `70.0 mm`** đủ cho 2 đèn `NXD-211` (`31 + 13 mm`); mặt nghiêng **`45°`**: Hàng trên `[OLED cửa sổ 25.1×17.4 + hốc 25.2×27.5 dán keo nến]` (`u=48.0`) & `[2× LED NXD-211 Ø9.8 / bậc sau Ø12.1, gờ 1.1 mm]` (`u=56.5, v=±24.0`), Hàng dưới `[E-STOP 14.05×14.05, tấm cài 1.50 mm]` & `[EC11 Ø7.4]`; vách sau: **`DC-005` chữ nhật `9.5×11.5 mm`** (viền `11.5×13.5`) tại `(-7.5, -18.0)` + **`USB-C` Nano tại `(-35.3, -43.7)`**; 4 hốc nam châm trên + 6 hốc dưới |
| **`Bottom_Service_Lid`** | `33 312` | `144.1 × 74.6 × 12.0` | `3.0` / `1.70 mm` | Tấm đáy phẳng dày `3.0 mm` (chừa `0.8 mm` đáy đặc dưới 6 hốc nam châm); gờ định vị `2.2 mm` khoét khuyết tránh boss nam châm; **14 trụ bắt mạch bố trí phẳng 3 vùng**: `PCB 4×6` (**4 trụ M2 cao `9.0 mm`**, lỗ mồi `Ø1.75 mm`), `A4988` (4 trụ `3.5 mm`), `MOSFET` (4 trụ `3.5 mm`), `XL4015` `HW-64` (**2 trụ chéo nhau `19.0 × 34.7 mm`**, chéo tâm-tâm `39.56 mm`, `3.5 mm`, `Ø5.6 / Ø2.6 mm`); 5 khe hút gió đáy dưới `A4988`; 4 hốc dán chân cao su `Ø10.4 × 1.0 mm` |

---

## 3. BOM Phụ Kiện Lắp Ráp

| Hạng mục | Thông số / Kích thước | Số lượng | Vị trí lắp |
| :--- | :--- | :---: | :--- |
| **Nam châm Neodymium tròn** | **`Ø5 × 2 mm`** (N35/N52) | **20 viên** | `4 cặp` (8 viên) nối Mảnh 1 ↔ Mảnh 2 + `6 cặp` (12 viên) nối Mảnh 2 ↔ Mảnh 3 *(gắn đúng chiều hút N↔S, chấm keo 502)* |
| **Vít bắt `PCB 4×6 cm`** | **M2** dài `6–8 mm` | 4 con | **4 trụ cao `9.0 mm`**, đường kính `Ø5.2 mm`, lỗ mồi `Ø1.75 mm` |
| **Vít bắt `XL4015`** | M2.5 (hoặc M3 tự tarô) dài `6–8 mm` | **2 con** | **2 trụ chéo nhau** (`19.0 × 34.7 mm`, chéo tâm-tâm `39.56 mm` / mép-trong `36.56 mm`), cao `3.5 mm`, `Ø5.6 mm`, lỗ mồi `Ø2.6 mm` |
| **Vít bắt đế `A4988`** | M3 tự tarô dài `6–8 mm` | 4 con | Trụ `3.5 mm`, lỗ mồi `Ø2.8 mm` |
| **Vít bắt `MOSFET` van SMC** | M2 / M2.5 tự tarô dài `6 mm` | 4 con | Trụ `3.5 mm`, lỗ mồi `Ø2.3 mm` |
| **Đệm cao su chân đế** | Tròn `Ø10 × 2 mm` (dán 3M) | 4 miếng | Hốc `Ø10.4 × 1.0 mm` mặt dưới Mảnh 3 |

---

## 4. Kết quả kiểm chứng V2.0 (OpenCASCADE B-Rep, Va Chạm & DFM)

- **B-Rep & Mesh:** `3/3` solid hợp lệ (`invalid_solid_count = 0`), `watertight = True`, `manifold = True`, `boundary_half_edges = 0`.
- **Va chạm giữa 3 mảnh vỏ:** `case_overlaps = []` (**`0.000 mm³`**).
- **Va chạm giữa vỏ & 10 khối mô phỏng linh kiện:** `mockup_overlaps = []` (**`0.000 mm³`**).
- **Khoảng hở thực tế bên trong Case 2 (V2.3 — đo bằng OpenCASCADE):**
  - `LED_L (44 mm gồm mối hàn/dây)` → `A4988`: **`+1.82 mm`** *(nhớ uốn gọn dây dẫn sang ngang)*.
  - `LED_R (44 mm gồm mối hàn/dây)` → `MOSFET`: **`+9.82 mm`**.
  - `LED_L / LED_R` → `PCB 4×6`: **`+21.39 mm`**.
  - `PCB 4×6 (đã nâng trụ 9.0 mm)` → `DC-005`: **`+22.06 mm`**.
- **Khoảng hở thực tế của `STL_3_Motor_Clamp_Mount.stl` trong khoang `50.0 × 70.6 mm` (Mảnh 1):**
  - `rot=0°`, tâm `(25.1, -38.5)`: `P1 = +2.53 mm`, `P2 = +3.08 mm`, `P3 = +3.07 mm`; vách trong `[+1.50, +1.50, +3.85, +10.25] mm`.
  - `rot=180°`, tâm `(25.1, -35.3)`: `P1 = +8.75 mm`, `P2 = +8.86 mm`, `P3 = +4.37 mm`; vách trong `[+1.50, +1.50, +7.05, +7.05] mm`.
- **DFM FDM (`nozzle = 0.4 mm`):**
  - `sharp_slivers`: **PASS** (`0` cạnh sắc trên cả 3 mảnh).
  - `wall_thickness`: **PASS** cả 3 mảnh.
  - `overhangs`: Mảnh 2 **`1.00%` (PASS)**, Mảnh 3 **PASS**, Mảnh 1 **`6.07%`** *(chỉ ở mặt sàn đáy `Z=2.5` nằm trên khi in úp — bật Tree Support nhẹ trong Bambu Studio)*.

---

## 5. Thiết lập in khuyến nghị (Bambu Lab A1 mini)

- **Vật liệu:** **PETG** (khuyến nghị) hoặc **PLA+**.
- **Slicer:** Layer `0.20mm Standard` *(khuyên dùng `0.16mm Optimal` cho Mảnh 2)*, **`4 walls`**, **`20% Gyroid` infill**.
- **Support:**
  - `STL_Case_2_Than_Duoi_Console.stl`: **Tắt support (`OFF`)**.
  - `STL_Case_3_Nap_Day.stl`: **Tắt support (`OFF`)**.
  - `STL_Case_1_Hop_Tren.stl`: Bật **Tree Support (Auto)** nhẹ bên trong để đỡ phần sàn `Z=2.5`.

# TÀI LIỆU KỸ THUẬT & LOG LẮP RÁP: CỤM BƠM ĐỊNH LƯỢNG MÀNG THỦY LỰC

Tài liệu này tổng hợp toàn bộ cấu hình phần cứng, quy trình xử lý cơ khí/keo làm kín, sơ đồ đấu dây chi tiết và mã nguồn điều khiển đã kiểm thử thực tế cho hệ thống bơm định lượng sử dụng động cơ bước tuyến tính **Haydon Kerk 43F4K** và van điện từ **SMC LVM095R-5C-Q**.

---

## 1. Danh sách linh kiện hệ thống (BOM)

| STT | Tên linh kiện | Thông số kỹ thuật chính | Vai trò trong hệ thống |
| :--- | :--- | :--- | :--- |
| 1 | **Động cơ bước tuyến tính** | Ametek Haydon Kerk **43F4K** (Size 17, 4 dây lưỡng cực: cặp Đỏ & cặp Xanh, bản trục xuyên suốt *Non-captive*) | Tạo lực đẩy tịnh tiến ép màng thủy lực để bơm chất lỏng |
| 2 | **Van điện từ vi lưu** | **SMC LVM095R-5C-Q** (24VDC, 2/2 hoặc 3/2 tùy biến thể cổng, màng cách ly hóa chất) | Đóng/ngắt, điều hướng dòng hút – xả đồng bộ với nhịp motor |
| 3 | **Vi điều khiển** | **Arduino Nano V3.0** (Chip ATmega328P, cổng Type-C, chip nạp CH340) | Bộ não trung tâm xuất xung bước và điều khiển logic van |
| 4 | **Driver động cơ bước** | **A4988** (kèm tản nhiệt nhôm) | Khuếch đại xung điều khiển 2 cuộn dây motor bước |
| 5 | **Đế mở rộng Driver** | **DRV8825 / A4988 Stepper Driver Shield** (tích hợp sẵn tụ lọc $100\mu\text{F}/35\text{V}$, nối tắt `RST-SLP`, công tắc DIP chỉnh vi bước) | Giao tiếp trung gian gọn gàng giữa Arduino Nano, nguồn 12V và motor |
| 6 | **Nguồn động lực** | Nguồn DC **12V – 24V** (hiện đang test ổn định ở **12V**) | Cấp nguồn công suất cho motor (và van SMC 24VDC ở giai đoạn sau) |
| 7 | **Vật tư cơ khí & làm kín** | Dầu máy may (dầu thủy lực truyền động), keo **X'traseal Gray RTV Silicone**, cồn vệ sinh công nghiệp | Truyền áp lực thủy lực lên màng bơm và làm kín buồng dầu |

---

## 2. Nhật ký quá trình lắp ráp & Xử lý cơ khí (Build Log)

### Giai đoạn 1: Phục hồi buồng dầu & Làm kín bằng keo RTV
* **Môi chất truyền động:** Buồng dầu trung gian sử dụng **dầu máy may** để truyền lực từ piston/trục đẩy lên màng bơm.
* **Xử lý bọt khí & chống khóa thủy lực (Hydraulic Lock):**
  * Châm dầu từ từ kết hợp lắc/gõ nhẹ để xả sạch bọt khí bị kẹt dưới màng bơm (tránh hiện tượng nén khí gây sai số định lượng).
  * Chừa khoảng trống giãn nở hợp lý (không đổ tràn đầy 100% miệng buồng dầu) để khi đóng nắp và siết ốc không tạo áp suất ngược làm bung keo hoặc kẹt màng.
* **Quy trình dán keo X'traseal Gray RTV Silicone:**
  * Lau sạch tuyệt đối màng dầu bám trên rãnh dán và mặt bích bằng cồn để keo bám dính tốt nhất.
  * Trét đường keo RTV đều quanh rãnh, ốp nắp buồng bơm và **siết gá ngay 2 ốc cố định** để ép khít mặt bích trong suốt quá trình lưu hóa.
  * **Trạng thái hiện tại:** Đã qua hơn 12–14 giờ lưu hóa (se mặt tốt), đang chờ đủ mốc **24 giờ** để keo đóng rắn sâu hoàn toàn trước khi lắp trục vít me và kiểm tra áp lực thực tế (test rỉ dầu bằng khăn giấy trắng).

### Giai đoạn 2: Đấu nối phần cứng & Kiểm thử động cơ không tải
* Đã xác định chính xác 2 pha lưỡng cực của motor Haydon Kerk 43F4K gồm **cặp dây Đỏ** và **cặp dây Xanh**.
* Hoàn tất đấu nối giữa **Arduino Nano V3**, **Đế mở rộng A4988**, **Nguồn 12V** và **Motor Haydon Kerk 43F4K**.
* Đã nạp code test qua Arduino IDE (chọn Board `Arduino Nano`, Processor `ATmega328P (Old Bootloader)`).
* **Kết quả kiểm thử:** Khi cấp nguồn 5V qua Type-C và nguồn 12V vào domino xanh lá, rotor motor **quay thuận – nghịch mượt mà, êm ái, không rung kẹt hay quá nhiệt**.

---

## 3. Sơ đồ khai báo chân & Đấu nối chi tiết (Pinout)

> **Bản vẽ Schematic nâng cấp hoàn chỉnh:** Xem checklist đấu nối từng dây, Net Label và khối mở rộng IoT (`Nguồn 24V + XL4015`, `OLED GM009605 v4.3`, `Rotary Encoder`, `HOME`, `E-STOP`, `Van SMC MOSFET`, `ESP32-CAM`) tại [So_do_dau_noi_Schematic.md](./So_do_dau_noi_Schematic.md).

### 3.1. Kết nối Arduino Nano V3 $\leftrightarrow$ Đế mở rộng A4988
Trên đế mở rộng A4988, cụm chân tín hiệu góc dưới bên phải gồm 3 hàng màu: **Vàng (`S` - Signal)**, **Đỏ (`V` - 5V Logic)**, **Đen (`G` - GND)**.

| Chân trên Arduino Nano V3 | Chân trên Đế Driver A4988 | Chức năng | Ghi chú đấu nối |
| :--- | :--- | :--- | :--- |
| **`D2`** (cạnh phải) | **Hàng Vàng – Chân giữa (`STEP`)** | Xung bước điều khiển tốc độ & hành trình | Nằm liền kề `GND`, `D3`, `D4` |
| **`~D3`** (cạnh phải) | **Hàng Vàng – Chân phải (`DIR`)** | Điều khiển chiều quay thuận / nghịch | Đảo chiều tịnh tiến trục vít me |
| **`D4`** (cạnh phải) | **Hàng Vàng – Chân trái (`EN`)** | Bật / tắt giữ lực motor (`LOW` = Bật) | Giúp thả lỏng motor khi nghỉ để chống nóng |
| **`+5V`** (cạnh trái) | **Hàng Đỏ (`V`)** – 1 chân bất kỳ | Nguồn nuôi mạch logic 5V cho chip A4988 | 3 chân đỏ trên đế nối thông nhau |
| **`GND`** (cạnh phải) | **Hàng Đen (`G`)** – 1 chân bất kỳ | Mass chung (Common Ground) | Đã nối thông nội mạch với `GND` nguồn 12V |

### 3.2. Kết nối Nguồn & Động cơ trên Đế mở rộng A4988
* **Domino nguồn xanh lá (`12-24V`, góc trên bên trái):**
  * Lỗ trái (**`VIN`**) $\rightarrow$ Cực dương **`+12V`** của nguồn DC.
  * Lỗ phải (**`GND`**) $\rightarrow$ Cực âm **`-12V`** của nguồn DC.
* **Giắc cắm motor 4 chân màu trắng (góc trên bên phải, thứ tự từ trái sang phải: `2B - 2A - 1A - 1B`):**
  * Chân **`2B`** & **`2A`** (2 chân bên trái) $\rightarrow$ Đấu vào **cặp dây Xanh** của motor Haydon Kerk 43F4K.
  * Chân **`1A`** & **`1B`** (2 chân bên phải) $\rightarrow$ Đấu vào **cặp dây Đỏ** của motor Haydon Kerk 43F4K.
* **Công tắc DIP chỉnh vi bước (`MS3 - MS2 - MS1`, bên trái bo):**
  * Cả 3 cần gạt đang đặt ở vị trí **`0`** (gạt xuống dưới) $\rightarrow$ Chế độ **Full Step** ($200\text{ bước/vòng}$, cho mô-men xoắn và lực đẩy dọc trục lớn nhất).

### 3.3. Quy hoạch chân mở rộng cho Van điện từ SMC LVM095R-5C-Q (Giai đoạn tiếp theo)
* **Chân điều khiển dự kiến trên Arduino Nano V3:** **`D5`** (hoặc `D6`).
* **Mạch công suất trung gian:** Sử dụng 1 module **MOSFET (LR7843 / IRF520)** hoặc **Relay 5V cách ly opto** để đóng/ngắt nguồn **24VDC** cho cuộn hút van **SMC LVM095R-5C-Q** (kèm diode dập xung ngược 1N4007 mắc song song hai đầu cuộn dây van).

---

## 4. Mã nguồn kiểm thử đã chạy thành công (Arduino C++)

```cpp
// Khai báo chân kết nối Arduino Nano V3 -> Đế driver A4988
const int stepPin = 2;  // D2 -> STEP
const int dirPin  = 3;  // D3 -> DIR
const int enPin   = 4;  // D4 -> EN

// Thông số vận hành ở chế độ Full Step (MS1=0, MS2=0, MS3=0)
const int stepsPerRev = 200;   // 200 bước = 1 vòng quay chuẩn (1.8 độ/bước)
const int stepDelay   = 2000;  // Độ trễ nửa xung (microseconds) -> Tốc độ êm, dễ quan sát

void setup() {
  pinMode(stepPin, OUTPUT);
  pinMode(dirPin, OUTPUT);
  pinMode(enPin, OUTPUT);

  // Kích hoạt driver A4988 (mức LOW là cho phép hoạt động)
  digitalWrite(enPin, LOW);
}

void loop() {
  // 1. Quay thuận 1 vòng (200 bước)
  digitalWrite(dirPin, HIGH);
  for (int i = 0; i < stepsPerRev; i++) {
    digitalWrite(stepPin, HIGH);
    delayMicroseconds(stepDelay);
    digitalWrite(stepPin, LOW);
    delayMicroseconds(stepDelay);
  }
  delay(800); // Nghỉ 0.8 giây

  // 2. Quay nghịch 1 vòng (200 bước)
  digitalWrite(dirPin, LOW);
  for (int i = 0; i < stepsPerRev; i++) {
    digitalWrite(stepPin, HIGH);
    delayMicroseconds(stepDelay);
    digitalWrite(stepPin, LOW);
    delayMicroseconds(stepDelay);
  }
  delay(800); // Nghỉ 0.8 giây
}
```

---

## 5. Các giới hạn kỹ thuật & Lưu ý vận hành quan trọng

1. **Giới hạn hành trình cơ khí (Stroke Limit):**
   * Khi chưa lắp trục vít me, rotor xoay tự do vô hạn vòng.
   * Khi đã lắp trục vít me vào cụm bơm, hành trình bị giới hạn cứng bởi chiều dài phần ren trục và độ sâu buồng màng bơm. Tuyệt đối không chạy quá số bước cho phép để tránh **đâm kịch đáy làm rách màng/vỡ đai ốc nhựa bên trong rotor** hoặc **tuột trục khỏi rotor**.
2. **Định chuẩn điểm gốc (Homing) & Giới hạn mềm (Soft Limit):**
   * Cần đo bước ren (*lead*, tính bằng $\text{mm/vòng}$) của trục vít me để quy đổi chính xác:
     $$\text{Số bước} = \frac{\text{Hành trình cần đẩy (mm)}}{\text{Bước ren (mm/vòng)}} \times 200$$
   * Khuyến nghị gắn thêm 1 công tắc hành trình mini (*Limit Switch*) ở điểm lùi sau cùng để thực hiện chu trình `Homing` về tọa độ `0` mỗi khi cấp nguồn.
3. **Thứ tự bật/tắt nguồn an toàn:**
   * **Khi bật:** Cắm cáp Type-C (5V logic) vào Arduino Nano trước $\rightarrow$ Bật nguồn 12V cho đế A4988 sau.
   * **Khi tắt:** Ngắt nguồn 12V trước $\rightarrow$ Rút cáp Type-C sau. Không tháo/cắm giắc motor khi đang cấp điện 12V.
4. **Kế hoạch triển khai tiếp theo (Next Steps):**
   * Kiểm tra độ kín keo RTV trên buồng dầu sau mốc 24 giờ và lắp trục vít me.
   * Đấu nối mạch công suất điều khiển van điện từ **SMC LVM095R-5C-Q** vào chân `D5` của Arduino Nano.
   * Viết chương trình điều khiển chu trình bơm định lượng khép kín: *Mở van hút $\rightarrow$ Lùi trục hút dầu $\rightarrow$ Đóng van hút / Mở van xả $\rightarrow$ Đẩy trục định lượng thể tích chính xác theo số bước*.
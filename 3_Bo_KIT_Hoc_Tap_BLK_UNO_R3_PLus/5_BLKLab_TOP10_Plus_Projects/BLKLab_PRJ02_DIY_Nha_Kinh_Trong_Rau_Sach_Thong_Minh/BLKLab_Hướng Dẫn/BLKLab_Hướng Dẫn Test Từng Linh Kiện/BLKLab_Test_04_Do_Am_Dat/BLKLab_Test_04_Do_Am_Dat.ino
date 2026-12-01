/* =================================================================================================*
 *                                          BANLINHKIEN.COM                                         *
 *==================================================================================================*
 *        TEST LINH KIỆN: Cảm Biến Độ Ẩm Đất
 *        Thuộc dự án   : PRJ02 - DIY Nhà Kính Trồng Rau Sạch Thông Minh
 *        Sơ đồ đấu nối : xem file ảnh "BLKLab_Sơ Đồ Đấu Nối.jpg" trong cùng thư mục
 *
 * Đấu nối:
 * Nối Đầu Dò Độ Ẩm Đất YL-69 với Module Cảm Biến Đo Độ Ẩm Đất TH
 *   1 <-> 1  ;   2 <-> 2
 * Nối Arduino UNO R3 với Module Cảm Biến Đo Độ Ẩm Đất TH
 *   A0 <-> A0  ;   GND <-> GND  ;   5V <-> VCC
 *
 * Thư viện cần cài: Không cần thư viện
 *
 * Các bước test:
 *   1. Nối đầu dò với module, nối module với Arduino theo sơ đồ.
 *   2. Nạp code, mở Serial Monitor 9600 baud.
 *   3. Để đầu dò ngoài không khí, ghi lại giá trị.
 *   4. Cắm đầu dò vào cốc nước / đất ẩm, ghi lại giá trị.
 *
 * Kết quả mong đợi:
 *   - Giá trị ADC (0 - 1023) in ra mỗi 0.5 giây.
 *   - Khi đầu dò khô và khi nhúng nước, giá trị thay đổi rõ rệt (chênh lệch vài trăm đơn vị).
 *   - Đèn D0 trên module sáng/tắt khi độ ẩm vượt ngưỡng chỉnh bằng biến trở.
 *
 * Lưu ý:
 *   - Giá trị đứng yên ở 0 hoặc 1023: kiểm tra dây A0, VCC, GND.
 *   - Không nên để đầu dò cắm trong đất ẩm liên tục khi không dùng (dễ bị ăn mòn).
 */

#define SOIL_PIN A0                         // Chân A0 của module độ ẩm đất nối với A0
#define SOIL_MIN 200                          // Giá trị tối thiểu (theo code dự án)
#define SOIL_MAX 800                          // Giá trị tối đa (theo code dự án)

void setup() {
  Serial.begin(9600);
  Serial.println(F("===== TEST CAM BIEN DO AM DAT ====="));
}

void loop() {
  int raw = analogRead(SOIL_PIN);             // Đọc giá trị ADC 0 - 1023
  int percent = constrain(map(raw, SOIL_MIN, SOIL_MAX, 0, 100), 0, 100);
  Serial.print(F("Gia tri ADC: ")); Serial.print(raw);
  Serial.print(F("   |   % (theo cong thuc du an): ")); Serial.print(percent);
  Serial.println(F(" %"));
  delay(500);
}

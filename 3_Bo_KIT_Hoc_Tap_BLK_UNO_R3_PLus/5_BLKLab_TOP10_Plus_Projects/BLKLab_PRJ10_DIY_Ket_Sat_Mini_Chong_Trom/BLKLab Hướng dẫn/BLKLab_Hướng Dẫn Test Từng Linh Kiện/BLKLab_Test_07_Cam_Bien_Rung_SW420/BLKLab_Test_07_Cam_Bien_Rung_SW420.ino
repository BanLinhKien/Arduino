/* =================================================================================================*
 *                                          BANLINHKIEN.COM                                         *
 *==================================================================================================*
 *        TEST LINH KIỆN: Cảm Biến Rung SW-420
 *        Thuộc dự án   : PRJ10 - DIY Két Sắt Mini Chống Trộm
 *        Sơ đồ đấu nối : xem file ảnh "BLKLab_Sơ Đồ Đấu Nối.jpg" trong cùng thư mục
 *
 * Đấu nối:
 * Nối Arduino UNO R3 với Module Cảm Biến Rung SW-420
 *   5V <-> VCC  ;   GND <-> GND  ;   D13 <-> DO
 *
 * Thư viện cần cài: Không cần thư viện
 *
 * Các bước test:
 *   1. Đấu nối cảm biến theo sơ đồ (DO - D13).
 *   2. Nạp code, mở Serial Monitor 9600 baud.
 *   3. Để cảm biến yên trên bàn, sau đó gõ mạnh lên bàn / lắc cảm biến.
 *
 * Kết quả mong đợi:
 *   - Để yên: trạng thái DO giữ nguyên, Serial không in thêm.
 *   - Khi gõ / lắc: trạng thái DO thay đổi liên tục, Serial in ra các dòng thay đổi và đèn trên module nháy.
 *
 * Lưu ý:
 *   - Không phản ứng khi rung: vặn biến trở trên module để tăng độ nhạy.
 */

#define SENSOR_PIN 13                        // Chân tín hiệu số (DO) của cảm biến nối với D13

int lastState = -1;
unsigned long eventCount = 0;

void setup() {
  Serial.begin(9600);
  Serial.println(F("===== TEST CAM BIEN RUNG SW-420 ====="));
  pinMode(SENSOR_PIN, INPUT);
}

void loop() {
  int state = digitalRead(SENSOR_PIN);
  // In ra mỗi khi trạng thái thay đổi
  if (state != lastState) {
    lastState = state;
    if (state == LOW) {
      eventCount++;
      Serial.print(F("DO = LOW  -> Trang thai LOW (trang thai code du an coi la RUNG)"));
      Serial.print(F("   (lan thu ")); Serial.print(eventCount); Serial.println(F(")"));
    } else {
      Serial.println(F("DO = HIGH -> Trang thai HIGH"));
    }
  }
  delay(5);
}

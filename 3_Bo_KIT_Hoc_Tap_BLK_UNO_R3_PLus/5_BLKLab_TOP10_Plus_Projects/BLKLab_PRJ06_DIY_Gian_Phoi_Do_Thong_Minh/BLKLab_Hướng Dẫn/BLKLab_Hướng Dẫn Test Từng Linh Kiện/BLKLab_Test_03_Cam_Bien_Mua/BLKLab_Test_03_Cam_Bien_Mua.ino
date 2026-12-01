/* =================================================================================================*
 *                                          BANLINHKIEN.COM                                         *
 *==================================================================================================*
 *        TEST LINH KIỆN: Cảm Biến Mưa
 *        Thuộc dự án   : PRJ06 - DIY Giàn Phơi Đồ Thông Minh
 *        Sơ đồ đấu nối : xem file ảnh "BLKLab_Sơ Đồ Đấu Nối.jpg" trong cùng thư mục
 *
 * Đấu nối:
 * Nối Tấm Cảm Biến Mưa với Module Cảm Biến Mưa
 *   1 <-> 1  ;   2 <-> 2
 * Nối Arduino UNO R3 với Module Cảm Biến Mưa
 *   D7 <-> D0  ;   GND <-> GND  ;   5V <-> VCC
 *
 * Thư viện cần cài: Không cần thư viện
 *
 * Các bước test:
 *   1. Nối tấm cảm biến với module, nối module với Arduino theo sơ đồ (D0 - D7).
 *   2. Nạp code, mở Serial Monitor 9600 baud.
 *   3. Nhỏ vài giọt nước (hoặc chạm ngón tay ướt) lên tấm cảm biến, sau đó lau khô.
 *
 * Kết quả mong đợi:
 *   - Tấm khô: Serial in "KHONG MUA", đèn D0 trên module tắt.
 *   - Nhỏ nước: Serial in "CO MUA", đèn D0 trên module sáng.
 *
 * Lưu ý:
 *   - Không phản ứng với nước: vặn biến trở trên module để chỉnh độ nhạy.
 */

#define SENSOR_PIN 7                        // Chân tín hiệu số (DO) của cảm biến nối với D7

int lastState = -1;
unsigned long eventCount = 0;

void setup() {
  Serial.begin(9600);
  Serial.println(F("===== TEST CAM BIEN MUA ====="));
  pinMode(SENSOR_PIN, INPUT);
}

void loop() {
  int state = digitalRead(SENSOR_PIN);
  // In ra mỗi khi trạng thái thay đổi
  if (state != lastState) {
    lastState = state;
    if (state == LOW) {
      eventCount++;
      Serial.print(F("DO = LOW  -> CO MUA (tam cam bien bi uot)"));
      Serial.print(F("   (lan thu ")); Serial.print(eventCount); Serial.println(F(")"));
    } else {
      Serial.println(F("DO = HIGH -> KHONG MUA (tam cam bien kho)"));
    }
  }
  delay(50);
}

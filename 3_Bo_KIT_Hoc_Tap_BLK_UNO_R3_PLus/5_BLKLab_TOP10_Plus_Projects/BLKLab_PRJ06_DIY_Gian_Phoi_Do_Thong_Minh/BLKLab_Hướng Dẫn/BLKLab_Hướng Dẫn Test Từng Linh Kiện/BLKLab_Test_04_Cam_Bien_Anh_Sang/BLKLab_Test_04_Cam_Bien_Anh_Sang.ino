/* =================================================================================================*
 *                                          BANLINHKIEN.COM                                         *
 *==================================================================================================*
 *        TEST LINH KIỆN: Cảm Biến Ánh Sáng MS-CDS05
 *        Thuộc dự án   : PRJ06 - DIY Giàn Phơi Đồ Thông Minh
 *        Sơ đồ đấu nối : xem file ảnh "BLKLab_Sơ Đồ Đấu Nối.jpg" trong cùng thư mục
 *
 * Đấu nối:
 * Nối Arduino UNO R3 với Module Cảm Biến Ánh Sáng MS-CDS05
 *   A0 <-> DO  ;   GND <-> GND  ;   5V <-> VCC
 *
 * Thư viện cần cài: Không cần thư viện
 *
 * Các bước test:
 *   1. Đấu nối cảm biến theo sơ đồ (DO - A0, chân A0 được dùng như chân số).
 *   2. Nạp code, mở Serial Monitor 9600 baud.
 *   3. Lấy tay che kín quang trở, sau đó bỏ tay ra / chiếu đèn pin điện thoại vào.
 *
 * Kết quả mong đợi:
 *   - Trời sáng: Serial in "TROI SANG", đèn DO trên module sáng.
 *   - Che tay: Serial in "TROI TOI".
 *
 * Lưu ý:
 *   - Không đổi trạng thái: vặn biến trở trên module để chỉnh ngưỡng sáng/tối.
 */

#define SENSOR_PIN A0                        // Chân tín hiệu số (DO) của cảm biến nối với A0

int lastState = -1;
unsigned long eventCount = 0;

void setup() {
  Serial.begin(9600);
  Serial.println(F("===== TEST CAM BIEN ANH SANG MS-CDS05 ====="));
  pinMode(SENSOR_PIN, INPUT);
}

void loop() {
  int state = digitalRead(SENSOR_PIN);
  // In ra mỗi khi trạng thái thay đổi
  if (state != lastState) {
    lastState = state;
    if (state == LOW) {
      eventCount++;
      Serial.print(F("DO = LOW  -> TROI SANG"));
      Serial.print(F("   (lan thu ")); Serial.print(eventCount); Serial.println(F(")"));
    } else {
      Serial.println(F("DO = HIGH -> TROI TOI (bi che)"));
    }
  }
  delay(50);
}

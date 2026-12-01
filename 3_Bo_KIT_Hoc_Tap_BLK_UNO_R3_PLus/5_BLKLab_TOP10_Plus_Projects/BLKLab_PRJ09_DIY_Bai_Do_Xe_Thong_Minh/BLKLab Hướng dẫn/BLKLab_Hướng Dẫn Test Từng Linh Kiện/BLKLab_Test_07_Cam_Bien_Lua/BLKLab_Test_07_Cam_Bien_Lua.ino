/* =================================================================================================*
 *                                          BANLINHKIEN.COM                                         *
 *==================================================================================================*
 *        TEST LINH KIỆN: Cảm Biến Phát Hiện Lửa
 *        Thuộc dự án   : PRJ09 - DIY Bãi Đỗ Xe Thông Minh
 *        Sơ đồ đấu nối : xem file ảnh "BLKLab_Sơ Đồ Đấu Nối.jpg" trong cùng thư mục
 *
 * Đấu nối:
 * Nối Arduino UNO R3 với Module Cảm Biến Phát Hiện Lửa
 *   5V <-> VCC  ;   GND <-> GND  ;   D4 <-> D0
 *
 * Thư viện cần cài: Không cần thư viện
 *
 * Các bước test:
 *   1. Đấu nối cảm biến theo sơ đồ (D0 - D4).
 *   2. Nạp code, mở Serial Monitor 9600 baud.
 *   3. Bật bật lửa cách mắt cảm biến khoảng 20 - 50 cm rồi tắt đi (có người lớn giám sát).
 *
 * Kết quả mong đợi:
 *   - Không có lửa: Serial in "An toan".
 *   - Có ngọn lửa: Serial in "PHAT HIEN LUA!", đèn D0 trên module sáng.
 *
 * Lưu ý:
 *   - Luôn có người lớn giám sát khi dùng lửa, để xa vật dễ cháy.
 *   - Không phát hiện: vặn biến trở trên module để tăng độ nhạy; tránh ánh nắng trực tiếp (gây báo sai).
 */

#define SENSOR_PIN 4                        // Chân tín hiệu số (DO) của cảm biến nối với D4

int lastState = -1;
unsigned long eventCount = 0;

void setup() {
  Serial.begin(9600);
  Serial.println(F("===== TEST CAM BIEN PHAT HIEN LUA ====="));
  pinMode(SENSOR_PIN, INPUT);
}

void loop() {
  int state = digitalRead(SENSOR_PIN);
  // In ra mỗi khi trạng thái thay đổi
  if (state != lastState) {
    lastState = state;
    if (state == LOW) {
      eventCount++;
      Serial.print(F("DO = LOW  -> PHAT HIEN LUA!"));
      Serial.print(F("   (lan thu ")); Serial.print(eventCount); Serial.println(F(")"));
    } else {
      Serial.println(F("DO = HIGH -> An toan - khong co lua"));
    }
  }
  delay(50);
}

/* =================================================================================================*
 *                                          BANLINHKIEN.COM                                         *
 *==================================================================================================*
 *        TEST LINH KIỆN: Cảm Biến Khí Gas MQ2
 *        Thuộc dự án   : PRJ09 - DIY Bãi Đỗ Xe Thông Minh
 *        Sơ đồ đấu nối : xem file ảnh "BLKLab_Sơ Đồ Đấu Nối.jpg" trong cùng thư mục
 *
 * Đấu nối:
 * Nối Arduino UNO R3 với Module Cảm Biến Khí Gas MQ2
 *   5V <-> VCC  ;   GND <-> GND  ;   D3 <-> D0
 *
 * Thư viện cần cài: Không cần thư viện
 *
 * Các bước test:
 *   1. Đấu nối cảm biến theo sơ đồ (D0 - D3, chân A0 để trống).
 *   2. Nạp code, mở Serial Monitor 9600 baud.
 *   3. Chờ cảm biến làm nóng 1 - 2 phút (cảm biến hơi ấm là bình thường).
 *   4. Xịt nhẹ gas bật lửa (KHÔNG bật lửa) hoặc đưa khói nhang lại gần cảm biến.
 *
 * Kết quả mong đợi:
 *   - Không khí sạch: Serial in "Khong khi binh thuong".
 *   - Có gas / khói: Serial in "PHAT HIEN KHI GAS / KHOI!", đèn D0 trên module sáng.
 *
 * Lưu ý:
 *   - Mới cấp nguồn cảm biến có thể báo sai trong 1 - 2 phút đầu (đang làm nóng).
 *   - Chỉnh ngưỡng báo bằng biến trở trên module. Thử nghiệm ở nơi thoáng khí, có người lớn giám sát.
 */

#define SENSOR_PIN 3                        // Chân tín hiệu số (DO) của cảm biến nối với D3

int lastState = -1;
unsigned long eventCount = 0;

void setup() {
  Serial.begin(9600);
  Serial.println(F("===== TEST CAM BIEN KHI GAS MQ2 ====="));
  pinMode(SENSOR_PIN, INPUT);
}

void loop() {
  int state = digitalRead(SENSOR_PIN);
  // In ra mỗi khi trạng thái thay đổi
  if (state != lastState) {
    lastState = state;
    if (state == LOW) {
      eventCount++;
      Serial.print(F("DO = LOW  -> PHAT HIEN KHI GAS / KHOI!"));
      Serial.print(F("   (lan thu ")); Serial.print(eventCount); Serial.println(F(")"));
    } else {
      Serial.println(F("DO = HIGH -> Khong khi binh thuong"));
    }
  }
  delay(100);
}

/* =================================================================================================*
 *                                          BANLINHKIEN.COM                                         *
 *==================================================================================================*
 *        TEST LINH KIỆN: Động Cơ Servo SG90
 *        Thuộc dự án   : PRJ10 - DIY Két Sắt Mini Chống Trộm
 *        Sơ đồ đấu nối : xem file ảnh "BLKLab_Sơ Đồ Đấu Nối.jpg" trong cùng thư mục
 *
 * Đấu nối:
 * Nối Arduino UNO R3 với Động Cơ Servo SG90
 *   GND <-> Nâu  ;   5V <-> Đỏ  ;   D12 <-> Vàng
 *
 * Thư viện cần cài: Servo (có sẵn trong Arduino IDE)
 *
 * Các bước test:
 *   1. Đấu nối servo theo sơ đồ (Nâu - GND, Đỏ - 5V, Vàng - chân tín hiệu).
 *   2. Lắp càng (tay quay) nhựa vào trục servo để dễ quan sát.
 *   3. Nạp code, mở Serial Monitor 9600 baud.
 *   4. Quan sát servo quay qua các góc 0° - 90° - 180°, sau đó quét liên tục.
 *
 * Kết quả mong đợi:
 *   - Servo quay đúng góc in trên Serial Monitor: 0° → 90° → 180° → 90°.
 *   - Sau đó servo quét qua lại mượt mà, không giật, không kêu rè rè liên tục.
 *
 * Lưu ý:
 *   - Nếu Arduino bị reset / servo giật khi quay: nguồn USB yếu, hãy cấp thêm nguồn adapter cho Arduino.
 *   - Servo chỉ kêu mà không quay: kiểm tra dây tín hiệu (Vàng) và bánh răng servo.
 *   - Trong dự án: góc 0° = khóa chốt, góc 90° = mở chốt.
 */

#include <Servo.h>                         // Thư viện điều khiển Servo

#define SERVO1_PIN 12                       // Dây tín hiệu (Vàng) Chot khoa nối với D12

Servo servo1;
const byte SERVO_COUNT = 1;
Servo* servos[SERVO_COUNT] = {&servo1};
const char* servoNames[SERVO_COUNT] = {"Chot khoa"};

void setup() {
  Serial.begin(9600);
  Serial.println(F("===== TEST DONG CO SERVO SG90 ====="));
  servo1.attach(SERVO1_PIN);

  // Kiểm tra lần lượt từng servo qua các góc cố định
  const int goc[4] = {0, 90, 180, 90};
  for (byte s = 0; s < SERVO_COUNT; s++) {
    Serial.print(F("--- Kiem tra ")); Serial.println(servoNames[s]);
    for (byte i = 0; i < 4; i++) {
      Serial.print(F("  Quay toi goc ")); Serial.print(goc[i]); Serial.println(F(" do"));
      servos[s]->write(goc[i]);
      delay(1000);
    }
  }
  Serial.println(F("--- Quet lien tuc 0 -> 180 -> 0 do"));
}

void loop() {
  for (int g = 0; g <= 180; g += 2) {         // Quét từ 0 đến 180 độ
    for (byte s = 0; s < SERVO_COUNT; s++) servos[s]->write(g);
    delay(15);
  }
  for (int g = 180; g >= 0; g -= 2) {         // Quét từ 180 về 0 độ
    for (byte s = 0; s < SERVO_COUNT; s++) servos[s]->write(g);
    delay(15);
  }
}

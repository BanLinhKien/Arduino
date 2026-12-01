/* =================================================================================================*
 *                                          BANLINHKIEN.COM                                         *
 *==================================================================================================*
 *        TEST LINH KIỆN: 2 LED Đơn 5mm
 *        Thuộc dự án   : PRJ08 - DIY Đồng Hồ Đếm Ngược Trong Cờ Vua
 *        Sơ đồ đấu nối : xem file ảnh "BLKLab_Sơ Đồ Đấu Nối.jpg" trong cùng thư mục
 *
 * Đấu nối:
 * Nối Arduino UNO R3 với 2 LED 5mm
 *   D12 <-> Black (qua trở 220Ω)  ;   D13 <-> White (qua trở 220Ω)  ;   GND <-> GND
 *
 * Thư viện cần cài: Không cần thư viện
 *
 * Các bước test:
 *   1. Cắm LED lên board test: chân dài (Anode +) nối qua trở 220Ω tới chân Arduino, chân ngắn (Cathode -) nối GND.
 *   2. Nạp code, mở Serial Monitor 9600 baud.
 *   3. Quan sát các LED.
 *
 * Kết quả mong đợi:
 *   - Lần lượt từng LED sáng theo thứ tự (Serial in tên LED đang sáng).
 *   - Sau đó tất cả LED cùng sáng rồi cùng tắt 3 lần.
 *   - LED nào không sáng đúng lượt → kiểm tra LED / trở / dây của LED đó.
 *
 * Lưu ý:
 *   - LED không sáng: thử cắm ngược chiều LED (chân dài là +).
 *   - Sơ đồ dự án nối LED trực tiếp; nên thêm trở 220Ω để bảo vệ LED và chân Arduino.
 */

// Danh sách LED cần test (mỗi LED nối qua trở 220 ohm)
const byte LED_COUNT = 2;
const byte ledPins[LED_COUNT]   = {12, 13};
const char* ledNames[LED_COUNT] = {"LED Black (D12)", "LED White (D13)"};

void allLeds(byte state) {
  for (byte i = 0; i < LED_COUNT; i++) digitalWrite(ledPins[i], state);
}

void setup() {
  Serial.begin(9600);
  Serial.println(F("===== TEST 2 LED DON ====="));
  for (byte i = 0; i < LED_COUNT; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }
}

void loop() {
  // Bước 1: Lần lượt từng LED sáng
  for (byte i = 0; i < LED_COUNT; i++) {
    Serial.print(F("Dang sang: ")); Serial.println(ledNames[i]);
    digitalWrite(ledPins[i], HIGH);
    delay(700);
    digitalWrite(ledPins[i], LOW);
  }
  // Bước 2: Tất cả LED cùng sáng / tắt 3 lần
  Serial.println(F("Tat ca LED: nhay 3 lan"));
  for (byte k = 0; k < 3; k++) {
    allLeds(HIGH); delay(400);
    allLeds(LOW);  delay(400);
  }
  delay(500);
}

/* =================================================================================================*
 *                                          BANLINHKIEN.COM                                         *
 *==================================================================================================*
 *        TEST LINH KIỆN: 10 LED Đơn 5mm
 *        Thuộc dự án   : PRJ01 - Làm Hiệu Ứng Siêu Đẹp Với LED Đơn Bằng Arduino
 *        Sơ đồ đấu nối : xem file ảnh "BLKLab_Sơ Đồ Đấu Nối.jpg" trong cùng thư mục
 *
 * Đấu nối:
 * Nối Arduino UNO R3 với 10 LED Đơn 5mm
 *   D2 <-> L1 (qua trở 220Ω)  ;   D3 <-> L2 (qua trở 220Ω)  ;   D4 <-> L3 (qua trở 220Ω)
 *   D5 <-> L4 (qua trở 220Ω)  ;   D6 <-> L5 (qua trở 220Ω)  ;   D7 <-> L6 (qua trở 220Ω)
 *   D8 <-> L7 (qua trở 220Ω)  ;   D9 <-> L8 (qua trở 220Ω)  ;   D10 <-> L9 (qua trở 220Ω)
 *   D11 <-> L10 (qua trở 220Ω)  ;   GND <-> GND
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
 */

// Danh sách LED cần test (mỗi LED nối qua trở 220 ohm)
const byte LED_COUNT = 10;
const byte ledPins[LED_COUNT]   = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
const char* ledNames[LED_COUNT] = {"LED 1 (D2)", "LED 2 (D3)", "LED 3 (D4)", "LED 4 (D5)", "LED 5 (D6)", "LED 6 (D7)", "LED 7 (D8)", "LED 8 (D9)", "LED 9 (D10)", "LED 10 (D11)"};

void allLeds(byte state) {
  for (byte i = 0; i < LED_COUNT; i++) digitalWrite(ledPins[i], state);
}

void setup() {
  Serial.begin(9600);
  Serial.println(F("===== TEST 10 LED DON ====="));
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
    delay(300);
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

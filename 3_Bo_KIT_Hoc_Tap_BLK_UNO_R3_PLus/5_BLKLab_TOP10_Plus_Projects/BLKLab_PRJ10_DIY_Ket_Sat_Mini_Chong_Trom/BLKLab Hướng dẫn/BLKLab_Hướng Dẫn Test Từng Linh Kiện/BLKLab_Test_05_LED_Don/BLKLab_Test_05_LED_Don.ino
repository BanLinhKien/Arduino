/* =================================================================================================*
 *                                          BANLINHKIEN.COM                                         *
 *==================================================================================================*
 *        TEST LINH KIỆN: LED Đỏ 5mm
 *        Thuộc dự án   : PRJ10 - DIY Két Sắt Mini Chống Trộm
 *        Sơ đồ đấu nối : xem file ảnh "BLKLab_Sơ Đồ Đấu Nối.jpg" trong cùng thư mục
 *
 * Đấu nối:
 * Nối Arduino UNO R3 với LED Phủ Đỏ 5mm
 *   D11 <-> LED (qua trở 220Ω)  ;   GND <-> GND
 *
 * Thư viện cần cài: Không cần thư viện
 *
 * Các bước test:
 *   1. Cắm LED lên board test: chân dài (Anode +) nối qua trở 220Ω tới chân Arduino, chân ngắn (Cathode -) nối GND.
 *   2. Nạp code, mở Serial Monitor 9600 baud.
 *   3. Quan sát các LED.
 *
 * Kết quả mong đợi:
 *   - LED nháy 3 lần nhanh, sau đó sáng 1 giây - tắt 1 giây liên tục.
 *   - Serial Monitor in trạng thái SANG / TAT tương ứng.
 *
 * Lưu ý:
 *   - LED không sáng: thử cắm ngược chiều LED (chân dài là +).
 */

#define LED_PIN 11                          // Chân LED (qua trở 220 ohm) nối với D11

void setup() {
  Serial.begin(9600);
  Serial.println(F("===== TEST LED DON ====="));
  pinMode(LED_PIN, OUTPUT);
  for (byte i = 0; i < 3; i++) {              // Nháy nhanh 3 lần báo bắt đầu
    digitalWrite(LED_PIN, HIGH); delay(150);
    digitalWrite(LED_PIN, LOW);  delay(150);
  }
}

void loop() {
  digitalWrite(LED_PIN, HIGH);
  Serial.println(F("LED: SANG"));
  delay(1000);
  digitalWrite(LED_PIN, LOW);
  Serial.println(F("LED: TAT"));
  delay(1000);
}

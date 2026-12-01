/* =================================================================================================*
 *                                          BANLINHKIEN.COM                                         *
 *==================================================================================================*
 *        TEST LINH KIỆN: Cảm Biến Siêu Âm SRF04
 *        Thuộc dự án   : PRJ04 - DIY Hệ Thống Cảnh Báo Ngập Úng, Lũ Lụt
 *        Sơ đồ đấu nối : xem file ảnh "BLKLab_Sơ Đồ Đấu Nối.jpg" trong cùng thư mục
 *
 * Đấu nối:
 * Nối Arduino UNO R3 với Cảm Biến Siêu Âm SRF04
 *   5V <-> VCC  ;   D2 <-> TRIG  ;   D3 <-> ECHO
 *   GND <-> GND
 *
 * Thư viện cần cài: Không cần thư viện
 *
 * Các bước test:
 *   1. Đấu nối cảm biến theo sơ đồ (TRIG - D2, ECHO - D3).
 *   2. Nạp code, mở Serial Monitor 9600 baud.
 *   3. Đưa bàn tay / quyển sách lại gần rồi ra xa phía trước cảm biến.
 *   4. Dùng thước đo so sánh với khoảng cách in ra.
 *
 * Kết quả mong đợi:
 *   - Khoảng cách (cm) in ra liên tục mỗi 0.3 giây.
 *   - Đưa vật lại gần thì số giảm, ra xa thì số tăng; sai số khoảng ±1 cm.
 *   - Không có vật cản (xa hơn ~4 m) sẽ báo "Ngoai tam do".
 *
 * Lưu ý:
 *   - Luôn báo "Ngoai tam do": kiểm tra lại TRIG/ECHO có bị đảo chân không.
 *   - Tầm đo tin cậy: 2 cm - 400 cm.
 */

#define TRIG_PIN 2                          // Chân TRIG nối với D2
#define ECHO_PIN 3                          // Chân ECHO nối với D3

void setup() {
  Serial.begin(9600);
  Serial.println(F("===== TEST CAM BIEN SIEU AM SRF04 ====="));
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
}

void loop() {
  // Phát xung 10us vào chân TRIG
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Đo độ rộng xung ở chân ECHO (timeout 30ms ~ 5m)
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000UL);

  if (duration == 0) {
    Serial.println(F("Ngoai tam do (hoac loi day TRIG/ECHO)"));
  } else {
    float distance = duration * 0.034 / 2;    // Đổi thời gian ra khoảng cách (cm)
    Serial.print(F("Khoang cach: "));
    Serial.print(distance, 1);
    Serial.println(F(" cm"));
  }
  delay(300);
}

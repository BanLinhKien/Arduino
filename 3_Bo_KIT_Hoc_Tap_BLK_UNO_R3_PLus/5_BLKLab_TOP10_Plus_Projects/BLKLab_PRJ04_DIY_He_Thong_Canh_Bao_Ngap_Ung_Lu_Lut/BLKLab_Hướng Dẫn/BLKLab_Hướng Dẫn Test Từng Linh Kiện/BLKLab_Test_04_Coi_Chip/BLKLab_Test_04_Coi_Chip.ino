/* =================================================================================================*
 *                                          BANLINHKIEN.COM                                         *
 *==================================================================================================*
 *        TEST LINH KIỆN: Còi Chíp 5V
 *        Thuộc dự án   : PRJ04 - DIY Hệ Thống Cảnh Báo Ngập Úng, Lũ Lụt
 *        Sơ đồ đấu nối : xem file ảnh "BLKLab_Sơ Đồ Đấu Nối.jpg" trong cùng thư mục
 *
 * Đấu nối:
 * Nối Arduino UNO R3 với Còi Chíp 5V
 *   D6 <-> +  ;   GND <-> -
 *
 * Thư viện cần cài: Không cần thư viện
 *
 * Các bước test:
 *   1. Đấu nối còi: chân dài (+) vào D6, chân ngắn (-) vào GND.
 *   2. Nạp code, mở Serial Monitor 9600 baud.
 *   3. Lắng nghe còi.
 *
 * Kết quả mong đợi:
 *   - Còi kêu 3 tiếng bíp ngắn, nghỉ, rồi 1 tiếng bíp dài; lặp lại liên tục.
 *   - Serial Monitor in trạng thái BAT/TAT tương ứng.
 *
 * Lưu ý:
 *   - Còi không kêu: kiểm tra chiều chân (+/-). Còi chíp 5V là loại còi tích cực (active) - chỉ cần cấp mức HIGH là kêu.
 *   - Trong code dự án, còi được điều khiển ngược (HIGH = tắt, LOW = kêu) để phù hợp còi kích mức thấp. Với bài test này còi sẽ kêu ở 1 trong 2 trạng thái - chỉ cần nghe thấy tiếng bíp đều là còi tốt.
 */

#define BUZZER_PIN 6                        // Chân (+) của còi chíp nối với D6

void beep(unsigned int onMs, unsigned int offMs) {
  digitalWrite(BUZZER_PIN, HIGH);             // Bật còi
  delay(onMs);
  digitalWrite(BUZZER_PIN, LOW);              // Tắt còi
  delay(offMs);
}

void setup() {
  Serial.begin(9600);
  Serial.println(F("===== TEST COI CHIP 5V ====="));
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
}

void loop() {
  Serial.println(F("Coi: 3 tieng bip ngan"));
  for (byte i = 0; i < 3; i++) beep(100, 150);
  delay(500);
  Serial.println(F("Coi: 1 tieng bip dai"));
  beep(800, 0);
  Serial.println(F("Coi: TAT - nghi 2 giay"));
  delay(2000);
}

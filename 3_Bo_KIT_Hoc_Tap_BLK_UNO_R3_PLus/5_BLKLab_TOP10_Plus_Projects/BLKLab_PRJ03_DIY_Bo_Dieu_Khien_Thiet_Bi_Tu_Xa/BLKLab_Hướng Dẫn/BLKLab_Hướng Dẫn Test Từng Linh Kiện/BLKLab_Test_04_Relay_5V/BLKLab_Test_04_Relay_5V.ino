/* =================================================================================================*
 *                                          BANLINHKIEN.COM                                         *
 *==================================================================================================*
 *        TEST LINH KIỆN: Module Relay 5V
 *        Thuộc dự án   : PRJ03 - DIY Bộ Điều Khiển Thiết Bị Từ Xa Bằng Remote Hồng Ngoại
 *        Sơ đồ đấu nối : xem file ảnh "BLKLab_Sơ Đồ Đấu Nối.jpg" trong cùng thư mục
 *
 * Đấu nối:
 * Nối Arduino UNO R3 với Module Relay Mini 1 Kênh 5V10A BLK
 *   D3 <-> IN  ;   5V <-> VCC  ;   GND <-> GND
 *
 * Thư viện cần cài: Không cần thư viện
 *
 * Các bước test:
 *   1. Đấu nối relay theo sơ đồ.
 *   2. Nạp code, mở Serial Monitor 9600 baud.
 *   3. Quan sát đèn trên module relay và lắng nghe tiếng "tạch".
 *
 * Kết quả mong đợi:
 *   - Cứ 2 giây relay đổi trạng thái: BẬT ↔ TẮT, kèm tiếng "tạch" và đèn báo trên module.
 *   - Đo thông mạch: khi BẬT, COM thông với NO; khi TẮT, COM thông với NC.
 *
 * Lưu ý:
 *   - Trong dự án, relay được kích ở mức HIGH (HIGH = BẬT, LOW = TẮT). Nếu relay hoạt động ngược, kiểm tra jumper chọn mức kích H/L trên module.
 *   - Không thử nghiệm với điện 220V khi chưa có người lớn / kỹ thuật viên hướng dẫn.
 */

#define RELAY_PIN 3                         // Chân IN của relay nối với D3
#define RELAY_ON  HIGH                      // Mức kích BẬT relay (theo code dự án)
#define RELAY_OFF LOW                      // Mức TẮT relay

void setup() {
  Serial.begin(9600);
  Serial.println(F("===== TEST MODULE RELAY ====="));
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, RELAY_OFF);         // Ban đầu tắt relay
}

void loop() {
  digitalWrite(RELAY_PIN, RELAY_ON);
  Serial.println(F("Relay: BAT (COM noi NO)"));
  delay(2000);

  digitalWrite(RELAY_PIN, RELAY_OFF);
  Serial.println(F("Relay: TAT (COM noi NC)"));
  delay(2000);
}

/* =================================================================================================*
 *                                          BANLINHKIEN.COM                                         *
 *==================================================================================================*
 *        TEST LINH KIỆN: Module Relay + Máy Bơm Mini
 *        Thuộc dự án   : PRJ02 - DIY Nhà Kính Trồng Rau Sạch Thông Minh
 *        Sơ đồ đấu nối : xem file ảnh "BLKLab_Sơ Đồ Đấu Nối.jpg" trong cùng thư mục
 *
 * Đấu nối:
 * Nối Arduino UNO R3 với Module Relay Mini 1 Kênh 5V10A BLK
 *   D8 <-> IN  ;   5V <-> VCC  ;   GND <-> GND
 * Nối Nguồn Ngoài 3.7 - 6VDC (cho máy bơm) với Module Relay Mini 1 Kênh 5V10A BLK
 *   + <-> COM
 * Nối Module Relay Mini 1 Kênh 5V10A BLK với Máy Bơm Mini MB370 3.7-6VDC
 *   NO <-> +
 * Nối Máy Bơm Mini MB370 3.7-6VDC với Nguồn Ngoài 3.7 - 6VDC (cho máy bơm)
 *   - <-> -
 *
 * Thư viện cần cài: Không cần thư viện
 *
 * Các bước test:
 *   1. Đấu nối relay theo sơ đồ. Máy bơm dùng nguồn ngoài riêng, nối qua tiếp điểm COM - NO của relay.
 *   2. Nạp code, mở Serial Monitor 9600 baud.
 *   3. Quan sát đèn trên module relay và lắng nghe tiếng "tạch". Có thể cho đầu hút máy bơm vào cốc nước.
 *
 * Kết quả mong đợi:
 *   - Cứ 2 giây relay đổi trạng thái: BẬT ↔ TẮT, kèm tiếng "tạch" và đèn báo trên module.
 *   - Khi relay BẬT máy bơm chạy (bơm nước), khi TẮT máy bơm dừng.
 *
 * Lưu ý:
 *   - Trong dự án, relay được kích ở mức LOW (LOW = BẬT, HIGH = TẮT). Nếu relay hoạt động ngược, kiểm tra jumper chọn mức kích H/L trên module.
 *   - Nguồn cấp cho máy bơm phải là nguồn ngoài, khác nguồn cấp Arduino để tránh sụt áp, reset mạch.
 */

#define RELAY_PIN 8                         // Chân IN của relay nối với D8
#define RELAY_ON  LOW                      // Mức kích BẬT relay (theo code dự án)
#define RELAY_OFF HIGH                      // Mức TẮT relay

void setup() {
  Serial.begin(9600);
  Serial.println(F("===== TEST MODULE RELAY + MAY BOM ====="));
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, RELAY_OFF);         // Ban đầu tắt relay
}

void loop() {
  digitalWrite(RELAY_PIN, RELAY_ON);
  Serial.println(F("Relay: BAT -> May bom CHAY"));
  delay(2000);

  digitalWrite(RELAY_PIN, RELAY_OFF);
  Serial.println(F("Relay: TAT -> May bom DUNG"));
  delay(2000);
}

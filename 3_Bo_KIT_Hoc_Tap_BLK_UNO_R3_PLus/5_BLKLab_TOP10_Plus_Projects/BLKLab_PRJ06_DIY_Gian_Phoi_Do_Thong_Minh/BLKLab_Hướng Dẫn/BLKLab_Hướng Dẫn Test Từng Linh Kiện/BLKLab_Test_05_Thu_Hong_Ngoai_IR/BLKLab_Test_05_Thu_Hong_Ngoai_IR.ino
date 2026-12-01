/* =================================================================================================*
 *                                          BANLINHKIEN.COM                                         *
 *==================================================================================================*
 *        TEST LINH KIỆN: Module Thu Hồng Ngoại + Remote
 *        Thuộc dự án   : PRJ06 - DIY Giàn Phơi Đồ Thông Minh
 *        Sơ đồ đấu nối : xem file ảnh "BLKLab_Sơ Đồ Đấu Nối.jpg" trong cùng thư mục
 *
 * Đấu nối:
 * Nối Arduino UNO R3 với Module Thu Hồng Ngoại 1838T MH-R38
 *   GND <-> - (GND)  ;   5V <-> + (5V)  ;   D9 <-> S
 *
 * Thư viện cần cài: IRremote (phiên bản 4.x - có sẵn trong thư mục BLKLab_Thu_Vien)
 *
 * Các bước test:
 *   1. Đấu nối module thu hồng ngoại theo sơ đồ (chân S - D9).
 *   2. Tháo miếng nhựa cách điện ở pin remote.
 *   3. Nạp code, mở Serial Monitor 9600 baud.
 *   4. Hướng remote vào mắt thu, nhấn lần lượt từng phím.
 *
 * Kết quả mong đợi:
 *   - Mỗi lần nhấn phím, Serial in ra mã phím dạng DEC và HEX, tên giao thức (thường là NEC).
 *   - Đèn LED trên Arduino (chân 13) nháy khi có tín hiệu.
 *   - Mã DEC in ra trùng với mã khai báo trong code dự án → remote hoạt động đúng.
 *
 * Lưu ý:
 *   - Không nhận tín hiệu: kiểm tra pin remote, chân S và thứ tự chân - / + của module.
 *   - Nếu remote của bạn có mã khác code dự án, dùng bài test này để lấy mã rồi sửa lại các #define trong code dự án.
 *   - Mã phím dùng trong dự án: Đẩy ra = 4127850240, Thu vào = 4161273600.
 */

#include <IRremote.hpp>                    // Thư viện IRremote phiên bản 4.x

#define IR_PIN 9                            // Chân S của module thu hồng ngoại nối với D9

void setup() {
  Serial.begin(9600);
  Serial.println(F("===== TEST MODULE THU HONG NGOAI + REMOTE ====="));
  IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK);   // Bật thu, LED chân 13 nháy khi có tín hiệu
  Serial.println(F("Hay nhan phim tren remote..."));
}

void loop() {
  if (IrReceiver.decode()) {
    uint32_t code = IrReceiver.decodedIRData.decodedRawData;
    if (code == 0) {
      Serial.println(F("(Tin hieu lap lai - dang giu phim)"));
    } else {
      Serial.print(F("Ma phim DEC: ")); Serial.print(code);
      Serial.print(F("UL   |   HEX: 0x")); Serial.print(code, HEX);
      Serial.print(F("   |   Giao thuc: ")); Serial.print(getProtocolString(IrReceiver.decodedIRData.protocol));
      Serial.print(F("   |   Command: 0x")); Serial.println(IrReceiver.decodedIRData.command, HEX);
    }
    IrReceiver.resume();                      // Sẵn sàng nhận tín hiệu tiếp theo
  }
}

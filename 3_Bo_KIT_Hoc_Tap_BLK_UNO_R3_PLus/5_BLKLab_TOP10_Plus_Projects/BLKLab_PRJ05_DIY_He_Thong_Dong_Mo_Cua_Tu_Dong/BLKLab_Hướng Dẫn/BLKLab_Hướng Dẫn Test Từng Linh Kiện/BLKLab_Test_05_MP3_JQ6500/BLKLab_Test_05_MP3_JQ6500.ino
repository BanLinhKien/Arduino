/* =================================================================================================*
 *                                          BANLINHKIEN.COM                                         *
 *==================================================================================================*
 *        TEST LINH KIỆN: Module Phát Nhạc MP3 JQ6500
 *        Thuộc dự án   : PRJ05 - DIY Hệ Thống Đóng / Mở Cửa Tự Động
 *        Sơ đồ đấu nối : xem file ảnh "BLKLab_Sơ Đồ Đấu Nối.jpg" trong cùng thư mục
 *
 * Đấu nối:
 * Nối Arduino UNO R3 với Module Phát Nhạc MP3 JQ6500
 *   D7 <-> RX  ;   D6 <-> TX  ;   GND <-> GND
 *   5V <-> VCC
 * Nối Module Phát Nhạc MP3 JQ6500 với Loa 8Ω 0.5W
 *   SPK- <-> -  ;   SPK+ <-> +
 *
 * Thư viện cần cài: SoftwareSerial (có sẵn trong Arduino IDE)
 *
 * Các bước test:
 *   1. Chép file nhạc vào thẻ nhớ, đặt tên 001.mp3, 002.mp3... rồi cắm thẻ vào module.
 *   2. Đấu nối theo sơ đồ: D6 - TX, D7 - RX của JQ6500, loa vào SPK+ / SPK-.
 *   3. Nạp code, mở Serial Monitor 9600 baud (chọn "Both NL & CR" hoặc "Newline").
 *   4. Gõ lệnh: 1-9 phát bài tương ứng, + / - chỉnh âm lượng, s dừng, n bài tiếp.
 *
 * Kết quả mong đợi:
 *   - Sau khi khởi động, loa tự phát bài 001.mp3.
 *   - Gõ số 2 → phát bài 002.mp3; gõ + / - âm lượng to / nhỏ dần; gõ s → dừng phát.
 *
 * Lưu ý:
 *   - Không có tiếng: kiểm tra thẻ nhớ (định dạng FAT32), tên file, dây loa; đảo thử dây TX/RX.
 *   - Nên mắc thêm trở 1kΩ nối tiếp trên dây D7 → RX để bảo vệ module.
 */

#include <SoftwareSerial.h>                // Thư viện Serial mềm

#define MP3_RX_PIN 6                          // D6 (Arduino nhận) nối với TX của JQ6500
#define MP3_TX_PIN 7                          // D7 (Arduino gửi)  nối với RX của JQ6500

SoftwareSerial mp3Serial(MP3_RX_PIN, MP3_TX_PIN);
byte volume = 20;                             // Âm lượng 0 - 30

// Gửi lệnh tới JQ6500 (cùng định dạng khung lệnh với code dự án)
void sendJQ6500Command(byte command, byte param1, byte param2) {
  byte frame[8] = {0x7E, 0xFF, 0x06, command, 0x00, param1, param2, 0xEF};
  for (int i = 0; i < 8; i++) mp3Serial.write(frame[i]);
}

void setup() {
  Serial.begin(9600);
  mp3Serial.begin(9600);
  Serial.println(F("===== TEST MODULE MP3 JQ6500 ====="));
  delay(500);                                 // Chờ module khởi động
  sendJQ6500Command(0x09, 0x00, 0x02);        // Chọn nguồn phát: thẻ TF
  delay(200);
  sendJQ6500Command(0x06, 0x00, volume);      // Đặt âm lượng
  delay(200);
  sendJQ6500Command(0x03, 0x00, 0x01);        // Phát bài 001.mp3
  Serial.println(F("Dang phat bai 001.mp3"));
  Serial.println(F("Lenh: 1-9 = phat bai | + / - = am luong | s = dung | n = bai tiep"));
}

void loop() {
  if (Serial.available()) {
    char c = Serial.read();
    if (c >= '1' && c <= '9') {
      sendJQ6500Command(0x03, 0x00, c - '0');
      Serial.print(F("Phat bai so ")); Serial.println(c);
    } else if (c == '+' && volume < 30) {
      volume++; sendJQ6500Command(0x06, 0x00, volume);
      Serial.print(F("Am luong: ")); Serial.println(volume);
    } else if (c == '-' && volume > 0) {
      volume--; sendJQ6500Command(0x06, 0x00, volume);
      Serial.print(F("Am luong: ")); Serial.println(volume);
    } else if (c == 's' || c == 'S') {
      sendJQ6500Command(0x0D, 0x00, 0x00);    // Dừng (lệnh giống code dự án)
      Serial.println(F("Dung phat"));
    } else if (c == 'n' || c == 'N') {
      sendJQ6500Command(0x01, 0x00, 0x00);    // Bài tiếp theo
      Serial.println(F("Bai tiep theo"));
    }
  }
}

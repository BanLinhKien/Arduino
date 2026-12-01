/* =================================================================================================*
 *                                          BANLINHKIEN.COM                                         *
 *==================================================================================================*
 *        TEST LINH KIỆN: Module RFID RC522
 *        Thuộc dự án   : PRJ09 - DIY Bãi Đỗ Xe Thông Minh
 *        Sơ đồ đấu nối : xem file ảnh "BLKLab_Sơ Đồ Đấu Nối.jpg" trong cùng thư mục
 *
 * Đấu nối:
 * Nối Arduino UNO R3 với Module RFID RC522
 *   D10 <-> SDA  ;   D13 <-> SCK  ;   D11 <-> MOSI
 *   D12 <-> MISO  ;   GND <-> GND  ;   D9 <-> RST
 *   3.3V <-> 3.3V
 *
 * Thư viện cần cài: MFRC522, SPI (có sẵn)
 *
 * Các bước test:
 *   1. Đấu nối module RC522 theo sơ đồ. LƯU Ý: VCC của module nối 3.3V, KHÔNG nối 5V.
 *   2. Nạp code, mở Serial Monitor 9600 baud.
 *   3. Đưa lần lượt từng thẻ / móc khóa RFID sát vào mặt module.
 *
 * Kết quả mong đợi:
 *   - Khởi động: Serial in phiên bản chip "Firmware Version: 0x91 hoặc 0x92" (0x00 / 0xFF là lỗi kết nối).
 *   - Mỗi lần quẹt thẻ: Serial in UID của thẻ và mã dạng 0x........ (dùng để khai báo MASTER_UID trong code dự án).
 *
 * Lưu ý:
 *   - Báo Firmware 0x00 hoặc 0xFF: kiểm tra lại 4 dây SPI (D10, D11, D12, D13) và chân RST.
 *   - Muốn đổi thẻ Admin trong dự án: quẹt thẻ, copy mã "Ma UID 32-bit" vào dòng #define MASTER_UID.
 */

#include <SPI.h>                           // Thư viện giao tiếp SPI
#include <MFRC522.h>                          // Thư viện module RFID RC522

#define PIN_RFID_SS  10                       // Chân SDA (SS) nối với D10
#define PIN_RFID_RST 9                        // Chân RST nối với D9

MFRC522 mfrc522(PIN_RFID_SS, PIN_RFID_RST);

void setup() {
  Serial.begin(9600);
  SPI.begin();
  mfrc522.PCD_Init();
  delay(50);
  Serial.println(F("===== TEST MODULE RFID RC522 ====="));
  mfrc522.PCD_DumpVersionToSerial();          // In phiên bản chip (0x91/0x92 là OK)
  Serial.println(F("Hay dua the RFID lai gan module..."));
}

void loop() {
  if (!mfrc522.PICC_IsNewCardPresent()) return;   // Chưa có thẻ mới
  if (!mfrc522.PICC_ReadCardSerial()) return;     // Không đọc được UID

  Serial.print(F("UID the: "));
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    if (mfrc522.uid.uidByte[i] < 0x10) Serial.print('0');
    Serial.print(mfrc522.uid.uidByte[i], HEX);
    Serial.print(' ');
  }
  // Ghép 4 byte đầu thành mã 32-bit (cùng cách tính với code dự án)
  uint32_t uid = 0;
  for (byte i = 0; i < 4; i++) uid = (uid << 8) | mfrc522.uid.uidByte[i];
  Serial.print(F("  |  Ma UID 32-bit: 0x"));
  char buf[9]; sprintf(buf, "%08lX", (unsigned long)uid);
  Serial.print(buf);
  Serial.print(F("  |  Loai the: "));
  Serial.println(mfrc522.PICC_GetTypeName(mfrc522.PICC_GetType(mfrc522.uid.sak)));

  mfrc522.PICC_HaltA();                       // Dừng thẻ hiện tại
  delay(1000);
}

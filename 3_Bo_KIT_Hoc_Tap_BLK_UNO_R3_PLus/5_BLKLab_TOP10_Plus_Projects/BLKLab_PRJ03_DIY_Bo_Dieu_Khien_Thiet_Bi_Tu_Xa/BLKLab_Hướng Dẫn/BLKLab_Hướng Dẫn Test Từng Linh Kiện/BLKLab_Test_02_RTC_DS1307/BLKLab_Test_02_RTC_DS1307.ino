/* =================================================================================================*
 *                                          BANLINHKIEN.COM                                         *
 *==================================================================================================*
 *        TEST LINH KIỆN: Module Thời Gian Thực DS1307
 *        Thuộc dự án   : PRJ03 - DIY Bộ Điều Khiển Thiết Bị Từ Xa Bằng Remote Hồng Ngoại
 *        Sơ đồ đấu nối : xem file ảnh "BLKLab_Sơ Đồ Đấu Nối.jpg" trong cùng thư mục
 *
 * Đấu nối:
 * Nối Arduino UNO R3 với Module DS1307 + AT24C32
 *   A5 <-> SCL  ;   A4 <-> SDA  ;   5V <-> VCC
 *   GND <-> GND
 *
 * Thư viện cần cài: RTClib, Wire (có sẵn)
 *
 * Các bước test:
 *   1. Lắp pin CR2032 vào module, đấu nối theo sơ đồ.
 *   2. Nạp code, mở Serial Monitor 9600 baud.
 *   3. Quan sát ngày giờ in ra mỗi giây.
 *   4. Gõ chữ S rồi Enter để đặt lại giờ theo thời điểm biên dịch code.
 *   5. Rút cáp USB 10 giây rồi cắm lại, kiểm tra giờ vẫn chạy đúng.
 *
 * Kết quả mong đợi:
 *   - Serial báo tìm thấy thiết bị I2C tại 0x68 (DS1307) và 0x50 (EEPROM AT24C32).
 *   - Giây tăng đều 1 đơn vị mỗi lần in.
 *   - Sau khi mất điện rồi cấp lại, thời gian vẫn tiếp tục đúng (nhờ pin CR2032).
 *
 * Lưu ý:
 *   - Nếu giờ luôn đứng yên hoặc 00:00:00: kiểm tra pin CR2032, gõ S để khởi động lại đồng hồ.
 *   - Code dùng RTC_DS1307 nhưng vẫn đọc được module DS3231 (cùng địa chỉ 0x68).
 */

#include <Wire.h>                         // Thư viện giao tiếp I2C
#include <RTClib.h>                           // Thư viện đồng hồ thời gian thực

RTC_DS1307 rtc;                               // Đối tượng RTC DS1307
const char* thu[7] = {"Chu Nhat", "Thu Hai", "Thu Ba", "Thu Tu", "Thu Nam", "Thu Sau", "Thu Bay"};

// Hàm quét bus I2C: in ra địa chỉ các thiết bị I2C đang kết nối
void scanI2C() {
  Serial.println(F("Dang quet bus I2C..."));
  byte count = 0;
  for (byte addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) {
      Serial.print(F("  -> Tim thay thiet bi tai dia chi 0x"));
      if (addr < 16) Serial.print('0');
      Serial.println(addr, HEX);
      count++;
    }
  }
  if (count == 0) Serial.println(F("  -> KHONG tim thay thiet bi I2C nao! Kiem tra lai day SDA, SCL, VCC, GND."));
}

void print2(int v) {                          // In số có 2 chữ số (thêm số 0 phía trước)
  if (v < 10) Serial.print('0');
  Serial.print(v);
}

void setup() {
  Serial.begin(9600);
  Wire.begin();
  Serial.println(F("===== TEST MODULE RTC DS1307 ====="));
  scanI2C();

  if (!rtc.begin()) {
    Serial.println(F("LOI: Khong tim thay module RTC! Kiem tra lai day noi."));
    while (1);
  }
  if (!rtc.isrunning()) {
    Serial.println(F("RTC chua chay -> Tu dong dat gio theo thoi diem bien dich code."));
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }
  Serial.println(F("Go 'S' roi Enter de dat lai gio theo thoi diem bien dich code."));
}

void loop() {
  // Nhận lệnh 'S' từ Serial để đặt lại giờ
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'S' || c == 's') {
      rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
      Serial.println(F(">> Da dat lai gio!"));
    }
  }

  static unsigned long lastTime = 0;
  if (millis() - lastTime >= 1000) {
    lastTime = millis();
    DateTime now = rtc.now();
    Serial.print(thu[now.dayOfTheWeek()]); Serial.print(", ");
    print2(now.day()); Serial.print('/'); print2(now.month()); Serial.print('/'); Serial.print(now.year());
    Serial.print("  ");
    print2(now.hour()); Serial.print(':'); print2(now.minute()); Serial.print(':'); print2(now.second());
    Serial.println();
  }
}

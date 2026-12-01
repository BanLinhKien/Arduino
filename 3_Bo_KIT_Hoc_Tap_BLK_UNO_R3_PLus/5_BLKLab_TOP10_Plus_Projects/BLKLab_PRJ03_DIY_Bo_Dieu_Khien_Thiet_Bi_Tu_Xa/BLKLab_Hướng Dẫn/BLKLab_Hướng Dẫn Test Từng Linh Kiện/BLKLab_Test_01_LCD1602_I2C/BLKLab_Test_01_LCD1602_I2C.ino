/* =================================================================================================*
 *                                          BANLINHKIEN.COM                                         *
 *==================================================================================================*
 *        TEST LINH KIỆN: LCD1602 I2C
 *        Thuộc dự án   : PRJ03 - DIY Bộ Điều Khiển Thiết Bị Từ Xa Bằng Remote Hồng Ngoại
 *        Sơ đồ đấu nối : xem file ảnh "BLKLab_Sơ Đồ Đấu Nối.jpg" trong cùng thư mục
 *
 * Đấu nối:
 * Nối Arduino UNO R3 với LCD1602 Xanh Lá 5V + Module Chuyển Đổi I2C
 *   GND <-> GND  ;   5V <-> VCC  ;   A4 <-> SDA
 *   A5 <-> SCL
 *
 * Thư viện cần cài: LiquidCrystal_I2C, Wire (có sẵn)
 *
 * Các bước test:
 *   1. Đấu nối LCD theo sơ đồ (A4 - SDA, A5 - SCL).
 *   2. Nạp code, mở Serial Monitor tốc độ 9600 baud.
 *   3. Xem địa chỉ I2C in ra trên Serial Monitor.
 *   4. Quan sát màn hình LCD.
 *
 * Kết quả mong đợi:
 *   - Serial Monitor báo tìm thấy thiết bị tại địa chỉ 0x27 (hoặc 0x3F).
 *   - LCD sáng đèn nền, toàn bộ 32 ô sáng đen trong 2 giây (kiểm tra điểm chết).
 *   - Dòng 1 hiện "BANLINHKIEN.COM", dòng 2 hiện "Test LCD OK!" rồi đếm số giây.
 *
 * Lưu ý:
 *   - Đèn nền sáng nhưng không thấy chữ: vặn biến trở xanh phía sau module I2C để chỉnh độ tương phản.
 *   - Nếu địa chỉ in ra khác 0x27 (ví dụ 0x3F): sửa dòng #define LCD_ADDR trong code rồi nạp lại.
 */

#include <Wire.h>                         // Thư viện giao tiếp I2C
#include <LiquidCrystal_I2C.h>                // Thư viện LCD giao tiếp I2C

#define LCD_ADDR 0x27                         // Địa chỉ I2C của LCD (thường là 0x27 hoặc 0x3F)

LiquidCrystal_I2C lcd(LCD_ADDR, 16, 2);       // LCD 16 cột, 2 hàng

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

void setup() {
  Serial.begin(9600);
  Wire.begin();
  Serial.println(F("===== TEST LCD1602 I2C ====="));
  scanI2C();                                  // Quét và in địa chỉ I2C tìm được

  lcd.init();                                 // Khởi tạo LCD
  lcd.backlight();                            // Bật đèn nền

  // Bước 1: Hiện kín 32 ô để kiểm tra điểm chết trên màn hình
  for (byte row = 0; row < 2; row++) {
    lcd.setCursor(0, row);
    for (byte col = 0; col < 16; col++) lcd.write(255);
  }
  Serial.println(F("Buoc 1: Toan bo 32 o dang sang den (kiem tra diem chet)"));
  delay(2000);

  // Bước 2: Hiện chữ
  lcd.clear();
  lcd.setCursor(0, 0); lcd.print("BANLINHKIEN.COM");
  lcd.setCursor(0, 1); lcd.print("Test LCD OK!");
  Serial.println(F("Buoc 2: LCD hien 'BANLINHKIEN.COM' va 'Test LCD OK!'"));
  delay(2000);
}

void loop() {
  // Bước 3: Dòng 2 đếm số giây để kiểm tra LCD cập nhật liên tục
  static unsigned long lastTime = 0;
  if (millis() - lastTime >= 1000) {
    lastTime = millis();
    lcd.setCursor(0, 1);
    lcd.print("Thoi gian: ");
    lcd.print(millis() / 1000);
    lcd.print("s   ");
  }
}

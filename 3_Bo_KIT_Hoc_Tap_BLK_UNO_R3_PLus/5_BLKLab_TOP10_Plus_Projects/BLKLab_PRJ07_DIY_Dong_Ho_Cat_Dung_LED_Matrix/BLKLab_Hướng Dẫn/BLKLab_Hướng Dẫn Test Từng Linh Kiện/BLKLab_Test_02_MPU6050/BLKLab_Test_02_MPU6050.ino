/* =================================================================================================*
 *                                          BANLINHKIEN.COM                                         *
 *==================================================================================================*
 *        TEST LINH KIỆN: Cảm Biến Góc Gia Tốc MPU6050
 *        Thuộc dự án   : PRJ07 - DIY Đồng Hồ Cát Dùng LED Matrix
 *        Sơ đồ đấu nối : xem file ảnh "BLKLab_Sơ Đồ Đấu Nối.jpg" trong cùng thư mục
 *
 * Đấu nối:
 * Nối Arduino UNO R3 với Module Cảm Biến Góc Gia Tốc MPU6050 GY-521
 *   5V <-> VCC  ;   GND <-> GND  ;   A5 <-> SCL
 *   A4 <-> SDA
 *
 * Thư viện cần cài: MPU6050_tockn, Wire (có sẵn)
 *
 * Các bước test:
 *   1. Đấu nối MPU6050 theo sơ đồ (SDA - A4, SCL - A5).
 *   2. Đặt cảm biến nằm yên trên mặt bàn phẳng.
 *   3. Nạp code, mở Serial Monitor 9600 baud, chờ hiệu chỉnh (khoảng 3 giây, KHÔNG di chuyển cảm biến).
 *   4. Nghiêng cảm biến sang trái/phải, trước/sau.
 *
 * Kết quả mong đợi:
 *   - Serial báo tìm thấy thiết bị I2C tại 0x68.
 *   - Nằm yên: góc X, Y gần 0° và đứng yên.
 *   - Nghiêng trái/phải: góc Y thay đổi; nghiêng trước/sau: góc X thay đổi (tới khoảng ±90°).
 *   - Có thể mở Serial Plotter để xem đồ thị.
 *
 * Lưu ý:
 *   - Không tìm thấy 0x68: kiểm tra dây SDA/SCL, chân AD0 để trống (hoặc nối GND).
 *   - Góc Z sẽ trôi dần theo thời gian - đây là đặc tính bình thường của con quay hồi chuyển.
 */

#include <Wire.h>                         // Thư viện giao tiếp I2C
#include <MPU6050_tockn.h>                    // Thư viện cảm biến MPU6050

MPU6050 mpu6050(Wire);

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
  Serial.println(F("===== TEST CAM BIEN MPU6050 ====="));
  scanI2C();
  mpu6050.begin();
  Serial.println(F("Dang hieu chinh con quay, GIU YEN cam bien..."));
  mpu6050.calcGyroOffsets(true);              // Hiệu chỉnh offset (giữ yên cảm biến)
  Serial.println(F("Xong! Hay nghieng cam bien de quan sat."));
}

void loop() {
  mpu6050.update();
  static unsigned long lastTime = 0;
  if (millis() - lastTime >= 200) {
    lastTime = millis();
    Serial.print(F("GocX:")); Serial.print(mpu6050.getAngleX(), 1);
    Serial.print(F("\tGocY:")); Serial.print(mpu6050.getAngleY(), 1);
    Serial.print(F("\tGocZ:")); Serial.print(mpu6050.getAngleZ(), 1);
    Serial.print(F("\tAccX:")); Serial.print(mpu6050.getAccX(), 2);
    Serial.print(F("\tAccY:")); Serial.print(mpu6050.getAccY(), 2);
    Serial.print(F("\tAccZ:")); Serial.println(mpu6050.getAccZ(), 2);
  }
}

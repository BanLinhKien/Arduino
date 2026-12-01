/* =================================================================================================*
 *                                          BANLINHKIEN.COM                                         *
 *==================================================================================================*
 *        TEST LINH KIỆN: Động Cơ Bước 28BYJ-48 + Module L298
 *        Thuộc dự án   : PRJ06 - DIY Giàn Phơi Đồ Thông Minh
 *        Sơ đồ đấu nối : xem file ảnh "BLKLab_Sơ Đồ Đấu Nối.jpg" trong cùng thư mục
 *
 * Đấu nối:
 * Nối Arduino UNO R3 với Module Điều Khiển Động Cơ L298 V3 5-35VDC 2A
 *   D5 <-> IN1  ;   D4 <-> IN2  ;   D3 <-> IN3
 *   D2 <-> IN4  ;   5V <-> +5V  ;   GND <-> GND
 * Nối Module Điều Khiển Động Cơ L298 V3 5-35VDC 2A với Động Cơ Bước 5V STEP MOTOR 28BYJ-48 5VDC
 *   OUT1 <-> Xanh  ;   OUT2 <-> Hồng  ;   OUT3 <-> Vàng
 *   OUT4 <-> Cam
 *
 * Thư viện cần cài: Stepper (có sẵn trong Arduino IDE)
 *
 * Các bước test:
 *   1. Đấu nối module L298 với Arduino và động cơ theo sơ đồ (dây Đỏ chung của động cơ để trống).
 *   2. Kiểm tra 2 jumper ENA, ENB trên module L298 đang được cắm.
 *   3. Nạp code, mở Serial Monitor 9600 baud.
 *   4. Quan sát trục động cơ (dán 1 mẩu băng dính lên trục để dễ nhìn).
 *
 * Kết quả mong đợi:
 *   - Động cơ quay 1 vòng theo chiều thuận, dừng 1 giây, rồi quay 1 vòng theo chiều ngược.
 *   - Động cơ quay êm, đều, không chỉ rung tại chỗ.
 *   - Đèn báo IN1 - IN4 trên module nháy theo nhịp bước.
 *
 * Lưu ý:
 *   - Động cơ chỉ rung mà không quay: kiểm tra thứ tự 4 dây OUT1 - OUT4 (đổi chỗ 2 dây Hồng và Vàng).
 *   - Động cơ và module L298 sẽ hơi ấm khi chạy lâu - đây là bình thường.
 */

#include <Stepper.h>                       // Thư viện động cơ bước

const int STEPS_PER_REV = 2048;               // Số bước / 1 vòng của 28BYJ-48
// Chân nối module L298: D5 - IN1, D4 - IN2, D3 - IN3, D2 - IN4 (thứ tự khai báo giống code dự án)
Stepper myStepper(STEPS_PER_REV, 5, 3, 4, 2);

void releaseMotor() {                         // Ngắt điện cuộn dây để động cơ không bị nóng
  digitalWrite(5, LOW); digitalWrite(4, LOW); digitalWrite(3, LOW); digitalWrite(2, LOW);
}

void setup() {
  Serial.begin(9600);
  Serial.println(F("===== TEST DONG CO BUOC 28BYJ-48 + L298 ====="));
  myStepper.setSpeed(12);                     // Tốc độ 12 vòng/phút
}

void loop() {
  Serial.println(F("Quay THUAN 1 vong..."));
  myStepper.step(STEPS_PER_REV);
  releaseMotor();
  delay(1000);

  Serial.println(F("Quay NGUOC 1 vong..."));
  myStepper.step(-STEPS_PER_REV);
  releaseMotor();
  delay(1000);
}

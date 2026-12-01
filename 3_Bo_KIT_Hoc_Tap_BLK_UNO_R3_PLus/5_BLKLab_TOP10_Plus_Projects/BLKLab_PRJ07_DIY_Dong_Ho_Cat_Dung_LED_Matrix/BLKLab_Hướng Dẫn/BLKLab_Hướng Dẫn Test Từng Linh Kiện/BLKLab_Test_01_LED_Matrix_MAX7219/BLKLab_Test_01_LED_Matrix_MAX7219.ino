/* =================================================================================================*
 *                                          BANLINHKIEN.COM                                         *
 *==================================================================================================*
 *        TEST LINH KIỆN: 2 Module LED Matrix 8x8 MAX7219
 *        Thuộc dự án   : PRJ07 - DIY Đồng Hồ Cát Dùng LED Matrix
 *        Sơ đồ đấu nối : xem file ảnh "BLKLab_Sơ Đồ Đấu Nối.jpg" trong cùng thư mục
 *
 * Đấu nối:
 * Nối Arduino UNO R3 với Module LED Matrix 8x8 MAX7219 (1)
 *   5V <-> VCC  ;   GND <-> GND  ;   D6 <-> DIN
 *   D5 <-> CS  ;   D4 <-> CLK
 * Nối Module LED Matrix 8x8 MAX7219 với Module LED Matrix 8x8 MAX7219 (2)
 *   VCC <-> VCC  ;   GND <-> GND  ;   DOUT <-> DIN
 *   CS <-> CS  ;   CLK <-> CLK
 *
 * Thư viện cần cài: LedControl (file LedControl.h / LedControl.cpp đã kèm sẵn trong thư mục code test)
 *
 * Các bước test:
 *   1. Đấu nối Arduino với Matrix (1) ở phía chân vào (DIN), nối tiếp chân ra (DOUT) của Matrix (1) sang chân vào của Matrix (2).
 *   2. Nạp code (giữ nguyên 2 file LedControl.h / .cpp cùng thư mục), mở Serial Monitor 9600 baud.
 *   3. Quan sát 2 ma trận LED.
 *
 * Kết quả mong đợi:
 *   - Matrix (1) sáng toàn bộ 64 LED, sau đó Matrix (2) sáng toàn bộ 64 LED.
 *   - Một chấm sáng chạy lần lượt qua tất cả 64 LED của từng matrix (phát hiện LED chết).
 *   - Cả 2 matrix hiện hình mặt cười, rồi lặp lại.
 *
 * Lưu ý:
 *   - Chỉ Matrix (1) sáng: kiểm tra dây nối DOUT → DIN và CS, CLK giữa 2 module.
 *   - Không matrix nào sáng: kiểm tra DIN - D6, CS - D5, CLK - D4 và nguồn 5V.
 *   - Code dự án còn khai báo Encoder (D2, D3, D7) và còi (A0) nhưng không có trong sơ đồ đấu nối nên không cần test.
 */

#include "LedControl.h"                    // Thư viện LedControl (file kèm theo trong thư mục)

#define PIN_DATAIN 6                          // DIN nối với D6
#define PIN_CLK    4                          // CLK nối với D4
#define PIN_LOAD   5                          // CS  nối với D5
#define NUM_MATRIX 2                          // 2 module ghép nối tiếp

LedControl lc = LedControl(PIN_DATAIN, PIN_CLK, PIN_LOAD, NUM_MATRIX);

const byte smile[8] = {B00111100, B01000010, B10100101, B10000001, B10100101, B10011001, B01000010, B00111100};

void fillMatrix(byte m, byte value) {         // Bật/tắt toàn bộ 1 matrix
  for (byte r = 0; r < 8; r++) lc.setRow(m, r, value);
}

void setup() {
  Serial.begin(9600);
  Serial.println(F("===== TEST 2 MODULE LED MATRIX MAX7219 ====="));
  for (byte m = 0; m < NUM_MATRIX; m++) {
    lc.shutdown(m, false);                    // Đánh thức MAX7219
    lc.setIntensity(m, 2);                    // Độ sáng (0 - 15)
    lc.clearDisplay(m);
  }
}

void loop() {
  // Bước 1: Sáng toàn bộ từng matrix
  for (byte m = 0; m < NUM_MATRIX; m++) {
    Serial.print(F("Matrix ")); Serial.print(m + 1); Serial.println(F(": sang toan bo 64 LED"));
    fillMatrix(m, 0xFF); delay(1500);
    fillMatrix(m, 0x00);
  }
  // Bước 2: Chấm sáng chạy qua từng LED
  for (byte m = 0; m < NUM_MATRIX; m++) {
    Serial.print(F("Matrix ")); Serial.print(m + 1); Serial.println(F(": cham sang chay qua tung LED"));
    for (byte r = 0; r < 8; r++) for (byte c = 0; c < 8; c++) {
      lc.setLed(m, r, c, true); delay(25);
      lc.setLed(m, r, c, false);
    }
  }
  // Bước 3: Hình mặt cười trên cả 2 matrix
  Serial.println(F("Ca 2 matrix: hien mat cuoi"));
  for (byte m = 0; m < NUM_MATRIX; m++) for (byte r = 0; r < 8; r++) lc.setRow(m, r, smile[r]);
  delay(2000);
  for (byte m = 0; m < NUM_MATRIX; m++) lc.clearDisplay(m);
  delay(500);
}

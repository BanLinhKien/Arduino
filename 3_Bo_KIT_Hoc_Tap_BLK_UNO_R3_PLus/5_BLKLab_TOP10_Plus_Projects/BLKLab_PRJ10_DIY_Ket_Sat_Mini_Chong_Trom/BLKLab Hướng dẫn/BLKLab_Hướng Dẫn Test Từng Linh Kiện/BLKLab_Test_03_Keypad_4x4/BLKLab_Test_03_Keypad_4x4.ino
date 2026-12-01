/* =================================================================================================*
 *                                          BANLINHKIEN.COM                                         *
 *==================================================================================================*
 *        TEST LINH KIỆN: Bàn Phím Ma Trận Keypad 4x4
 *        Thuộc dự án   : PRJ10 - DIY Két Sắt Mini Chống Trộm
 *        Sơ đồ đấu nối : xem file ảnh "BLKLab_Sơ Đồ Đấu Nối.jpg" trong cùng thư mục
 *
 * Đấu nối:
 * Nối Arduino UNO R3 với Keypad 4x4 SMD
 *   D9 <-> R1  ;   D8 <-> R2  ;   D7 <-> R3
 *   D6 <-> R4  ;   D5 <-> C1  ;   D4 <-> C2
 *   D3 <-> C3  ;   D2 <-> C4
 *
 * Thư viện cần cài: Keypad
 *
 * Các bước test:
 *   1. Đấu nối 8 chân keypad theo sơ đồ: D9 - R1, D8 - R2, D7 - R3, D6 - R4, D5 - C1, D4 - C2, D3 - C3, D2 - C4.
 *   2. Nạp code, mở Serial Monitor 9600 baud.
 *   3. Nhấn lần lượt tất cả 16 phím từ 1 đến D.
 *
 * Kết quả mong đợi:
 *   - Mỗi lần nhấn, Serial in ra đúng ký tự của phím vừa nhấn.
 *   - Khi đã nhấn đủ 16 phím, Serial báo "DA TEST DU 16 PHIM".
 *
 * Lưu ý:
 *   - Nếu nhấn 1 mà hiện * (lộn hàng) hoặc nhấn 1 mà hiện A (lộn cột): kiểm tra lại thứ tự dây hàng R1-R4 / cột C1-C4.
 *   - Một hàng / một cột phím không phản hồi: kiểm tra dây của hàng / cột đó.
 */

#include <Keypad.h>                        // Thư viện bàn phím ma trận

const byte ROWS = 4;                          // 4 hàng
const byte COLS = 4;                          // 4 cột
char hexaKeys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};
byte rowPins[ROWS] = {9, 8, 7, 6};            // Chân hàng (giống code dự án)
byte colPins[COLS] = {5, 4, 3, 2};            // Chân cột (giống code dự án)
Keypad customKeypad = Keypad(makeKeymap(hexaKeys), rowPins, colPins, ROWS, COLS);

const char allKeys[] = "123A456B789C*0#D";
bool tested[16];
byte testedCount = 0;

void setup() {
  Serial.begin(9600);
  Serial.println(F("===== TEST KEYPAD 4x4 ====="));
  Serial.println(F("Hay nhan lan luot 16 phim..."));
}

void loop() {
  char key = customKeypad.getKey();
  if (key) {
    Serial.print(F("Phim vua nhan: ")); Serial.print(key);
    for (byte i = 0; i < 16; i++) {
      if (allKeys[i] == key && !tested[i]) { tested[i] = true; testedCount++; }
    }
    Serial.print(F("   (da test ")); Serial.print(testedCount); Serial.println(F("/16 phim)"));
    if (testedCount == 16) {
      Serial.println(F(">>> DA TEST DU 16 PHIM - KEYPAD HOAT DONG TOT! <<<"));
      testedCount = 0;
      for (byte i = 0; i < 16; i++) tested[i] = false;
    }
  }
}

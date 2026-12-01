/* =================================================================================================*
 *                                          BANLINHKIEN.COM                                         *
 *==================================================================================================*
 *        TEST LINH KIỆN: 4 Nút Nhấn
 *        Thuộc dự án   : PRJ02 - DIY Nhà Kính Trồng Rau Sạch Thông Minh
 *        Sơ đồ đấu nối : xem file ảnh "BLKLab_Sơ Đồ Đấu Nối.jpg" trong cùng thư mục
 *
 * Đấu nối:
 * Nối Arduino UNO R3 với Nút Nhấn 4 Chân 12x12x7.3MM (MENU)
 *   D5 <-> Chân 1  ;   GND <-> Chân 2
 * Nối Arduino UNO R3 với Nút Nhấn 4 Chân 12x12x7.3MM (OK)
 *   D4 <-> Chân 1  ;   GND <-> Chân 2
 * Nối Arduino UNO R3 với Nút Nhấn 4 Chân 12x12x7.3MM (UP)
 *   D3 <-> Chân 1  ;   GND <-> Chân 2
 * Nối Arduino UNO R3 với Nút Nhấn 4 Chân 12x12x7.3MM (DOWN)
 *   D2 <-> Chân 1  ;   GND <-> Chân 2
 *
 * Thư viện cần cài: Không cần thư viện
 *
 * Các bước test:
 *   1. Đấu nối nút nhấn: 1 chân vào chân Arduino, chân chéo đối diện vào GND (dùng điện trở kéo lên bên trong).
 *   2. Nạp code, mở Serial Monitor 9600 baud.
 *   3. Lần lượt nhấn và nhả từng nút.
 *
 * Kết quả mong đợi:
 *   - Mỗi lần nhấn, Serial Monitor in "NHAN" kèm tên nút và số lần nhấn; khi nhả in "NHA".
 *   - Mỗi lần nhấn chỉ đếm tăng 1 (đã có chống dội phím).
 *
 * Lưu ý:
 *   - Nút luôn báo NHAN dù không bấm: 2 chân đang nối vào cùng 1 cặp chân thông nhau của nút, hãy xoay nút 90°.
 */

// Danh sách nút nhấn cần test (1 chân nối chân Arduino, chân còn lại nối GND)
const byte BTN_COUNT = 4;
const byte btnPins[BTN_COUNT]    = {5, 4, 3, 2};
const char* btnNames[BTN_COUNT]  = {"MENU (D5)", "OK (D4)", "UP (D3)", "DOWN (D2)"};

byte lastState[BTN_COUNT];                    // Trạng thái ổn định trước đó
byte lastReading[BTN_COUNT];                  // Giá trị đọc lần trước
unsigned long lastChange[BTN_COUNT];          // Thời điểm thay đổi gần nhất (chống dội)
unsigned int pressCount[BTN_COUNT];           // Số lần nhấn

void setup() {
  Serial.begin(9600);
  Serial.println(F("===== TEST NUT NHAN ====="));
  for (byte i = 0; i < BTN_COUNT; i++) {
    pinMode(btnPins[i], INPUT_PULLUP);        // Dùng điện trở kéo lên bên trong
    lastState[i] = lastReading[i] = HIGH;
    lastChange[i] = 0; pressCount[i] = 0;
  }
  Serial.println(F("Hay nhan thu tung nut..."));
}

void loop() {
  for (byte i = 0; i < BTN_COUNT; i++) {
    byte reading = digitalRead(btnPins[i]);
    if (reading != lastReading[i]) { lastChange[i] = millis(); lastReading[i] = reading; }
    if (millis() - lastChange[i] > 30 && reading != lastState[i]) {   // Chống dội 30ms
      lastState[i] = reading;
      Serial.print(F("Nut ")); Serial.print(btnNames[i]);
      if (reading == LOW) {                   // LOW = đang nhấn
        pressCount[i]++;
        Serial.print(F(": NHAN  -> so lan nhan = ")); Serial.println(pressCount[i]);
      } else {
        Serial.println(F(": NHA"));
      }
    }
  }
}

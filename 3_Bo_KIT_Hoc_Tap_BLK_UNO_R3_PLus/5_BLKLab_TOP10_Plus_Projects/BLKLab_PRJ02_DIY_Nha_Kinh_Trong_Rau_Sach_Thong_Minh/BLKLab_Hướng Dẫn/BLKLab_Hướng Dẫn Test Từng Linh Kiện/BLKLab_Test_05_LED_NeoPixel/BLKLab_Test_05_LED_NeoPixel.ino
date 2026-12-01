/* =================================================================================================*
 *                                          BANLINHKIEN.COM                                         *
 *==================================================================================================*
 *        TEST LINH KIỆN: LED NeoPixel 12 LED RGB
 *        Thuộc dự án   : PRJ02 - DIY Nhà Kính Trồng Rau Sạch Thông Minh
 *        Sơ đồ đấu nối : xem file ảnh "BLKLab_Sơ Đồ Đấu Nối.jpg" trong cùng thư mục
 *
 * Đấu nối:
 * Nối Arduino UNO R3 với Module LED Neo Pixel 12 LED RGB
 *   GND <-> GND  ;   5V <-> VCC  ;   D6 <-> IN
 *
 * Thư viện cần cài: Adafruit NeoPixel
 *
 * Các bước test:
 *   1. Đấu nối vòng LED theo sơ đồ (chân IN/SIG - D6).
 *   2. Nạp code, mở Serial Monitor 9600 baud.
 *   3. Quan sát vòng LED.
 *
 * Kết quả mong đợi:
 *   - Lần lượt từng LED sáng ĐỎ → XANH LÁ → XANH DƯƠNG → TRẮNG (đủ 12 LED).
 *   - Sau đó vòng LED chạy hiệu ứng cầu vồng xoay tròn.
 *   - Không có LED nào bị tắt hoặc sai màu.
 *
 * Lưu ý:
 *   - Không LED nào sáng: kiểm tra đúng chân IN (DI) - không phải chân OUT (DO).
 *   - Chỉ LED đầu sáng sai màu: kiểm tra mối hàn / dây tín hiệu.
 *   - Sơ đồ này theo đúng code dự án (DHT11 - D7, NeoPixel - D6). Ảnh sơ đồ đấu nối tổng của dự án đang ghi ngược (DHT11 - D6, NeoPixel - D7).
 */

#include <Adafruit_NeoPixel.h>             // Thư viện LED NeoPixel

#define NEOPIXEL_PIN 6                      // Chân IN của vòng LED nối với D6
#define NUM_LEDS     12                     // Số LED trên vòng

Adafruit_NeoPixel pixels(NUM_LEDS, NEOPIXEL_PIN, NEO_GRB + NEO_KHZ800);

// Lần lượt bật từng LED với màu chỉ định
void colorWipe(uint32_t color, const __FlashStringHelper* name) {
  Serial.print(F("Mau: ")); Serial.println(name);
  for (int i = 0; i < NUM_LEDS; i++) {
    pixels.setPixelColor(i, color);
    pixels.show();
    delay(80);
  }
  delay(500);
}

void setup() {
  Serial.begin(9600);
  Serial.println(F("===== TEST LED NEOPIXEL ====="));
  pixels.begin();
  pixels.setBrightness(40);                   // Độ sáng vừa phải (0 - 255) để tránh quá dòng
  pixels.clear(); pixels.show();
}

void loop() {
  colorWipe(pixels.Color(255, 0, 0),     F("DO"));
  colorWipe(pixels.Color(0, 255, 0),     F("XANH LA"));
  colorWipe(pixels.Color(0, 0, 255),     F("XANH DUONG"));
  colorWipe(pixels.Color(255, 255, 255), F("TRANG"));

  Serial.println(F("Hieu ung cau vong"));
  for (long hue = 0; hue < 3L * 65536; hue += 512) {     // Cầu vồng xoay 3 vòng
    for (int i = 0; i < NUM_LEDS; i++) {
      long h = hue + (long)i * 65536L / NUM_LEDS;
      pixels.setPixelColor(i, pixels.gamma32(pixels.ColorHSV(h)));
    }
    pixels.show();
    delay(10);
  }
  pixels.clear(); pixels.show();
  delay(500);
}

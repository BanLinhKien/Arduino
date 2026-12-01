/* =================================================================================================*
 *                                          BANLINHKIEN.COM                                         *
 *==================================================================================================*
 *        TEST LINH KIỆN: Cảm Biến Nhiệt Độ Độ Ẩm DHT11
 *        Thuộc dự án   : PRJ02 - DIY Nhà Kính Trồng Rau Sạch Thông Minh
 *        Sơ đồ đấu nối : xem file ảnh "BLKLab_Sơ Đồ Đấu Nối.jpg" trong cùng thư mục
 *
 * Đấu nối:
 * Nối Arduino UNO R3 với Module DHT11
 *   5V <-> +  ;   D7 <-> OUT  ;   GND <-> -
 *
 * Thư viện cần cài: DHT sensor library, Adafruit Unified Sensor (nếu IDE yêu cầu)
 *
 * Các bước test:
 *   1. Đấu nối module DHT11 theo sơ đồ.
 *   2. Nạp code, mở Serial Monitor 9600 baud.
 *   3. Quan sát nhiệt độ, độ ẩm in ra mỗi 2 giây.
 *   4. Hà hơi hoặc nắm tay vào cảm biến khoảng 5 giây.
 *
 * Kết quả mong đợi:
 *   - Nhiệt độ phòng khoảng 20 - 35 °C, độ ẩm khoảng 40 - 90 %.
 *   - Khi hà hơi vào cảm biến: độ ẩm tăng rõ rệt, nhiệt độ tăng nhẹ.
 *
 * Lưu ý:
 *   - Nếu báo "LOI doc cam bien": kiểm tra lại chân OUT nối đúng chân D7, VCC/GND không bị đảo.
 *   - DHT11 cần ít nhất 1-2 giây giữa 2 lần đọc.
 *   - Sơ đồ này theo đúng code dự án (DHT11 - D7, NeoPixel - D6). Ảnh sơ đồ đấu nối tổng của dự án đang ghi ngược (DHT11 - D6, NeoPixel - D7).
 */

#include <DHT.h>                           // Thư viện cảm biến DHT

#define DHT_PIN  7                           // Chân OUT của DHT11 nối với D7
#define DHT_TYPE DHT11                        // Loại cảm biến DHT11

DHT dht(DHT_PIN, DHT_TYPE);

void setup() {
  Serial.begin(9600);
  Serial.println(F("===== TEST CAM BIEN DHT11 ====="));
  dht.begin();
  delay(1500);                                // Chờ cảm biến ổn định
}

void loop() {
  float h = dht.readHumidity();               // Đọc độ ẩm (%)
  float t = dht.readTemperature();            // Đọc nhiệt độ (°C)

  if (isnan(h) || isnan(t)) {
    Serial.println(F("LOI doc cam bien DHT11! Kiem tra lai day noi."));
  } else {
    Serial.print(F("Nhiet do: ")); Serial.print(t, 1); Serial.print(F(" *C   |   "));
    Serial.print(F("Do am: "));    Serial.print(h, 1); Serial.println(F(" %"));
  }
  delay(2000);                                // DHT11 cần >= 1 giây giữa 2 lần đọc
}

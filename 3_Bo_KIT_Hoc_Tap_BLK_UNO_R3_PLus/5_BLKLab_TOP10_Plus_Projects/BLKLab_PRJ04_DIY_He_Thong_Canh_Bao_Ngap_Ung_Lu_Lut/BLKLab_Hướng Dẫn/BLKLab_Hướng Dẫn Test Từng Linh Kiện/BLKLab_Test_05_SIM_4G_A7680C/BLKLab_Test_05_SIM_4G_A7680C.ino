/* =================================================================================================*
 *                                          BANLINHKIEN.COM                                         *
 *==================================================================================================*
 *        TEST LINH KIỆN: Module SIM 4G A7680C
 *        Thuộc dự án   : PRJ04 - DIY Hệ Thống Cảnh Báo Ngập Úng, Lũ Lụt
 *        Sơ đồ đấu nối : xem file ảnh "BLKLab_Sơ Đồ Đấu Nối.jpg" trong cùng thư mục
 *
 * Đấu nối:
 * Nối Nguồn Adapter 9V1A DC với Module SIM 4G A7680C
 *   + <-> 5-12V  ;   - <-> GND
 * Nối Arduino UNO R3 với Module SIM 4G A7680C
 *   GND <-> GND  ;   D10 <-> TX  ;   D11 <-> RX
 *
 * Thư viện cần cài: SoftwareSerial (có sẵn trong Arduino IDE)
 *
 * Các bước test:
 *   1. Lắp SIM (đầu vát vào trong), cấp nguồn 9V cho module, nối GND chung với Arduino.
 *   2. Đấu nối D10 - TX, D11 - RX của module SIM.
 *   3. Mở code, sửa số điện thoại nhận tin ở dòng PHONE_NUMBER, nạp code.
 *   4. Mở Serial Monitor 9600 baud, chọn "Both NL & CR". Chờ module tự chạy các lệnh kiểm tra.
 *   5. Gõ chữ "sms" để gửi tin nhắn thử, "call" để gọi thử; hoặc gõ trực tiếp lệnh AT.
 *
 * Kết quả mong đợi:
 *   - Lệnh AT trả về "OK" → giao tiếp Arduino - module tốt.
 *   - AT+CPIN? trả về "+CPIN: READY" → đã nhận SIM.
 *   - AT+CSQ trả về "+CSQ: x,y" với x khoảng 10 - 31 → sóng tốt (x = 99 là không có sóng).
 *   - Gõ "sms": điện thoại nhận được tin nhắn "BANLINHKIEN - Test SIM A7680C OK".
 *
 * Lưu ý:
 *   - Nguồn cho module SIM: dùng PIN 3.7 - 4.2V (hàn vào BAT) hoặc nguồn 5 - 12V (hàn vào 5-12V). KHÔNG dùng nguồn 5V của Arduino.
 *   - Đèn trên module nháy nhanh = đã nhận SIM, sóng tốt. Đèn không nháy: kiểm tra lại nguồn và chiều lắp SIM.
 *   - Module giao tiếp ở 115200 baud giống code dự án. Nếu nhận ký tự lỗi, thử đổi SIM_BAUD.
 */

#include <SoftwareSerial.h>                // Thư viện Serial mềm

#define SIM_RX   10                           // D10 (Arduino nhận) nối với TX của module SIM
#define SIM_TX   11                           // D11 (Arduino gửi)  nối với RX của module SIM
#define SIM_BAUD 115200                       // Tốc độ giao tiếp module SIM (giống code dự án)

String PHONE_NUMBER = "03xxxxxxxx";           // <<< SỬA thành số điện thoại nhận tin nhắn thử

SoftwareSerial simSerial(SIM_RX, SIM_TX);
String cmdLine = "";

// Gửi lệnh AT và in phản hồi trong khoảng thời gian chờ
void simCmd(const String& cmd, unsigned long waitMs = 1000) {
  Serial.print(F(">> ")); Serial.println(cmd);
  simSerial.println(cmd);
  unsigned long t = millis();
  while (millis() - t < waitMs) {
    while (simSerial.available()) Serial.write(simSerial.read());
  }
}

void sendTestSMS() {
  simCmd("AT+CMGF=1");                        // Chế độ tin nhắn dạng văn bản
  simCmd("AT+CSCS=\"GSM\"");
  Serial.println(F(">> Gui tin nhan thu..."));
  simSerial.print("AT+CMGS=\""); simSerial.print(PHONE_NUMBER); simSerial.print("\"\r");
  delay(500);
  simSerial.print("BANLINHKIEN - Test SIM A7680C OK");
  simSerial.write(26);                        // Ctrl+Z để gửi tin nhắn
  simCmd("", 5000);
}

void setup() {
  Serial.begin(9600);
  simSerial.begin(SIM_BAUD);
  Serial.println(F("===== TEST MODULE SIM 4G A7680C ====="));
  Serial.println(F("Cho module khoi dong 10 giay..."));
  delay(10000);
  simCmd("AT");                               // Kiểm tra giao tiếp -> OK
  simCmd("ATI");                              // Thông tin module
  simCmd("AT+CPIN?");                         // Kiểm tra SIM -> +CPIN: READY
  simCmd("AT+CSQ");                           // Chất lượng sóng -> +CSQ: x,y
  simCmd("AT+CREG?");                         // Trạng thái đăng ký mạng
  simCmd("AT+COPS?");                         // Tên nhà mạng
  Serial.println(F("--------------------------------------------"));
  Serial.println(F("Go 'sms' de gui tin nhan thu, 'call' de goi thu, 'end' de ngat cuoc goi"));
  Serial.println(F("Hoac go truc tiep lenh AT bat ky (vd: AT+CSQ)"));
}

void loop() {
  // Chuyển tiếp dữ liệu từ module SIM ra Serial Monitor
  while (simSerial.available()) Serial.write(simSerial.read());

  // Đọc lệnh từ Serial Monitor
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\r') continue;
    if (c == '\n') {
      cmdLine.trim();
      if (cmdLine.equalsIgnoreCase("sms"))       sendTestSMS();
      else if (cmdLine.equalsIgnoreCase("call")) simCmd("ATD" + PHONE_NUMBER + ";", 2000);
      else if (cmdLine.equalsIgnoreCase("end"))  simCmd("ATH");
      else if (cmdLine.length() > 0)             simCmd(cmdLine);
      cmdLine = "";
    } else {
      cmdLine += c;
    }
  }
}

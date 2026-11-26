// RC522 的 SPI 測試：每 0.5 秒讀一次版本暫存器

#include <SPI.h>

#define SS_PIN  5     // RC522 的 SDA 腳（Enable）
#define RST_PIN 27    // RC522 的 RST 腳

void setup() 
{
  Serial.begin(115200);

  pinMode(RST_PIN, OUTPUT);
  digitalWrite(RST_PIN, HIGH);   // RST 要維持高電位，RC522 才會工作
  pinMode(SS_PIN, OUTPUT);
  digitalWrite(SS_PIN, HIGH);    // CS 預設是高電位
  delay(50);

  SPI.begin(18, 19, 23, SS_PIN); // SCK, MISO, MOSI, SS
}

void loop() 
{
  SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0)); // 1 MHz、Mode 0(CPOL = 0(CLOCK閒置為低電位)，CPHA = 0(時脈上升取樣))

  digitalWrite(SS_PIN, LOW);       // 拉低 Enable，選中 RC522
  SPI.transfer(0xEE);              // 送出一個 0xEE(查詢版本)
  byte ver = SPI.transfer(0x00);   // 送出一個 0x00，同時收回版本號
  digitalWrite(SS_PIN, HIGH);      // 拉高 Enable，結束

  SPI.endTransaction();

  Serial.printf("Version: 0x%02X\n", ver);  // 0x82
  delay(500);
}

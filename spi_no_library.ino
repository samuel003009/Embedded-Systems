// ESP32 透過 SPI 每 0.5 秒讀一次 RFID RC522 版本 (no library)
#define SCK_PIN   18    // CLOCK
#define MISO_PIN  19
#define MOSI_PIN  23
#define SS_PIN    5     // RC522 的 SDA（Enable）
#define RST_PIN   27    // RC522 的 RST

#define HALF_US   1     // 半個時脈週期的等待時間

// 送出 1 個 byte，同時收回 1 個 byte = 產生 8 個時脈
uint8_t spiTransfer(uint8_t out) 
{
  uint8_t in = 0;

  for (int i = 7; i >= 0; i--)    // 從最高位元 (MSB) 開始
  {                 
    digitalWrite(MOSI_PIN, (out >> i) & 0x01);   // SCK 為低時，把要送的位元放到 MOSI
    delayMicroseconds(HALF_US);                  // 延遲等待資料穩定

    digitalWrite(SCK_PIN, HIGH);                 // CLOCK 上升緣：雙方同時讀取
    in = (in << 1) | digitalRead(MISO_PIN);      // 讀 MISO，塞進 in 的最低位元, 之後往左shift
    delayMicroseconds(HALF_US);

    digitalWrite(SCK_PIN, LOW);                  // CLOCK 下降緣：RC522 換下一個位元
  }
  return in;
}

void setup() 
{
  Serial.begin(115200);

  pinMode(RST_PIN, OUTPUT);
  digitalWrite(RST_PIN, HIGH);   // RST 要維持高電位，RC522 才會工作

  pinMode(SS_PIN, OUTPUT);
  digitalWrite(SS_PIN, HIGH);    // CS 閒置是高電位

  pinMode(SCK_PIN, OUTPUT);
  digitalWrite(SCK_PIN, LOW);    // SCK 閒置是低電位

  pinMode(MOSI_PIN, OUTPUT);     
  digitalWrite(MOSI_PIN, LOW);   // MOSI 閒置是低電位

  pinMode(MISO_PIN, INPUT);      // MISO 是 RC522 送過來的，所以是輸入

  delay(50);
}

void loop() 
{
  digitalWrite(SS_PIN, LOW);         // 拉低 Enable，選中 RC522
  spiTransfer(0xEE);                 // 送出 0xEE（讀取版本暫存器）
  byte ver = spiTransfer(0x00);      // 送出 0x00，同時收回版本號
  digitalWrite(SS_PIN, HIGH);        // 拉高 Enable，結束

  Serial.printf("Version: 0x%02X\n", ver);   // 0x82
  delay(500);
}

// ESP32 透過 UART 傳送訊息 Hello World! 到電腦 (no library)

#define TX_PIN 1        // GPIO1 = 開發板上的 TX 腳，接到 USB 轉 UART 晶片
#define BAUD   9600

const float BIT_US = 1000000.0 / BAUD;   // 1 個位元 = 104.17 µs


void uartSendByte(uint8_t b)  // 送出 1 個 byte = 10 個位元
{
  uint32_t t0 = micros();   // micros() : 紀錄 ESP32 從開機到現在過了多久, 單位是微秒

  for (int i = 0; i < 10; i++) 
  {
    int level;
    if (i == 0) 
    {
      level = LOW;                      // 起始位元：0
    } else if (i == 9) 
    {
      level = HIGH;                     // 停止位元：1
    } else 
    {
      level = (b >> (i - 1)) & 0x01;    // 資料位元：從最低位元開始送，傳送完1個位元後右移(LSB)
    }
    digitalWrite(TX_PIN, level);

    while (micros() - t0 < (uint32_t)((i + 1) * BIT_US)) { }    // 等到這個位元的時間結束, micros() - t0 : 開始到現在過了多久, (uint32_t)((i + 1) * BIT_US) : 第 i 個位元應該在什麼時候結束
  }
}

void uartPrint(const char *s) 
{
  while (*s) uartSendByte(*s++);
}

void setup() 
{
  pinMode(TX_PIN, OUTPUT);
  digitalWrite(TX_PIN, HIGH);   // UART 閒置時是高電位
  delay(10);
}

void loop() 
{
  uartPrint("Hello World!\r\n");   // \r\n 就是 println 自動加的換行
  delay(500);
}

// ESP32 透過 I2C 在 LCD 螢幕上的第二列第二個字顯示 H (no library)
#define SDA_PIN   23
#define SCL_PIN   22
#define ERR_LED   2       // 開發板上的藍色 LED：LCD 沒回應 (NACK) 時會亮
#define I2C_DELAY 5       // 半個時脈週期 5 µs → 約 100 kHz

#define LCD_ADDR 0x27     

//   P7 P6 P5 P4 | P3   | P2 | P1 | P0
//   D7 D6 D5 D4 | 背光 | EN | RW | RS
#define RS 0x01   // 0 = 指令、1 = 字元
#define RW 0x02   // 0 = ESP32 到 LCD, 1 = LCD 到 ESP32
#define EN 0x04   // 1 變成 0 的瞬間，LCD 讀進資料
#define BL 0x08   // 0 = 背光不亮，1 = 背光亮


// 控制 SDA、SCL
void sdaLow()  { pinMode(SDA_PIN, OUTPUT); digitalWrite(SDA_PIN, LOW); }  // 拉低
void sdaHigh() { pinMode(SDA_PIN, INPUT); }   // 放開 → 上拉電阻把線拉高
void sclLow()  { pinMode(SCL_PIN, OUTPUT); digitalWrite(SCL_PIN, LOW); }
void sclHigh() { pinMode(SCL_PIN, INPUT); }



// 開始訊號：SCL 為高時，SDA 由高往下掉
void i2cStart() 
{
  sdaHigh();
  sclHigh();
  delayMicroseconds(I2C_DELAY);   // LOW 變成 HIGH , HIGH 變成 LOW 需要時間
  sdaLow();                       // SCL 高,SDA 下降 = START
  delayMicroseconds(I2C_DELAY);
  sclLow();
}

// 停止訊號：SCL 為高時，SDA 由低往上升
void i2cStop() 
{
  sdaLow();
  delayMicroseconds(I2C_DELAY);
  sclHigh();
  delayMicroseconds(I2C_DELAY);
  sdaHigh();                      // SCL 高、SDA 上升 = STOP
  delayMicroseconds(I2C_DELAY);
}

// 送出 1 個 byte（MSB 先送），再讀第 9 個時脈的 ACK
// 回傳 true = ACK（對方有回應）、false = NACK
bool i2cWriteByte(uint8_t b) 
{
  for (int i = 7; i >= 0; i--) 
  {
    if ((b >> i) & 0x01) sdaHigh(); else sdaLow();   // SCL 低時改變 SDA, b 傳進來的值往右shift i 個位元跟00000001做 & 運算, 得到最右邊的值, 先shift 7 個bit, ...,最後shift 1個bit, 所以是MSB 
    delayMicroseconds(I2C_DELAY);                    // 等待 5us 讓 SDA 穩定
    sclHigh();                                       // SCL 高：LCD 讀取 SDA
    delayMicroseconds(I2C_DELAY);
    sclLow();                                        // SCL 低
  }

  // 第 9 個時脈：把 SDA 變成 HIGH，看 LCD 有沒有把它變成 LOW
  sdaHigh();
  delayMicroseconds(I2C_DELAY);                     // 等待 5us 讓 SDA 穩定
  sclHigh();
  delayMicroseconds(I2C_DELAY);
  bool ack = (digitalRead(SDA_PIN) == LOW);          // 讀 SDA_PIN ，LOW = ACK、HIGH = NACK
  sclLow();
  return ack;
}

void expanderWrite(byte data)     // 送出地址跟資料
{
  i2cStart();
  bool ack = i2cWriteByte((LCD_ADDR << 1) | 0);   // 位址 0x27 左移一位 + 讀寫位元(0 : 寫入) = 0x4E
  if (ack) 
  {
    i2cWriteByte(data | BL);                      // 把資料跟 data 做 |（背光那欄一直是1）
  } 
  else 
  {
    digitalWrite(ERR_LED, HIGH);                  // NACK：位址錯了或沒接好
  }
  i2cStop();
}


// 送 4 個位元：資料擺好 → EN 拉高 → EN 拉低
void write4bits(byte value) 
{
  expanderWrite(value);          // 資料擺好，EN = 0 (LCD要求EN上升前,資料至少穩定40ms)
  expanderWrite(value | EN);     // 資料跟EN = 1 做 |
  delayMicroseconds(1);          // 避免高電位持續時間不夠
  expanderWrite(value & ~EN);    // EN = 0, 資料跟 ~EN 做 & 會變成原本的值,LCD 在這一刻讀進 D7～D4
  delayMicroseconds(50);
}

// 送 1 個 byte：拆成高 4 位元、低 4 位元
void send(byte value, byte mode) 
{
  write4bits((value & 0xF0) | mode);          // 把資料跟 0&F0 做 & 只留下左邊4位, mode : RS=0(指令), RS=1(字元)
  write4bits(((value << 4) & 0xF0) | mode);   // 把資料左移4位跟 0&F0 做 & 只留下右邊4位, mode : RS=0(指令), RS=1(字元)
}

void lcdCommand(byte cmd) { send(cmd, 0);  }   // RS = 0：指令
void lcdWrite(char c)     { send(c,   RS); }   // RS = 1：字元

void lcdPrint(const char *s)  // 印出一整段文字
{
  while (*s) lcdWrite(*s++);
}

void lcdSetCursor(byte col, byte row) // 移動游標
{
  byte rowStart[2] = {0x00, 0x40};    // 0x00 : 第0行, 0x40 : 第1行
  lcdCommand(0x80 | (col + rowStart[row]));   // 0x80 : 指令代表設定游標位置, 跟位置做 |
}

void lcdClear() 
{
  lcdCommand(0x01);   // 0x01 : 代表清除畫面, 把全部變成空白字元
  delayMicroseconds(2000);
}

void lcdInit() 
{
  delay(50);
  expanderWrite(0x00);
  delay(100);

  write4bits(0x30); delayMicroseconds(4500);
  write4bits(0x30); delayMicroseconds(4500);
  write4bits(0x30); delayMicroseconds(150);
  write4bits(0x20);              // 切換成 4 位元模式

  lcdCommand(0x28);              // 4 位元, 2 行
  lcdCommand(0x0C);              // 顯示開, 游標關, 不閃爍
  lcdClear();
  lcdCommand(0x06);              // 寫完游標往右移
}

void setup() 
{
  pinMode(ERR_LED, OUTPUT);
  digitalWrite(ERR_LED, LOW);

  sdaHigh();                     // 閒置時 SDA 跟 SCL 都是高電位
  sclHigh();
  lcdInit();
}

void loop() 
{
  lcdSetCursor(1, 1);            // 指令 0xC1 : 6 筆 I2C
  lcdPrint("H");                 // 字元 0x48 : 6 筆 I2C
  delay(1000);
}

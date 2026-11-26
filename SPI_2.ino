/*
  ESP32 + RC522 RFID 讀卡 + LCD1602 I2C 顯示

  功能：
    1. 刷卡後在 Serial Monitor 和 LCD 顯示卡片 UID
    2. 比對授權卡片：符合就亮 GPIO2 的 LED，LCD 顯示 Access granted

  需要的程式庫（Arduino IDE 程式庫管理員搜尋安裝）：
    - MFRC522（作者 GithubCommunity）
    - LiquidCrystal I2C（作者 Frank de Brabander）

  接線：
    RC522  SDA(SS) -> GPIO5
           SCK     -> GPIO18
           MOSI    -> GPIO23
           MISO    -> GPIO19
           IRQ     -> 不接
           GND     -> GND
           RST     -> GPIO27
           3.3V    -> 3.3V（不能接 5V）

    LCD    SDA -> GPIO21（注意：不能再用 GPIO23，那是 SPI 的 MOSI）
           SCL -> GPIO22
           VCC -> VIN (5V)
           GND -> GND
*/

#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ---------- 腳位設定 ----------
#define SPI_SCK    18
#define SPI_MISO   19
#define SPI_MOSI   23
#define RC522_SS   5
#define RC522_RST  27

#define I2C_SDA    21
#define I2C_SCL    22

#define LED_PIN    2    // ESP32 開發板上的藍色 LED

// ---------- 物件 ----------
MFRC522 rfid(RC522_SS, RC522_RST);
LiquidCrystal_I2C lcd(0x27, 16, 2);   // 不行就改 0x3F

// ---------- 授權卡片 ----------
// 先刷卡，從 Serial Monitor 抄下 UID，再填到這裡
byte allowedUID[4] = {0xB6, 0x25, 0xF2, 0x06};

// 顯示待機畫面
void showIdle() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Scan your card");
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  // LCD（I2C）
  Wire.begin(I2C_SDA, I2C_SCL);
  lcd.init();
  lcd.backlight();

  // RC522（SPI）
  SPI.begin(SPI_SCK, SPI_MISO, SPI_MOSI, RC522_SS);
  rfid.PCD_Init();
  delay(10);

  // 讀取 RC522 的版本暫存器，確認通訊正常
  byte ver = rfid.PCD_ReadRegister(MFRC522::VersionReg);
  Serial.printf("RC522 韌體版本: 0x%02X\n", ver);

  if (ver == 0x00 || ver == 0xFF) {
    Serial.println("讀不到 RC522，請檢查接線或排針是否接觸不良");
    lcd.clear();
    lcd.print("RC522 Error!");
    while (true) {
      delay(1000);   // 停在這裡，不往下執行
    }
  }

  Serial.println("RC522 正常，請刷卡");
  showIdle();
}

void loop() {
  // 1. 有沒有新卡片靠近？
  if (!rfid.PICC_IsNewCardPresent()) return;

  // 2. 讀取卡片 UID
  if (!rfid.PICC_ReadCardSerial()) return;

  // 3. 把 UID 轉成十六進位字串
  String uidStr = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    char buf[3];
    sprintf(buf, "%02X", rfid.uid.uidByte[i]);
    uidStr += buf;
  }

  // 4. 印到 Serial Monitor
  MFRC522::PICC_Type type = rfid.PICC_GetType(rfid.uid.sak);
  Serial.print("UID: ");
  for (byte i = 0; i < rfid.uid.size; i++) {
    Serial.printf("0x%02X ", rfid.uid.uidByte[i]);
  }
  Serial.print(" | 卡片類型: ");
  Serial.println(rfid.PICC_GetTypeName(type));

  // 5. 比對是否為授權卡片
  bool granted = (rfid.uid.size == 4) &&
                 (memcmp(rfid.uid.uidByte, allowedUID, 4) == 0);

  // 6. 顯示在 LCD（LCD1602 不能顯示中文，所以用英文）
  lcd.clear();
  lcd.setCursor(0, 0);
  if (rfid.uid.size <= 4) {
    lcd.print("UID:");           // 4 byte 的 UID 放得下前綴
  }
  lcd.print(uidStr);
  lcd.setCursor(0, 1);
  lcd.print(granted ? "Access granted" : "Access denied");

  digitalWrite(LED_PIN, granted ? HIGH : LOW);
  Serial.println(granted ? "-> 授權通過" : "-> 未授權");

  // 7. 讓卡片進入休眠，避免同一張卡一直重複讀到
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  // 8. 顯示 1.5 秒後回到待機畫面
  delay(1500);
  digitalWrite(LED_PIN, LOW);
  showIdle();
}

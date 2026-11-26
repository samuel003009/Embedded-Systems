#include<LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27,16,2);       // 0x27 : LCD的I2C位置，16 : 16個字，2 : 2行

void setup() 
{
  // put your setup code here, to run once:
  Wire.begin(23, 22);     // SDA = GPIO 23，SCL = GPIO 22
  lcd.init();
  lcd.backlight();

}

void loop() 
{
  // put your main code here, to run repeatedly:
  lcd.setCursor(1, 1);   // 送出一個「指令」
  lcd.print("H");        // 送出一個「字元」
  delay(1000);
}

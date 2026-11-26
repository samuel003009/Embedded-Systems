// ESP32 手動產生 PWM 訊號操作伺服馬達，從0° 轉到 180° 再從 180° 轉到 0°

#define SERVO_PIN  32
#define PERIOD_US  20000   // 週期 20 ms 
#define MIN_US     544     // 0° 的脈衝寬度 (Arduino Servo 函式庫原始碼數值)
#define MAX_US     2400    // 180° 的脈衝寬度 (Arduino Servo 函式庫原始碼數值)


int angleToPulse(int angle)   // 角度換算成脈衝寬度
{
  return MIN_US + (long)(MAX_US - MIN_US) * angle / 180;
}

void servoPulse(int angle)  // 1 個 20 ms 的週期：先高電位 pulseUs，剩下的時間低電位
{
  uint32_t highUs = angleToPulse(angle);         // 算出脈衝寬度
  uint32_t t0 = micros();                        // micros : 計算 ESP32 開機到現在過了多久

  digitalWrite(SERVO_PIN, HIGH);                 // 脈衝開始
  while (micros() - t0 < highUs) { }             // 維持高電位，角度決定寬度

  digitalWrite(SERVO_PIN, LOW);                  // 脈衝結束
  while (micros() - t0 < PERIOD_US) { }          // 補滿 20 ms
}

void setup() 
{
  pinMode(SERVO_PIN, OUTPUT);
  digitalWrite(SERVO_PIN, LOW);
}

void loop() 
{
  for (int position = 0; position < 180; position++)  // 0° → 179°
  {     
    servoPulse(position);    // 每個角度週期 : 20 ms
  }

  for (int position = 179; position >= 0; position--)   // 179° → 0°
  {    
    servoPulse(position);
  }
}

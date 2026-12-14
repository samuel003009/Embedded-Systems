# Embedded-Systems
Embedded systems lab1-lab8, midterm, final



## Lab1 LED Blinking
Blinking with an externally added LED
#### 影片連結 : https://youtu.be/m-hYYT4rsW4



## Lab2 LED+DH11+SR04
1. Blinking an LED if the distance received from SR04 is lower than a given threshold
2. Blinking an LED if the temperature and/or humidity from DHT11 are higher than a given threshold.
#### 影片連結1 : https://youtu.be/Z8qd6PwdnrY 
#### 影片連結2 : https://youtu.be/r5xhr5hkEHw



## Lab3 Bluetooth Connection
1. Connect Arduino and a mobile handset (Android or Iphone) via HC05, BT05, or HM-10 to transfer characters and show your name and student ID on the screen of the PC monitor or the mobile handset.
2. Connect two Arduinos via HC05s with one configured as the master and the other as a slave to transfer characters between them. Show the transmitted characters on the screen of each other.
#### 影片連結1 : https://youtu.be/krotSyqFjdw
#### 影片連結2 : https://youtu.be/uhDsLa944yg



## Lab4 Arduino Robot Car Assembling
1. Assemble the chassis kits, Arduino UNO, L298N, batteries, etc.
2. Design and implement an Arduino sketch to test the basic car control operations including forwarding, r-turn, l-turn, stop, backward, speed up, slow down, etc.
#### 影片連結 : https://youtu.be/1aa8Fsbmbg8



## Lab5 ROS2 Node Programming
1. Write an node program to detect the temperature and humidity and print out the values periodically
2. Write two node programs: the first one is  to detect the temperature and humidity and publish a topic named "DH11TH" and the second is to subscribe the topic and print out the values periodically
#### 影片連結1 : https://youtu.be/ma9hFZ_YAbc
#### 影片連結2 : https://youtu.be/OenUToK7JrQ



## Lab6 Integrating ROS 2 with RPi4/Arduino Using UART
1. Establish serial communication between Raspberry Pi 4 and Arduino using PySerial and a custom bridge program
2. Develop a ROS 2 bridge on Raspberry Pi 4 that reads and parses UART data transmitted from an Arduino
#### 影片連結 : https://youtu.be/8NxLMhevp5Y



## Lab7 Object Detection with Ultralytics YOLO and ROS 2 on RPI4
Implement ROS 2 nodes on Raspberry Pi 4 where one node captures images from a connected camera, and another performs object detection using a pretrained YOLOv8 model. The detection node periodically processes image frames and displays or publishes the detected object information.
#### 影片連結 : https://youtu.be/EgXkmtYmbaE



## Lab8 Image Object Detection
1. Install  an camera and tensorflow lite on RPi 3.
2. Write an program to detect a specified objtect (like eye, face, hand, or so) and run on RPi3
#### 影片連結 : https://youtu.be/6Ins6zTYk9g



## Mideterm
1. Car Tracking
The car should move from the starting line, along the  track line, to the finish line. Also, the score depends on the time to complete a lap.



2. Bluetooth Remote Control
The student should remotely control the car to move from the starting line, along the  track line, to the finish line by using a mobile phone. Similarly,  the score depends on the time to complete a lap. 
#### 影片連結1 : https://youtube.com/shorts/5nMPmd6mDs8
#### 影片連結2 : https://youtube.com/shorts/5nMPmd6mDs8



## Final
BalloonPopBot 
Build your smart car using Arduino, Raspberry Pi (or other embedded platforms like Jetson Nano), and integrate a camera along with sensors such as the HC-SR04 ultrasonic sensor. Design your control system in Python or C++ to guide the car in popping balloons while simultaneously avoiding collisions with walls or other cars.
#### 影片連結 : https://youtu.be/QvDv_Z9yFdo



## UART
#### 1. 邏輯分析儀的GND接到ESP32的GND，CH0接到TX(GPIO1)
2. Arduino IDE : 設定Baud rate=9600，每0.5秒在螢幕上印出Hello world!
<img width="865" height="487" alt="image" src="https://github.com/user-attachments/assets/2044b5d6-6dd6-4c3b-a877-cac93b6a5dd1" />

3. 設定Baud rate=9600，每次傳送8個bit，外加一個開始位元LOW跟結束位元HIGH，採樣率為每秒1M個bits，總共採集1M個bits
<img width="865" height="447" alt="image" src="https://github.com/user-attachments/assets/d123534a-a6a6-4e2b-abe7-7cd8fe48822c" />

4. 觀察H，H的ASCII code以16進位表示為48，轉換成2進位為0100 1000，UART是LSB，從最低位元開始送，所以傳送順序為00010010，外加開始0，結束1，所以是0000100101
5. Baud rate = 9600 : 每秒傳送9600個位元，1/9600s = 0.104ms，可以看到0000期間經過了0.104*4=0.416ms，1期間經過了0.104ms，00期間經過了0.104*2=0.208ms…依序下去
<img width="865" height="411" alt="image" src="https://github.com/user-attachments/assets/4bf8ed14-368b-456a-8c6c-1342186e7779" />

6. 第二個字元是e，ASCII code是65，二進位是0110 0101，從最低位元開始傳10100110，加上起始位元跟結束位元是0101001101
<img width="865" height="418" alt="image" src="https://github.com/user-attachments/assets/3058f02a-314f-4fdb-b3f2-b9a1be0d7552" />

7.空白的ASCII code是20，轉成2進位是0001 0000，從最低位開始傳(LSB) : 00001000，加上開始跟結束位元，0000010001
<img width="865" height="415" alt="image" src="https://github.com/user-attachments/assets/4015dac8-c7cf-4ce8-b279-ca3b4ee77922" />

8. Baud rate 設置錯誤則產生亂碼，傳送波型正確，但是接收端辨識不出來，會把每兩個bit辨識成1個bit
<img width="865" height="398" alt="image" src="https://github.com/user-attachments/assets/d9e6a507-3ed6-40e3-978a-fd74a71ecfba" />
<img width="865" height="395" alt="image" src="https://github.com/user-attachments/assets/4063b000-99b1-42bb-9936-a4f4aac34c3e" />



## I2C
1. 在LDC螢幕上顯示H，總共有12個筆資料，前6筆是setcursor設定游標位置，後6筆資料是H，從高位元開始讀，使用上緣觸發
<img width="865" height="486" alt="image" src="https://github.com/user-attachments/assets/39b8dc05-159e-4993-8fc3-5095b52f0e23" />
<img width="865" height="215" alt="image" src="https://github.com/user-attachments/assets/c1a01cfc-6fe3-4b7e-b84d-6d97930db9cf" />

2. 1筆資料有18格位元，在SCL高電位時讀取SDA，規格上寫整個高電位期間數值必須相同

3. 位元內容
1-7 : LCD地址7位元 (ESP32發送)
8 : 讀寫位元，0:寫入，1:讀取(ESP32發送)
9 : ACK(回應)，0:收到了，1:沒回應(LCD發送)
10-17 : 資料8位元(ESP32發送)
18 : ACK(回應)，0:收到了，1:沒回應(LCD發送)

4. 前6筆資料:Setcursor(0,0)，前面9個位元為7個位址位元，1個讀寫位元，1個ACK，8筆資料，資料分別有0x08跟0x88跟0x8C ，最後有一個ACK
(1) 第幾筆 / 資料 : data7,data6,data5,data4 / 背光 / EN / RW / RS
3 / 0x88 : 1000 / 1 / 0 / 0 / 0
6 / 0X08: 0000 / 1 / 0 / 0 / 0
2,5 / 0x8C : 1000 / 1 / 1 / 0 / 0
(2) LCD只在EN 從1變成 0時讀取資料
(3) RW : 控制資料傳輸方向，0 : ESP32 到 LCD，1 : LCD到ESP32
(4) RS : 指令或字元，0 : 指令，1 : 位元
(5) LCD收到的資料是10000000，最高位元是1代表設定游標位置，剩下7個位元是位置
<img width="865" height="191" alt="image" src="https://github.com/user-attachments/assets/7f8d2617-6037-4fa8-a487-5531be506c4e" />

5. 後6筆資料 : 顯示H，前面9個位元為7個位址位元，1個讀寫位元，1個ACK，8筆資料，資料分別有0x49跟0x4D跟0x49跟0x89跟0x8D跟0x89，最後有一個ACK
(1)筆 / 資料 / data7,data6,data5,data4 / 背光 / EN / RW / RS
1 / 0x49 / 0100 / 1 / 0 / 0 / 1
2 / 0x4D / 0100 / 1 / 1 / 0 / 1
3 / 0x49 / 0100 / 1 / 0 / 0 / 1
4 / 0x89 / 1000 / 1 / 0 / 0 / 1
5 / 0x8D / 1000 / 1 / 1 / 0 / 1
6 / 0x89 / 1000 / 1 / 0 / 0 / 1
(2) LCD只在EN 從1變成 0時讀取資料
(3) RW : 控制資料傳輸方向，0 : ESP32 到 LCD，1 : LCD到ESP32
(4) RS : 指令或字元，0 : 指令，1 : 位元
(5) LCD收到的資料是01001000(第3筆跟第6筆)，用16進位表示成0x48，用ASCII code表示為H
<img width="865" height="193" alt="image" src="https://github.com/user-attachments/assets/6865cbe5-1490-4672-b933-23d9dea23e56" />

6. 在第9位元LCD傳送完ACK後，LCD放開跟ESP32接手之間有空檔，沒人管SDA，上拉電阻把他拉成高電位，形成小尖峰，ESP32在處理最後一個ACK跟處理接下來的步驟時，會出現這段停頓
<img width="865" height="391" alt="image" src="https://github.com/user-attachments/assets/8209fbe6-aa98-4181-b393-7ae441f30421" />

7. 綠點 : 開始訊號，SCL在HIGH時，SDA從HIGH變成LOW，紅點 : 結束訊號，SCL在HIGH時，SDA從LOW變成HIGH
<img width="865" height="391" alt="image" src="https://github.com/user-attachments/assets/4afa5998-b892-489f-8eb3-023392b71790" />

8. SDA跟SCL預設都是高電位，上拉電阻可以做到，原因 : 若裝置可以輸出高電位避免燒毀，ACK才能做到
9. SCL 頻率代表資料傳的多快，一個SCL週期是10us，所以頻率是100kHz
<img width="865" height="390" alt="image" src="https://github.com/user-attachments/assets/aa061ff1-f1a5-4645-b322-7f1d1156e1c3" />

10. 改成使用50kHz的SCL，一個SCL週期是10us
<img width="865" height="490" alt="image" src="https://github.com/user-attachments/assets/15bec48f-4c41-43ef-a473-e72f74efaf25" />
<img width="865" height="332" alt="image" src="https://github.com/user-attachments/assets/ea658a4a-b02f-4c63-bdc8-dd1c6d1a34e4" />

11.把cursor改到(1,1)
(1)在EN下降時取值，得到0xC8 跟 0x18，轉換成2進位11001000跟00011000
Byte / data7,data6,data5,data4 / 背光 / EN / RW / RS
11001000 / 1100 / 1 / 0 / 0 / 0
00011000 / 0001 / 1 / 0 / 0 / 0
(2)LCD得到的Setcursor資料是11000001，第一個bit是1代表設定游標的指令，位置是100 0001，也就是0x41，4代表第二行，1代表第2格
<img width="865" height="486" alt="image" src="https://github.com/user-attachments/assets/78c23afa-84e0-426e-af82-e9c970e526e9" />
<img width="865" height="203" alt="image" src="https://github.com/user-attachments/assets/fe804e77-dfbf-4b9b-aebe-af1aa5bd8dee" />



## SPI
1. 讀取版本
<img width="865" height="647" alt="image" src="https://github.com/user-attachments/assets/65421bb1-3de4-4071-b27a-fd0c042f8308" />
<img width="865" height="290" alt="image" src="https://github.com/user-attachments/assets/45023941-0db9-4ac7-b97f-2b25b051fbd9" />

2. M : ESP32，S : RFID-RC522
3. ESP32用SPI通訊，設定CLOCK為1MHz，限制時為低電位，時脈上升時取樣，每次發送訊號產生8個clock(8 bits)，ENABLE預設為HIGH，ENABLE在LOW時才能通訊，MOSI跟MISO的預設值沒有規定
4. ESP32 : 先拉低Enable，MOSI發送訊號0x00，發送訊號0xEE(代表查詢版本意思)，再發送訊號0x00，拉高Enable
5. RFID-RC522 : 先發送訊號0x00，聽ESP32說什麼，發送訊號0x82(代表回復版本查詢)
6. 在clock上升緣讀取訊號



## PWM
1. 伺服馬達從0度轉到180度，再從180度轉到0度，用PWM控制
2. 0度的脈衝寬度是544，180度的脈衝寬度是2400
3. 控制脈衝寬度決定轉的角度
4. 一個週期20秒，脈衝寬度決定完後，用低電位補滿20ms
<img width="865" height="463" alt="image" src="https://github.com/user-attachments/assets/a0e42776-5023-4c1a-93d8-6afbf95093b4" />

5. 每個脈衝寬度在0.544ms 跟 2.4ms之間
<img width="865" height="291" alt="image" src="https://github.com/user-attachments/assets/c8d76d23-f87a-45c2-8bf7-fe5c39cd3a98" />
<img width="865" height="292" alt="image" src="https://github.com/user-attachments/assets/2f4007b5-b596-4222-8250-d7a127a9b2eb" />



 


// #include <Ps3Controller.h>

// // ================= UART =================
// #define TX2 17   // ESP32 TX → Arduino Mega RX2 (pin 17)
// #define RX2 16   // ESP32 RX ← Arduino Mega TX2 (pin 16)

// // ================= PARAM =================
// #define DEADZONE 10
// #define SEND_INTERVAL 20   // ms → 50Hz

// unsigned long lastSend = 0;

// void onConnect() {
//   Serial.println("PS3 Controller Connected");
// }

// void setup() {
//   Serial.begin(115200);
//   Serial2.begin(9600, SERIAL_8N1, RX2, TX2);

//   Ps3.attachOnConnect(onConnect);
//   Ps3.begin("24:dc:c3:a7:26:c2");   // GANTI dengan MAC ESP32 Anda
// }

// void loop() {
//   if (!Ps3.isConnected()) return;

//   unsigned long now = millis();
//   if (now - lastSend < SEND_INTERVAL) return;
//   lastSend = now;

//   // ================= BACA JOYSTICK =================
//   int joyY = Ps3.data.analog.stick.ly;   // maju / mundur
//   int joyX = Ps3.data.analog.stick.lx;   // kiri / kanan
//   int joyR = Ps3.data.analog.stick.rx;   // rotasi

//   // ================= DEADZONE =================
//   joyY = (abs(joyY) < DEADZONE) ? 0 : joyY;
//   joyX = (abs(joyX) < DEADZONE) ? 0 : joyX;
//   joyR = (abs(joyR) < DEADZONE) ? 0 : joyR;

//   // ================= KIRIM KE MEGA =================
//   char cmd = '0';

//   if (joyY > 50)       cmd = '1';   // maju
//   else if (joyY < -50) cmd = '0';   // stop (atau mundur kalau mau ditambah)
//   else if (joyX > 50)  cmd = '2';   // geser kanan
//   else if (joyX < -50) cmd = '3';   // geser kiri
//   else if (joyR > 50)  cmd = '5';   // diagonal kanan (atau rotasi)
//   else if (joyR < -50) cmd = '4';   // diagonal kiri
//   else                cmd = '0';   // stop

//   Serial2.write(cmd);


//   // ================= DEBUG =================
//   Serial.print("JOY → ");
//   Serial.print(joyY); Serial.print(" ");
//   Serial.print(joyX); Serial.print(" ");
//   Serial.println(joyR);
// }
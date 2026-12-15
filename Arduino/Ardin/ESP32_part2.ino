// #include <Ps3Controller.h>

// #define TX2 17   // ESP32 TX → STM32 RX
// #define RX2 16

// #define DEADZONE 10
// #define SEND_INTERVAL 20

// unsigned long lastSend=0;

// void onConnect(){
//   Serial.println("PS3 Connected");
// }

// void setup(){
//   Serial.begin(115200);
//   Serial2.begin(9600,SERIAL_8N1,RX2,TX2);
//   Ps3.attachOnConnect(onConnect);
//   Ps3.begin("00:e9:3a:ee:00:60");
// }

// void loop(){
//   if(!Ps3.isConnected()) return;

//   if(millis()-lastSend<SEND_INTERVAL) return;
//   lastSend=millis();

//   int joyY=Ps3.data.analog.stick.ly * -1;
//   int joyX=Ps3.data.analog.stick.lx;
//   int joyR=Ps3.data.analog.stick.rx;

//   joyY=(abs(joyY)<DEADZONE)?0:joyY;
//   joyX=(abs(joyX)<DEADZONE)?0:joyX;
//   joyR=(abs(joyR)<DEADZONE)?0:joyR;

//   Serial2.print("<");
//   Serial2.print(joyY);
//   Serial2.print(",");
//   Serial2.print(joyX);
//   Serial2.print(",");
//   Serial2.print(joyR);
//   Serial2.print(">");

//   Serial.print("TX: ");
//   Serial.print(joyY);Serial.print(",");
//   Serial.print(joyX);Serial.print(",");
//   Serial.println(joyR);
// }

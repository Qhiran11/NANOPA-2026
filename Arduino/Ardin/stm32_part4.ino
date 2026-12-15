// /***************************************************
//  *  MECANUM DIRECT PWM - PS3 ESP32 CONTROL
//  *  NO PID - NO ENCODER
//  *  Riset KRAI 2026
//  ***************************************************/

// // ===== MOTOR PIN =====
// #define R1_PWM PB14
// #define L1_PWM PB13
// #define R1_EN  PB11
// #define L1_EN  PB12

// #define R2_PWM PE13
// #define L2_PWM PE14
// #define R2_EN  PE11
// #define L2_EN  PE12

// #define R3_PWM PB6
// #define L3_PWM PB7
// #define R3_EN  PD4
// #define L3_EN  PD5

// #define R4_PWM PB8
// #define L4_PWM PB9
// #define R4_EN  PE7
// #define L4_EN  PE8

// // =====================
// int joyY, joyX, joyR;

// // =====================
// void setup() {
//   Serial.begin(115200);
//   Serial1.begin(9600);

//   int pwmR[] = {R1_PWM, R2_PWM, R3_PWM, R4_PWM};
//   int pwmL[] = {L1_PWM, L2_PWM, L3_PWM, L4_PWM};
//   int enR[]  = {R1_EN,  R2_EN,  R3_EN,  R4_EN};
//   int enL[]  = {L1_EN,  L2_EN,  L3_EN,  L4_EN};

//   for (int i = 0; i < 4; i++) {
//     pinMode(pwmR[i], OUTPUT);
//     pinMode(pwmL[i], OUTPUT);
//     pinMode(enR[i], OUTPUT);
//     pinMode(enL[i], OUTPUT);
//     digitalWrite(enR[i], HIGH);
//     digitalWrite(enL[i], HIGH);
//   }

//   stopRobot();
// }

// // =====================
// void loop() {
//   readJoystick();
// }

// // ===================== SERIAL PARSER =====================
// void readJoystick() {
//   static String data = "";

//   while (Serial1.available()) {
//     char c = Serial1.read();
//     if (c == '<') data = "";
//     else if (c == '>') {
//       sscanf(data.c_str(), "%d,%d,%d", &joyY, &joyX, &joyR);
//       mecanumMove(joyY, joyX, joyR);
//     } else {
//       data += c;
//     }
//   }
// }

// // ===================== MECANUM =====================
// int mapStick(int v) {
//   return map(v, -126, 126, -255, 255);
// }

// void mecanumMove(int y, int x, int r) {
//   int Y = mapStick(y);
//   int X = mapStick(x);
//   int R = mapStick(r);

//   int fl = Y + X + R;
//   int fr = Y - X - R;
//   int rl = Y - X + R;
//   int rr = Y + X - R;

//   fl = constrain(fl, -255, 255);
//   fr = constrain(fr, -255, 255);
//   rl = constrain(rl, -255, 255);
//   rr = constrain(rr, -255, 255);

//   setMotor(0, fl);
//   setMotor(1, fr);
//   setMotor(2, rl);
//   setMotor(3, rr);

//   Serial.print("PWM: ");
//   Serial.print(fl); Serial.print("\t");
//   Serial.print(fr); Serial.print("\t");
//   Serial.print(rl); Serial.print("\t");
//   Serial.println(rr);
// }

// // ===================== MOTOR =====================
// void setMotor(int m, int pwm) {
//   int pwmR[] = {R1_PWM, R2_PWM, R3_PWM, R4_PWM};
//   int pwmL[] = {L1_PWM, L2_PWM, L3_PWM, L4_PWM};

//   if (pwm > 0) {
//     analogWrite(pwmR[m], pwm);
//     analogWrite(pwmL[m], 0);
//   } else if (pwm < 0) {
//     analogWrite(pwmR[m], 0);
//     analogWrite(pwmL[m], -pwm);
//   } else {
//     analogWrite(pwmR[m], 0);
//     analogWrite(pwmL[m], 0);
//   }
// }

// // =====================
// void stopRobot() {
//   for (int i = 0; i < 4; i++) setMotor(i, 0);
// }

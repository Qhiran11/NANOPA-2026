// /***************************************************
//  *  Dual Motor Speed PID
//  *  Target: 2000 RPM
//  *  Encoder: 514 PPR
//  ***************************************************/

// // ================= MOTOR 1 =================
// #define R1_PWM PB14
// #define L1_PWM PB13
// #define R1_EN  PB11
// #define L1_EN  PB12
// #define ENC1_A PA1
// #define ENC1_B PA2

// // ================= MOTOR 2 =================
// #define R2_PWM PE13
// #define L2_PWM PE14
// #define R2_EN  PE11
// #define L2_EN  PE12
// #define ENC2_A PA3
// #define ENC2_B PA2

// // ================= PARAMETER =================
// const int PPR = 514;
// // const int targetRPM = 200;
// const unsigned long interval = 10; // ms

// volatile int targetRPM = 800;   // default
// volatile float targetTick = 0;


// // ================= ENCODER =================
// volatile long encCount1 = 0, encCount2 = 0;
// volatile int lastEnc1 = 0, lastEnc2 = 0;
// long lastCount1 = 0, lastCount2 = 0;

// // ================= PID =================
// float Kp = 0.8;
// float Ki = 0.2;
// float Kd = 0.05;

// float err1, err2;
// float lastErr1 = 0, lastErr2 = 0;
// float int1 = 0, int2 = 0;

// // ================= TIMER =================
// unsigned long lastTime = 0;

// // =================================================
// void setup() {
//   Serial.begin(115200);
//   while (!Serial) { delay(10); }

//   // Motor 1
//   pinMode(R1_PWM, OUTPUT); pinMode(L1_PWM, OUTPUT);
//   pinMode(R1_EN, OUTPUT);  pinMode(L1_EN, OUTPUT);
//   digitalWrite(R1_EN, HIGH); digitalWrite(L1_EN, HIGH);

//   // Motor 2
//   pinMode(R2_PWM, OUTPUT); pinMode(L2_PWM, OUTPUT);
//   pinMode(R2_EN, OUTPUT);  pinMode(L2_EN, OUTPUT);
//   digitalWrite(R2_EN, HIGH); digitalWrite(L2_EN, HIGH);

//   // Encoder
//   pinMode(ENC1_A, INPUT_PULLUP); pinMode(ENC1_B, INPUT_PULLUP);
//   pinMode(ENC2_A, INPUT_PULLUP); pinMode(ENC2_B, INPUT_PULLUP);

//   attachInterrupt(digitalPinToInterrupt(ENC1_A), encoderISR1, CHANGE);
//   attachInterrupt(digitalPinToInterrupt(ENC1_B), encoderISR1, CHANGE);
//   attachInterrupt(digitalPinToInterrupt(ENC2_A), encoderISR2, CHANGE);
//   attachInterrupt(digitalPinToInterrupt(ENC2_B), encoderISR2, CHANGE);

//   targetTick = (targetRPM / 60.0) * PPR * (interval / 1000.0);

//   Serial.println("2 Motor PID READY");
//   Serial.print("Target Tick: ");
//   Serial.println(targetTick);
// }

// // =================================================
// void loop() {
//   updateTargetFromSerial();  // NON-BLOCKING




//   if (millis() - lastTime >= interval) {
//     lastTime = millis();

//     // ===== SPEED =====
//     long d1 = encCount1 - lastCount1;
//     long d2 = encCount2 - lastCount2;
//     lastCount1 = encCount1;
//     lastCount2 = encCount2;

//     // ===== PID MOTOR 1 =====
//     err1 = targetTick - d1;
//     int1 += err1;
//     int1 = constrain(int1, -500, 500);
//     float out1 = Kp * err1 + Ki * int1 + Kd * (err1 - lastErr1);
//     lastErr1 = err1;

//     // ===== PID MOTOR 2 =====
//     err2 = targetTick - d2;
//     int2 += err2;
//     int2 = constrain(int2, -500, 500);
//     float out2 = Kp * err2 + Ki * int2 + Kd * (err2 - lastErr2);
//     lastErr2 = err2;

//     // ===== PWM =====
//     // int pwm1 = constrain(120 + out1, -255, 255);
//     int pwm1 = constrain(out1, -255, 255);
//     // int pwm2 = constrain(120 + out2, -255, 255);
//     int pwm2 = constrain(out2, -255, 255);

//     if (pwm1 > 0) { analogWrite(R1_PWM, pwm1); analogWrite(L1_PWM, 0); }
//     else          { analogWrite(R1_PWM, 0);    analogWrite(L1_PWM, -pwm1); }

//     if (pwm2 > 0) { analogWrite(R2_PWM, pwm2); analogWrite(L2_PWM, 0); }
//     else          { analogWrite(R2_PWM, 0);    analogWrite(L2_PWM, -pwm2); }


//     // targetTick = (targetRPM / 60.0) * PPR * (interval / 1000.0);
//     // ===== SERIAL PLOTTER (2 GARIS) =====
//     Serial.print(d1); Serial.print('\t');  // Motor 1
//     Serial.print(d2);                    // Motor 2
//     Serial.print("  |  ");
//     Serial.print(pwm1); 
//     Serial.print("  |  ");
//     Serial.println(pwm2);                    // Motor 2
    
//   }
// }


// void updateTargetFromSerial() {
//   static char buffer[16];
//   static uint8_t idx = 0;

//   while (Serial.available() > 0) {
//     char c = Serial.read();

//     // Cek jika karakter adalah akhir baris (Enter)
//     if (c == '\n' || c == '\r') {
//       if (idx > 0) { // Pastikan ada data di buffer
//         buffer[idx] = '\0'; // Akhiri string
//         int rpm = atoi(buffer);

//         // Update target
//         targetRPM = constrain(rpm, 0, 3000); 
//         targetTick = (targetRPM / 60.0) * PPR * (interval / 1000.0);

//         Serial.print("Target Baru: ");
//         Serial.print(targetRPM);
//         Serial.print(" RPM | Tick: ");
//         Serial.println(targetTick);

//         idx = 0; // Reset buffer untuk input berikutnya
//       }
//     } 
//     // Terima hanya angka
//     else if (isDigit(c) && idx < sizeof(buffer) - 1) {
//       buffer[idx++] = c;
//     }
//   }
// }

// // ================= ENCODER ISR =================
// void encoderISR1() {
//   int a = digitalRead(ENC1_A);
//   int b = digitalRead(ENC1_B);
//   int enc = (a << 1) | b;
//   int sum = (lastEnc1 << 2) | enc;

//   if (sum == 0b1101 || sum == 0b0100 || sum == 0b0010 || sum == 0b1011) encCount1++;
//   if (sum == 0b1110 || sum == 0b0111 || sum == 0b0001 || sum == 0b1000) encCount1--;

//   lastEnc1 = enc;
// }

// void encoderISR2() {
//   int a = digitalRead(ENC2_A);
//   int b = digitalRead(ENC2_B);
//   int enc = (a << 1) | b;
//   int sum = (lastEnc2 << 2) | enc;

//   if (sum == 0b1101 || sum == 0b0100 || sum == 0b0010 || sum == 0b1011) encCount2++;
//   if (sum == 0b1110 || sum == 0b0111 || sum == 0b0001 || sum == 0b1000) encCount2--;

//   lastEnc2 = enc;
// }

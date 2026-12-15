// /***************************************************
//  * KRAI 2026 - MECANUM SPEED PID CONTROL
//  * Board: STM32 (Updated Pinout)
//  * ESP32 Comm: Serial1 (Command '0'-'5')
//  ***************************************************/

// // ================= MOTOR PIN =================
// // Motor 1 (Front Left)
// #define R1_PWM PB14
// #define L1_PWM PB13
// #define R1_EN  PB11
// #define L1_EN  PB12
// #define ENC1_A PA2
// #define ENC1_B PA1

// // Motor 2 (Front Right)
// #define R2_PWM PE13
// #define L2_PWM PE14
// #define R2_EN  PE11
// #define L2_EN  PE12
// #define ENC2_A PA4
// #define ENC2_B PA3

// // Motor 3 (Rear Left)
// #define R3_PWM PB6
// #define L3_PWM PB7
// #define R3_EN  PD4
// #define L3_EN  PD5
// #define ENC3_A PA5
// #define ENC3_B PA6

// // Motor 4 (Rear Right)
// #define R4_PWM PB8
// #define L4_PWM PB9
// #define R4_EN  PE7
// #define L4_EN  PE8
// #define ENC4_A PA0
// #define ENC4_B PA7

// // ================= PARAMETER =================
// const int PPR = 514;
// const unsigned long interval = 50; // 50ms (20Hz)
// const int BASE_RPM = 100;

// // ================= GLOBAL VARIABLES =================
// volatile int targetRPM = 0;
// volatile float targetTick = 0;

// volatile long enc[4] = {0, 0, 0, 0};
// volatile int lastEnc[4] = {0, 0, 0, 0};
// long lastCount[4] = {0, 0, 0, 0};

// // PID Gains
// float Kp = 1.2;
// float Ki = 0.8;
// float Kd = 0.05;

// float err[4], lastErr[4], integ[4];
// int pwmOut[4] = {0, 0, 0, 0};
// int dir[4] = {0, 0, 0, 0}; 

// unsigned long lastTime = 0;

// // ================= SETUP =================
// void setup() {
//   Serial.begin(115200); // Debug ke PC
//   Serial1.begin(9600);  // Komunikasi ke ESP32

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

//   pinMode(ENC1_A, INPUT_PULLUP); pinMode(ENC1_B, INPUT_PULLUP);
//   pinMode(ENC2_A, INPUT_PULLUP); pinMode(ENC2_B, INPUT_PULLUP);
//   pinMode(ENC3_A, INPUT_PULLUP); pinMode(ENC3_B, INPUT_PULLUP);
//   pinMode(ENC4_A, INPUT_PULLUP); pinMode(ENC4_B, INPUT_PULLUP);

//   attachInterrupt(digitalPinToInterrupt(ENC1_A), isr1, CHANGE);
//   attachInterrupt(digitalPinToInterrupt(ENC1_B), isr1, CHANGE);
//   attachInterrupt(digitalPinToInterrupt(ENC2_A), isr2, CHANGE);
//   attachInterrupt(digitalPinToInterrupt(ENC2_B), isr2, CHANGE);
//   attachInterrupt(digitalPinToInterrupt(ENC3_A), isr3, CHANGE);
//   attachInterrupt(digitalPinToInterrupt(ENC3_B), isr3, CHANGE);
//   attachInterrupt(digitalPinToInterrupt(ENC4_A), isr4, CHANGE);
//   attachInterrupt(digitalPinToInterrupt(ENC4_B), isr4, CHANGE);

//   stopRobot();
//   Serial.println("SYSTEM READY - WAITING FOR ESP32");
// }

// // ================= MAIN LOOP =================
// void loop() {
//   updateDirectionFromSerial();

//   if (millis() - lastTime >= interval) {
//     lastTime = millis();

//     for (int i = 0; i < 4; i++) {
//       // Hitung selisih pulsa (Delta Tick)
//       long delta = enc[i] - lastCount[i];
//       lastCount[i] = enc[i];

//       // PID Calculation
//       float refTick = dir[i] * targetTick;
//       err[i] = refTick - delta;

//       integ[i] = constrain(integ[i] + err[i], -2000, 2000);

//       // Rumus PID Incremental
//       float out = (Kp * err[i]) + (Ki * integ[i]) + (Kd * (err[i] - lastErr[i]));
//       lastErr[i] = err[i];

//       // Update PWM secara bertahap
//       pwmOut[i] += (int)out;
//       pwmOut[i] = constrain(pwmOut[i], -255, 255);

//       applyPWM(i, pwmOut[i]);
//     }
    
//     // Debugging (Opsional)
//     // printDebug(); 
//   }
// }

// // ================= MOTOR CONTROL =================
// void applyPWM(int m, int pwm) {
//   int pwmR_pins[] = {R1_PWM, R2_PWM, R3_PWM, R4_PWM};
//   int pwmL_pins[] = {L1_PWM, L2_PWM, L3_PWM, L4_PWM};

//   if (pwm > 0) {
//     analogWrite(pwmR_pins[m], pwm);
//     analogWrite(pwmL_pins[m], 0);
//   } else if (pwm < 0) {
//     analogWrite(pwmR_pins[m], 0);
//     analogWrite(pwmL_pins[m], -pwm);
//   } else {
//     analogWrite(pwmR_pins[m], 0);
//     analogWrite(pwmL_pins[m], 0);
//   }
// }

// void updateTargetTick() {
//   // Menghitung target pulsa per interval (50ms)
//   targetTick = (targetRPM / 60.0) * PPR * (interval / 1000.0);
// }

// // ================= SERIAL COMMUNICATION =================
// void updateDirectionFromSerial() {
//   if (Serial1.available()) {
//     char c = Serial1.read();
//     switch (c) {
//       case '0': stopRobot();      break;
//       case '1': maju();           break;
//       case '2': geserKanan();     break;
//       case '3': geserKiri();      break;
//       case '4': diagonalKiri();   break;
//       case '5': diagonalKanan();  break;
//     }
//   }
// }

// // ================= MOVEMENTS =================
// void resetPID() {
//   for (int i = 0; i < 4; i++) {
//     integ[i] = 0;
//     lastErr[i] = 0;
//     pwmOut[i] = 0;
//   }
// }

// void stopRobot() {
//   targetRPM = 0;
//   updateTargetTick();
//   for (int i = 0; i < 4; i++) dir[i] = 0;
//   resetPID();
// }

// void maju() {
//   targetRPM = BASE_RPM;
//   updateTargetTick();
//   dir[0] = 1; dir[1] = 1; dir[2] = 1; dir[3] = 1;
// }

// void geserKanan() {
//   targetRPM = BASE_RPM;
//   updateTargetTick();
//   dir[0] = 1; dir[1] = -1; dir[2] = -1; dir[3] = 1;
// }

// void geserKiri() {
//   targetRPM = BASE_RPM;
//   updateTargetTick();
//   dir[0] = -1; dir[1] = 1; dir[2] = 1; dir[3] = -1;
// }

// void diagonalKiri() { 
//   targetRPM = BASE_RPM;
//   updateTargetTick(); 
//   dir[0] = 0; dir[1] = 1; dir[2] = 1; dir[3] = 0; 
// } 

// void diagonalKanan() { 
//   targetRPM = BASE_RPM; 
//   updateTargetTick(); 
//   dir[0] = 1; dir[1] = 0; dir[2] = 0; dir[3] = 1; 
// }

// // ================= ENCODER ISR =================
// void handleEnc(int i, int A, int B) {
//   int a = digitalRead(A);
//   int b = digitalRead(B);
//   int encNow = (a << 1) | b;
//   int sum = (lastEnc[i] << 2) | encNow;

//   if (sum == 0b1101 || sum == 0b0100 || sum == 0b0010 || sum == 0b1011) enc[i]++;
//   if (sum == 0b1110 || sum == 0b0111 || sum == 0b0001 || sum == 0b1000) enc[i]--;

//   lastEnc[i] = encNow;
// }

// void isr1() { handleEnc(0, ENC1_A, ENC1_B); }
// void isr2() { handleEnc(1, ENC2_A, ENC2_B); }
// void isr3() { handleEnc(2, ENC3_A, ENC3_B); }
// void isr4() { handleEnc(3, ENC4_A, ENC4_B); }

// void printDebug() {
//   Serial.print("T:"); Serial.print(targetTick);
//   Serial.print(" | E1:"); Serial.print(enc[0]);
//   Serial.print(" | P1:"); Serial.println(pwmOut[0]);
// }




///////////////////////////////////////////////////////////////////////////////////////////////////////////////
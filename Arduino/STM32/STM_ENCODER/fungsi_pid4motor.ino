// /***************************************************
//  *  4 MOTOR SPEED PID - LOW SPEED SYNC
//  *  Fokus: SAMAKAN KECEPATAN (ENCODER)
//  *  BUKAN SAMAKAN PWM
//  *  Riset KRAI 2026
//  ***************************************************/

// // ================= MOTOR PIN =================
// // Motor 1
// #define R1_PWM PB14
// #define L1_PWM PB13
// #define R1_EN  PB11
// #define L1_EN  PB12
// #define ENC1_A PA2
// #define ENC1_B PA1

// // Motor 2
// #define R2_PWM PE13
// #define L2_PWM PE14
// #define R2_EN  PE11
// #define L2_EN  PE12
// #define ENC2_A PA4
// #define ENC2_B PA3

// // Motor 3
// #define R3_PWM PB6
// #define L3_PWM PB7
// #define R3_EN  PD4
// #define L3_EN  PD5
// #define ENC3_A PA6
// #define ENC3_B PA5

// // Motor 4
// #define R4_PWM PB8
// #define L4_PWM PB9
// #define R4_EN  PE7
// #define L4_EN  PE8
// #define ENC4_A PA8
// #define ENC4_B PA7

// // ================= PARAMETER =================
// const int PPR = 514;
// const unsigned long interval = 50;   // 🔥 PENTING untuk RPM rendah

// volatile int targetRPM = 30;         // bisa pelan (20–50 RPM)
// volatile float targetTick = 0;

// // ================= ENCODER =================
// volatile long enc[4] = {0};
// volatile int lastEnc[4] = {0};
// long lastCount[4] = {0};

// // ================= PID =================
// float Kp = 1.2;
// float Ki = 0.6;
// float Kd = 0.02;

// float err[4], lastErr[4], integ[4];

// // ================= PWM =================
// int pwmOut[4] = {0};

// // ================= TIMER =================
// unsigned long lastTime = 0;

// // =================================================
// void setup() {
//   Serial.begin(115200);
//   Serial.println("4 MOTOR LOW SPEED PID READY");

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

//   updateTargetTick();
// }

// // =================================================
// void loop() {
//   updateTargetFromSerial();

//   if (millis() - lastTime >= interval) {
//     lastTime = millis();

//     Serial.print("ENC: ");

//     for (int i = 0; i < 4; i++) {
//       long delta = enc[i] - lastCount[i];
//       lastCount[i] = enc[i];

//       err[i] = targetTick - delta;
//       integ[i] += err[i];
//       integ[i] = constrain(integ[i], -2000, 2000);

//       float out = Kp * err[i]
//                 + Ki * integ[i]
//                 + Kd * (err[i] - lastErr[i]);

//       lastErr[i] = err[i];

//       pwmOut[i] += out;                 // 🔥 incremental PID
//       pwmOut[i] = constrain(pwmOut[i], -255, 255);

//       applyPWM(i, pwmOut[i]);

//       Serial.print(delta);
//       Serial.print('\t');
//     }

//     Serial.print("| PWM: ");
//     for (int i = 0; i < 4; i++) {
//       Serial.print(pwmOut[i]);
//       Serial.print('\t');
//     }
//     Serial.println();
//   }
// }

// // =================================================
// void applyPWM(int m, int pwm) {
//   int pwmR[] = {R1_PWM, R2_PWM, R3_PWM, R4_PWM};
//   int pwmL[] = {L1_PWM, L2_PWM, L3_PWM, L4_PWM};

//   if (pwm >= 0) {
//     analogWrite(pwmR[m], pwm);
//     analogWrite(pwmL[m], 0);
//   } else {
//     analogWrite(pwmR[m], 0);
//     analogWrite(pwmL[m], -pwm);
//   }
// }

// // =================================================
// void updateTargetTick() {
//   targetTick = (targetRPM / 60.0) * PPR * (interval / 1000.0);
// }

// void updateTargetFromSerial() {
//   static char buf[16];
//   static uint8_t idx = 0;

//   while (Serial.available()) {
//     char c = Serial.read();
//     if (c == '\n' || c == '\r') {
//       buf[idx] = 0;
//       targetRPM = constrain(atoi(buf), 0, 3000);
//       updateTargetTick();
//       idx = 0;
//     } else if (isDigit(c) && idx < 15) {
//       buf[idx++] = c;
//     }
//   }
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

// /***************************************************
//  *  TEST 4 MOTOR + ENCODER
//  *  GERAKAN BOLAK-BALIK HALUS + BACA ENCODER
//  *  Riset KRAI 2026
//  ***************************************************/

// // =================================================
// // ================= PIN MOTOR =====================
// // =================================================

// // ===== MOTOR 1 =====
// #define M1_R_PWM PB14   // TIM1
// #define M1_L_PWM PB13
// #define M1_R_EN  PB11
// #define M1_L_EN  PB12

// // ===== MOTOR 2 =====
// #define M2_R_PWM PE13   // TIM1
// #define M2_L_PWM PE14
// #define M2_R_EN  PE11
// #define M2_L_EN  PE12

// // ===== MOTOR 3 =====
// #define M3_R_PWM PB6    // TIM4_CH1
// #define M3_L_PWM PB7    // TIM4_CH2
// #define M3_R_EN  PD4
// #define M3_L_EN  PD5

// // ===== MOTOR 4 =====
// #define M4_R_PWM PB8    // TIM4_CH3
// #define M4_L_PWM PB9    // TIM4_CH4
// #define M4_R_EN  PE7
// #define M4_L_EN  PE8

// // =================================================
// // ================= PIN ENCODER ===================
// // =================================================

// // Motor 1
// #define ENC1_A PA1
// #define ENC1_B PA2

// // Motor 2
// #define ENC2_A PA3
// #define ENC2_B PA4

// // Motor 3
// #define ENC3_A PA5
// #define ENC3_B PA6

// // Motor 4
// #define ENC4_A PA7
// #define ENC4_B PA8

// // =================================================
// // ================= PARAMETER =====================
// // =================================================
// const int PWM_MAX     = 200;
// const int STEP        = 1;
// const int DELAY_RAMP  = 50;
// const int DELAY_HOLD  = 2000;

// // =================================================
// // ================= ENCODER TICK ==================
// // =================================================
// volatile long tick1 = 0;
// volatile long tick2 = 0;
// volatile long tick3 = 0;
// volatile long tick4 = 0;

// // =================================================
// // ================= SETUP =========================
// // =================================================
// void setup() {
//   Serial.begin();
//   Serial.println("=== TEST 4 MOTOR + ENCODER ===");

//   // ===== PINMODE MOTOR =====
//   pinMode(M1_R_PWM, OUTPUT); pinMode(M1_L_PWM, OUTPUT);
//   pinMode(M1_R_EN, OUTPUT);  pinMode(M1_L_EN, OUTPUT);

//   pinMode(M2_R_PWM, OUTPUT); pinMode(M2_L_PWM, OUTPUT);
//   pinMode(M2_R_EN, OUTPUT);  pinMode(M2_L_EN, OUTPUT);

//   pinMode(M3_R_PWM, OUTPUT); pinMode(M3_L_PWM, OUTPUT);
//   pinMode(M3_R_EN, OUTPUT);  pinMode(M3_L_EN, OUTPUT);

//   pinMode(M4_R_PWM, OUTPUT); pinMode(M4_L_PWM, OUTPUT);
//   pinMode(M4_R_EN, OUTPUT);  pinMode(M4_L_EN, OUTPUT);

//   // ===== ENABLE DRIVER =====
//   digitalWrite(M1_R_EN, HIGH); digitalWrite(M1_L_EN, HIGH);
//   digitalWrite(M2_R_EN, HIGH); digitalWrite(M2_L_EN, HIGH);
//   digitalWrite(M3_R_EN, HIGH); digitalWrite(M3_L_EN, HIGH);
//   digitalWrite(M4_R_EN, HIGH); digitalWrite(M4_L_EN, HIGH);

//   stopAll();

//   // ===== PINMODE ENCODER =====
//   pinMode(ENC1_A, INPUT_PULLUP); pinMode(ENC1_B, INPUT_PULLUP);
//   pinMode(ENC2_A, INPUT_PULLUP); pinMode(ENC2_B, INPUT_PULLUP);
//   pinMode(ENC3_A, INPUT_PULLUP); pinMode(ENC3_B, INPUT_PULLUP);
//   pinMode(ENC4_A, INPUT_PULLUP); pinMode(ENC4_B, INPUT_PULLUP);

//   // ===== INTERRUPT =====
//   attachInterrupt(digitalPinToInterrupt(ENC1_A), isrEnc1, RISING);
//   attachInterrupt(digitalPinToInterrupt(ENC2_A), isrEnc2, RISING);
//   attachInterrupt(digitalPinToInterrupt(ENC3_A), isrEnc3, RISING);
//   attachInterrupt(digitalPinToInterrupt(ENC4_A), isrEnc4, RISING);

//   Serial.println("SYSTEM READY");
// }

// // =================================================
// // ================= LOOP ==========================
// // =================================================
// void loop() {
//   static unsigned long lastPrint = 0;

//   // ===== TAMPILKAN ENCODER =====
//   if (millis() - lastPrint >= 200) {
//     lastPrint = millis();
//     Serial.print("M1: "); Serial.print(tick1);
//     Serial.print(" | M2: "); Serial.print(tick2);
//     Serial.print(" | M3: "); Serial.print(tick3);
//     Serial.print(" | M4: "); Serial.println(tick4);
//   }

//   // ===== MAJU =====
//   rampForward();
//   delay(DELAY_HOLD);

//   // ===== STOP HALUS =====
//   stopForward();

//   // ===== MUNDUR =====
//   rampBackward();
//   delay(DELAY_HOLD);

//   // ===== STOP HALUS =====
//   stopBackward();
// }

// // =================================================
// // ================= MOTOR FUNC ====================
// // =================================================
// void rampForward() {
//   for (int pwm = 0; pwm <= PWM_MAX; pwm += STEP) {
//     setForward(pwm);
//     delay(DELAY_RAMP);
//   }
// }

// void rampBackward() {
//   for (int pwm = 0; pwm <= PWM_MAX; pwm += STEP) {
//     setBackward(pwm);
//     delay(DELAY_RAMP);
//   }
// }

// void stopForward() {
//   for (int pwm = PWM_MAX; pwm >= 0; pwm -= STEP) {
//     setForward(pwm);
//     delay(DELAY_RAMP);
//   }
// }

// void stopBackward() {
//   for (int pwm = PWM_MAX; pwm >= 0; pwm -= STEP) {
//     setBackward(pwm);
//     delay(DELAY_RAMP);
//   }
// }

// void setForward(int pwm) {
//   analogWrite(M1_R_PWM, pwm); analogWrite(M1_L_PWM, 0);
//   analogWrite(M2_R_PWM, pwm); analogWrite(M2_L_PWM, 0);
//   analogWrite(M3_R_PWM, pwm); analogWrite(M3_L_PWM, 0);
//   analogWrite(M4_R_PWM, pwm); analogWrite(M4_L_PWM, 0);
// }

// void setBackward(int pwm) {
//   analogWrite(M1_R_PWM, 0); analogWrite(M1_L_PWM, pwm);
//   analogWrite(M2_R_PWM, 0); analogWrite(M2_L_PWM, pwm);
//   analogWrite(M3_R_PWM, 0); analogWrite(M3_L_PWM, pwm);
//   analogWrite(M4_R_PWM, 0); analogWrite(M4_L_PWM, pwm);
// }

// void stopAll() {
//   analogWrite(M1_R_PWM, 0); analogWrite(M1_L_PWM, 0);
//   analogWrite(M2_R_PWM, 0); analogWrite(M2_L_PWM, 0);
//   analogWrite(M3_R_PWM, 0); analogWrite(M3_L_PWM, 0);
//   analogWrite(M4_R_PWM, 0); analogWrite(M4_L_PWM, 0);
// }

// // =================================================
// // ================= ISR ENCODER ===================
// // =================================================
// void isrEnc1() { digitalRead(ENC1_B) ? tick1++ : tick1--; }
// void isrEnc2() { digitalRead(ENC2_B) ? tick2++ : tick2--; }
// void isrEnc3() { digitalRead(ENC3_B) ? tick3++ : tick3--; }
// void isrEnc4() { digitalRead(ENC4_B) ? tick4++ : tick4--; }

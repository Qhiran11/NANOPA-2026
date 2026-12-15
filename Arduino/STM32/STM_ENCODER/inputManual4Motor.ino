// /***************************************************
//  *  TEST 4 MOTOR BASIC (NO ENCODER, NO PID)
//  *  GERAKAN BOLAK-BALIK HALUS
//  *  Riset KRAI 2026
//  ***************************************************/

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

// // =============================
// const int PWM_MAX = 200;     // jangan 255 dulu
// const int STEP    = 1;
// const int DELAY_RAMP = 50;
// const int DELAY_HOLD = 2000;
// // =============================

// void setup() {
//   Serial.begin(115200);
//   Serial.println("=== TEST 4 MOTOR BOLAK-BALIK ===");

//   pinMode(M1_R_PWM, OUTPUT); pinMode(M1_L_PWM, OUTPUT);
//   pinMode(M1_R_EN, OUTPUT);  pinMode(M1_L_EN, OUTPUT);

//   pinMode(M2_R_PWM, OUTPUT); pinMode(M2_L_PWM, OUTPUT);
//   pinMode(M2_R_EN, OUTPUT);  pinMode(M2_L_EN, OUTPUT);

//   pinMode(M3_R_PWM, OUTPUT); pinMode(M3_L_PWM, OUTPUT);
//   pinMode(M3_R_EN, OUTPUT);  pinMode(M3_L_EN, OUTPUT);

//   pinMode(M4_R_PWM, OUTPUT); pinMode(M4_L_PWM, OUTPUT);
//   pinMode(M4_R_EN, OUTPUT);  pinMode(M4_L_EN, OUTPUT);

//   // Enable semua driver
//   digitalWrite(M1_R_EN, HIGH); digitalWrite(M1_L_EN, HIGH);
//   digitalWrite(M2_R_EN, HIGH); digitalWrite(M2_L_EN, HIGH);
//   digitalWrite(M3_R_EN, HIGH); digitalWrite(M3_L_EN, HIGH);
//   digitalWrite(M4_R_EN, HIGH); digitalWrite(M4_L_EN, HIGH);

//   stopAll();
//   Serial.println("ENABLE ON");
// }

// void loop() {
//   // ===== MAJU =====
//   Serial.println(">> MAJU");
//   rampForward();
//   delay(DELAY_HOLD);

//   // ===== berhenti pelan =====
//   Serial.println("== STOP ==");
//   stopAll1();

//   // ===== MUNDUR =====
//   Serial.println("<< MUNDUR");
//   rampBackward();
//   delay(DELAY_HOLD);
//   stopAll2();
// }

// // =============================
// // ===== FUNGSI MOTOR ==========
// // =============================

// void rampForward() {
//   for (int pwm = 0; pwm <= PWM_MAX; pwm += STEP) {
//     setForward(pwm);
//     delay(DELAY_RAMP);
//   }
// }

// void stopAll1(){
//   for (int pwm = PWM_MAX; pwm >= 0; pwm -= STEP) {
//     setForward(pwm);
//     delay(DELAY_RAMP);
//   }
// }

// void stopAll2(){
//   for (int pwm = PWM_MAX; pwm >= 0; pwm -= STEP) {
//     setBackward(pwm);
//     delay(DELAY_RAMP);
//   }
// }

// void rampBackward() {
//   for (int pwm = 0; pwm <= PWM_MAX; pwm += STEP) {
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





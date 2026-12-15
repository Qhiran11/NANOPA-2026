// /***************************************************
//  *  4 MOTOR MECANUM - DIRECT PWM (NO PID, NO ENCODER)
//  *  Riset KRAI 2026
//  ***************************************************/

// // ================= MOTOR PIN =================
// // Motor 1 (Front Left)
// #define R1_PWM PB14
// #define L1_PWM PB13
// #define R1_EN  PB11
// #define L1_EN  PB12

// // Motor 2 (Front Right)
// #define R2_PWM PE13
// #define L2_PWM PE14
// #define R2_EN  PE11
// #define L2_EN  PE12

// // Motor 3 (Rear Left)
// #define R3_PWM PB6
// #define L3_PWM PB7
// #define R3_EN  PD4
// #define L3_EN  PD5

// // Motor 4 (Rear Right)
// #define R4_PWM PB8
// #define L4_PWM PB9
// #define R4_EN  PE7
// #define L4_EN  PE8

// // ================= PARAMETER =================
// #define BASE_PWM 120   // kecepatan motor (0–255)

// // ================= SETUP =================
// void setup() {
//   Serial.begin(115200);
//   Serial1.begin(9600);
//   Serial.println("MECANUM DIRECT PWM READY");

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

//   maju();
// }

// // ================= LOOP =================
// void loop() {
//   if (!Serial1.available()) return;

//   char c = Serial1.read();
//   if (c == '0') stopRobot();
//   if (c == '1') maju();
//   if (c == '2') geserKanan();
//   if (c == '3') geserKiri();
//   if (c == '4') diagonalKiri();
//   if (c == '5') diagonalKanan();
// }

// // ================= MOTOR CONTROL =================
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

// // ================= GERAKAN =================
// void stopRobot() {
//   for (int i = 0; i < 4; i++) setMotor(i, 0);
// }

// void maju() {
//   setMotor(0,  BASE_PWM);
//   setMotor(1,  BASE_PWM);
//   setMotor(2,  BASE_PWM);
//   setMotor(3,  BASE_PWM);
// }

// void geserKanan() {
//   setMotor(0,  BASE_PWM);
//   setMotor(1, -BASE_PWM);
//   setMotor(2, -BASE_PWM);
//   setMotor(3,  BASE_PWM);
// }

// void geserKiri() {
//   setMotor(0, -BASE_PWM);
//   setMotor(1,  BASE_PWM);
//   setMotor(2,  BASE_PWM);
//   setMotor(3, -BASE_PWM);
// }

// void diagonalKiri() {
//   setMotor(0, 0);
//   setMotor(1, BASE_PWM);
//   setMotor(2, BASE_PWM);
//   setMotor(3, 0);
// }

// void diagonalKanan() {
//   setMotor(0, BASE_PWM);
//   setMotor(1, 0);
//   setMotor(2, 0);
//   setMotor(3, BASE_PWM);
// }

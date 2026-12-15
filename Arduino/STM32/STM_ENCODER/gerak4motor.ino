// /***************************************************
//  *  TEST BACA ENCODER 4 MOTOR
//  *  Quadrature Encoder (Interrupt)
//  *  Riset KRAI 2026
//  ***************************************************/

// // ===== ENCODER PIN =====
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

// // ===== VARIABEL TICK =====
// volatile long tick1 = 0;
// volatile long tick2 = 0;
// volatile long tick3 = 0;
// volatile long tick4 = 0;

// // ========================
// void setup() {
//   Serial.begin(115200);
//   Serial.println("=== TEST BACA ENCODER 4 MOTOR ===");

//   pinMode(ENC1_A, INPUT_PULLUP);
//   pinMode(ENC1_B, INPUT_PULLUP);

//   pinMode(ENC2_A, INPUT_PULLUP);
//   pinMode(ENC2_B, INPUT_PULLUP);

//   pinMode(ENC3_A, INPUT_PULLUP);
//   pinMode(ENC3_B, INPUT_PULLUP);

//   pinMode(ENC4_A, INPUT_PULLUP);
//   pinMode(ENC4_B, INPUT_PULLUP);

//   // ===== INTERRUPT =====
//   attachInterrupt(digitalPinToInterrupt(ENC1_A), isrEnc1, RISING);
//   attachInterrupt(digitalPinToInterrupt(ENC2_A), isrEnc2, RISING);
//   attachInterrupt(digitalPinToInterrupt(ENC3_A), isrEnc3, RISING);
//   attachInterrupt(digitalPinToInterrupt(ENC4_A), isrEnc4, RISING);
// }

// void loop() {
//   static unsigned long lastPrint = 0;

//   if (millis() - lastPrint >= 100) {
//     lastPrint = millis();

//     Serial.print("M1: "); Serial.print(tick1);
//     Serial.print(" | M2: "); Serial.print(tick2);
//     Serial.print(" | M3: "); Serial.print(tick3);
//     Serial.print(" | M4: "); Serial.println(tick4);
//   }
// }

// // ========================
// // ===== ISR ENCODER ======
// // ========================

// void isrEnc1() {
//   if (digitalRead(ENC1_B) == HIGH) tick1++;
//   else tick1--;
// }

// void isrEnc2() {
//   if (digitalRead(ENC2_B) == HIGH) tick2++;
//   else tick2--;
// }

// void isrEnc3() {
//   if (digitalRead(ENC3_B) == HIGH) tick3++;
//   else tick3--;
// }

// void isrEnc4() {
//   if (digitalRead(ENC4_B) == HIGH) tick4++;
//   else tick4--;
// }

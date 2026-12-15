// /*
//  * 4 Rotary Encoder Reader for STM32F4
//  * Menggunakan Interrupt (EXTI)
//  */

// // --- DEFINISI PIN (Pastikan Nomor Pin Unik!) ---
// // Encoder 1
// #define ENC1_A PA1
// #define ENC1_B PA0
// // Encoder 2
// #define ENC2_A PA3
// #define ENC2_B PA2
// // Encoder 3
// #define ENC3_A PA4
// #define ENC3_B PA5
// // Encoder 4
// #define ENC4_A PA7
// #define ENC4_B PA6

// // --- VARIABEL DATA (Volatile Wajib) ---
// volatile long enc1Val = 0;
// volatile long enc2Val = 0;
// volatile long enc3Val = 0;
// volatile long enc4Val = 0;

// // Variabel bantu untuk menyimpan state bit
// volatile int lastEncoded1 = 0, lastEncoded2 = 0, lastEncoded3 = 0, lastEncoded4 = 0;

// void setup() {
//   Serial.begin(115200);
//   while (!Serial);

//   // --- SETUP PIN MODE ---
//   pinMode(ENC1_A, INPUT_PULLUP); pinMode(ENC1_B, INPUT_PULLUP);
//   pinMode(ENC2_A, INPUT_PULLUP); pinMode(ENC2_B, INPUT_PULLUP);
//   pinMode(ENC3_A, INPUT_PULLUP); pinMode(ENC3_B, INPUT_PULLUP);
//   pinMode(ENC4_A, INPUT_PULLUP); pinMode(ENC4_B, INPUT_PULLUP);

//   // --- PASANG INTERRUPT ---
//   // Setiap encoder punya fungsi penanganan (ISR) masing-masing
//   attachInterrupt(digitalPinToInterrupt(ENC1_A), updateEnc1, CHANGE);
//   attachInterrupt(digitalPinToInterrupt(ENC1_B), updateEnc1, CHANGE);

//   attachInterrupt(digitalPinToInterrupt(ENC2_A), updateEnc2, CHANGE);
//   attachInterrupt(digitalPinToInterrupt(ENC2_B), updateEnc2, CHANGE);
  
//   attachInterrupt(digitalPinToInterrupt(ENC3_A), updateEnc3, CHANGE);
//   attachInterrupt(digitalPinToInterrupt(ENC3_B), updateEnc3, CHANGE);
  
//   attachInterrupt(digitalPinToInterrupt(ENC4_A), updateEnc4, CHANGE);
//   attachInterrupt(digitalPinToInterrupt(ENC4_B), updateEnc4, CHANGE);

//   Serial.println("4 Encoder Siap!");
// }

// void loop() {
//   // Kita print semua nilai setiap 100ms
//   // Gunakan 'static' agar variabel output ingat nilai terakhir
//   static long prev1=0, prev2=0, prev3=0, prev4=0;

//   // Cek apakah ada perubahan di SALAH SATU encoder
//   if (enc1Val != prev1 || enc2Val != prev2 || enc3Val != prev3 || enc4Val != prev4) {
    
//     // Update nilai pembanding
//     prev1 = enc1Val; prev2 = enc2Val; prev3 = enc3Val; prev4 = enc4Val;

//     // Tampilkan Data
//     Serial.print("E1:"); Serial.print(prev1);
//     Serial.print(" | E2:"); Serial.print(prev2);
//     Serial.print(" | E3:"); Serial.print(prev3);
//     Serial.print(" | E4:"); Serial.println(prev4);
//   }
  
//   delay(10); 
// }

// // ==========================================
// // FUNGSI INTERRUPT (ISR)
// // ==========================================

// // --- ISR ENCODER 1 ---
// void updateEnc1() {
//   int MSB = digitalRead(ENC1_A); int LSB = digitalRead(ENC1_B);
//   int encoded = (MSB << 1) | LSB;
//   int sum = (lastEncoded1 << 2) | encoded;
//   if(sum == 0b1101 || sum == 0b0100 || sum == 0b0010 || sum == 0b1011) enc1Val++;
//   if(sum == 0b1110 || sum == 0b0111 || sum == 0b0001 || sum == 0b1000) enc1Val--;
//   lastEncoded1 = encoded;
// }

// // --- ISR ENCODER 2 ---
// void updateEnc2() {
//   int MSB = digitalRead(ENC2_A); int LSB = digitalRead(ENC2_B);
//   int encoded = (MSB << 1) | LSB;
//   int sum = (lastEncoded2 << 2) | encoded;
//   if(sum == 0b1101 || sum == 0b0100 || sum == 0b0010 || sum == 0b1011) enc2Val++;
//   if(sum == 0b1110 || sum == 0b0111 || sum == 0b0001 || sum == 0b1000) enc2Val--;
//   lastEncoded2 = encoded;
// }

// // --- ISR ENCODER 3 ---
// void updateEnc3() {
//   int MSB = digitalRead(ENC3_A); int LSB = digitalRead(ENC3_B);
//   int encoded = (MSB << 1) | LSB;
//   int sum = (lastEncoded3 << 2) | encoded;
//   if(sum == 0b1101 || sum == 0b0100 || sum == 0b0010 || sum == 0b1011) enc3Val++;
//   if(sum == 0b1110 || sum == 0b0111 || sum == 0b0001 || sum == 0b1000) enc3Val--;
//   lastEncoded3 = encoded;
// }

// // --- ISR ENCODER 4 ---
// void updateEnc4() {
//   int MSB = digitalRead(ENC4_A); int LSB = digitalRead(ENC4_B);
//   int encoded = (MSB << 1) | LSB;
//   int sum = (lastEncoded4 << 2) | encoded;
//   if(sum == 0b1101 || sum == 0b0100 || sum == 0b0010 || sum == 0b1011) enc4Val++;
//   if(sum == 0b1110 || sum == 0b0111 || sum == 0b0001 || sum == 0b1000) enc4Val--;
//   lastEncoded4 = encoded;
// }
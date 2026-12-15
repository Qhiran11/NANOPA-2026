// // ==========================================
// //        KONFIGURASI STRUKTUR DATA
// // ==========================================

// // Struktur untuk Driver Motor BTS7960
// struct MotorDriver {
//   int r_pwm;   // Pin PWM Kanan
//   int l_pwm;   // Pin PWM Kiri
//   int r_en;    // Pin Enable Kanan
//   int l_en;    // Pin Enable Kiri
// };

// // Struktur untuk Encoder
// struct EncoderSensor {
//   int pin_clk;       // Pin A
//   int pin_dt;        // Pin B
//   volatile long pos; // Posisi hitungan
// };

// // --- [PENTING] FUNCTION PROTOTYPES ---
// // Ini ditambahkan agar Arduino tidak error "was not declared"
// void setupMotor(MotorDriver m);
// void driveMotor(MotorDriver m, int speed);

// // ==========================================
// //        KONFIGURASI PIN (MAPPING)
// // ==========================================

// // MOTOR 1 (Kanan Depan - Sesuai Data Anda)
// MotorDriver M1 = {PB13, PB14, PB11, PB12}; 
// EncoderSensor E1 = {PB6, PB7, 0};

// // MOTOR 2 (Kiri Depan - CONTOH PIN AMAN)
// // Ganti PB2/PC14 yang error dengan PA
// MotorDriver M2 = {PA8, PA9, PA10, PA15}; 
// EncoderSensor E2 = {PA0, PA1, 0};

// // MOTOR 3 (Kiri Belakang - CONTOH PIN AMAN)
// // Saya ganti PB2 yang error menjadi PB3
// MotorDriver M3 = {PB0, PB1, PB10, PB3}; 
// EncoderSensor E3 = {PB4, PB5, 0};

// // MOTOR 4 (Kanan Belakang - CONTOH PIN AMAN)
// MotorDriver M4 = {PA6, PA7, PA4, PA5}; 
// EncoderSensor E4 = {PB8, PB9, 0};

// // ==========================================
// //            INTERRUPT SERVICE ROUTINES
// // ==========================================

// void readEncoder1() {
//   if (digitalRead(E1.pin_dt) != digitalRead(E1.pin_clk)) { E1.pos++; } else { E1.pos--; }
// }
// void readEncoder2() {
//   if (digitalRead(E2.pin_dt) != digitalRead(E2.pin_clk)) { E2.pos++; } else { E2.pos--; }
// }
// void readEncoder3() {
//   if (digitalRead(E3.pin_dt) != digitalRead(E3.pin_clk)) { E3.pos++; } else { E3.pos--; }
// }
// void readEncoder4() {
//   if (digitalRead(E4.pin_dt) != digitalRead(E4.pin_clk)) { E4.pos++; } else { E4.pos--; }
// }

// // ==========================================
// //                  SETUP
// // ==========================================
// void setup() {
//   Serial.begin(115200);

//   // Setup Motor & Encoder 1
//   setupMotor(M1);
//   pinMode(E1.pin_clk, INPUT_PULLUP);
//   pinMode(E1.pin_dt, INPUT_PULLUP);
//   attachInterrupt(digitalPinToInterrupt(E1.pin_clk), readEncoder1, RISING);

//   // Setup Motor & Encoder 2
//   setupMotor(M2);
//   pinMode(E2.pin_clk, INPUT_PULLUP);
//   pinMode(E2.pin_dt, INPUT_PULLUP);
//   attachInterrupt(digitalPinToInterrupt(E2.pin_clk), readEncoder2, RISING);

//   // Setup Motor & Encoder 3
//   setupMotor(M3);
//   pinMode(E3.pin_clk, INPUT_PULLUP);
//   pinMode(E3.pin_dt, INPUT_PULLUP);
//   attachInterrupt(digitalPinToInterrupt(E3.pin_clk), readEncoder3, RISING);

//   // Setup Motor & Encoder 4
//   setupMotor(M4);
//   pinMode(E4.pin_clk, INPUT_PULLUP);
//   pinMode(E4.pin_dt, INPUT_PULLUP);
//   attachInterrupt(digitalPinToInterrupt(E4.pin_clk), readEncoder4, RISING);

//   Serial.println("Sistem 4 Motor + Encoder Siap!");
//   delay(1000);
// }

// // ==========================================
// //                   LOOP
// // ==========================================
// void loop() {
  
//   // Tes Semua Motor Maju Pelan
//   driveMotor(M1, 100);
//   driveMotor(M2, 100);
//   driveMotor(M3, 100);
//   driveMotor(M4, 100);

//   // Tampilkan Data Encoder setiap 500ms
//   static unsigned long lastPrint = 0;
//   if (millis() - lastPrint > 500) {
//     Serial.print("E1:"); Serial.print(E1.pos);
//     Serial.print(" | E2:"); Serial.print(E2.pos);
//     Serial.print(" | E3:"); Serial.print(E3.pos);
//     Serial.print(" | E4:"); Serial.println(E4.pos);
//     lastPrint = millis();
//   }
// }

// // ==========================================
// //           IMPLEMENTASI FUNGSI
// // ==========================================

// // Fungsi Setup Motor (Output & Enable)
// void setupMotor(MotorDriver m) {
//   pinMode(m.r_pwm, OUTPUT);
//   pinMode(m.l_pwm, OUTPUT);
//   pinMode(m.r_en, OUTPUT);
//   pinMode(m.l_en, OUTPUT);
  
//   // Aktifkan Driver (Enable HIGH)
//   digitalWrite(m.r_en, HIGH);
//   digitalWrite(m.l_en, HIGH);
// }

// // Fungsi Menggerakkan Motor
// void driveMotor(MotorDriver m, int speed) {
//   // Batasi speed -255 sampai 255
//   speed = constrain(speed, -255, 255);

//   if (speed > 0) { // Maju
//     analogWrite(m.r_pwm, speed);
//     analogWrite(m.l_pwm, 0);
//   } else if (speed < 0) { // Mundur
//     analogWrite(m.r_pwm, 0);
//     analogWrite(m.l_pwm, abs(speed)); 
//   } else { // Stop
//     analogWrite(m.r_pwm, 0);
//     analogWrite(m.l_pwm, 0);
//   }
// }
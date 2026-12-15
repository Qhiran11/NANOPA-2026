// // ==========================================
// // PROGRAM TESTER MANUAL SENSOR ULTRASONIK
// // ==========================================

// // 1. UBAH DUA ANGKA DI BAWAH INI UNTUK MENGUJI PIN
// // Coba gunakan kombinasi dari pin yang tersisa: 40, 42, 43, 44, 45, 46, A0, A1
// const int pinTrig = 18; 
// const int pinEcho = 19; 

// void setup() {
//   Serial.begin(115200);
//   Serial.println("=========================================");
//   Serial.println("MEMULAI TES MANUAL US-100");
//   Serial.print("Menguji Trig: "); Serial.print(pinTrig);
//   Serial.print(" | Echo: "); Serial.println(pinEcho);
//   Serial.println("=========================================");

//   pinMode(pinTrig, OUTPUT);
//   pinMode(pinEcho, INPUT);
// }

// void loop() {
//   // Pastikan pin Trig bersih
//   digitalWrite(pinTrig, LOW);
//   delayMicroseconds(2);
  
//   // Tembakkan sinyal ultrasonik 10 mikrodetik
//   digitalWrite(pinTrig, HIGH);
//   delayMicroseconds(10);
//   digitalWrite(pinTrig, LOW);
  
//   // Baca waktu pantulan (Timeout 25ms / sekitar jarak 4 meter)
//   long duration = pulseIn(pinEcho, HIGH);
  
//   // Kalkulasi dan cetak hasil
//   // if (duration == 0) {
//   //   Serial.println("Status: GAGAL / 0 cm (Cek kabel, sensor rusak, atau pin terbalik)");
//   // } else {
//     int jarak = duration * 0.0343 / 2;
//     Serial.print("Status: BERHASIL | Jarak Terbaca: ");
//     Serial.print(jarak);
//     Serial.println(" cm");
//   // }
  
//   delay(50); // Jeda pembacaan agar mudah dibaca di Serial Monitor
// }
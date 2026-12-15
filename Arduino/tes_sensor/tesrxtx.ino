// // ==========================================
// // TES MANUAL US-100 MODE UART (HARDWARE SERIAL)
// // Khusus Arduino Mega (Pin 18 & 19)
// // ==========================================

// void setup() {
//   // Inisialisasi Serial ke PC / Serial Monitor
//   Serial.begin(115200);  
  
//   // Inisialisasi Serial1 ke Sensor US-100 (Baudrate WAJIB 9600)
//   Serial1.begin(9600);   
  
//   Serial.println("=========================================");
//   Serial.println("MEMULAI TES US-100 MODE RX/TX (Serial1)");
//   Serial.println("Arduino Mega: Pin 18 (TX1) & 19 (RX1)");
//   Serial.println("Pastikan JUMPER di belakang sensor TERPASANG!");
//   Serial.println("=========================================");
// }

// void loop() {
//   // 1. Bersihkan sisa data/noise di buffer Serial1 sebelum meminta data baru
//   while(Serial1.available()) {
//     Serial1.read();
//   }
  
//   // 2. Kirim perintah 0x55 ke sensor untuk meminta data jarak
//   Serial1.write(0x55); 
  
//   // 3. Beri waktu sebentar agar sensor menembak dan membalas data
//   delay(50); 
  
//   // 4. Cek apakah ada 2 byte balasan dari sensor di Serial1
//   if (Serial1.available() >= 2) {
//     byte highByte = Serial1.read();
//     byte lowByte  = Serial1.read();
    
//     // 5. Kalkulasi penggabungan byte menjadi milimeter, lalu ubah ke centimeter
//     int jarak_mm = (highByte * 256) + lowByte;
//     float jarak_cm = jarak_mm / 10.0;
    
//     Serial.print("Status: BERHASIL | Jarak Terbaca: ");
//     Serial.print(jarak_cm);
//     Serial.println(" cm");
//   } else {
//     Serial.println("Status: GAGAL (Cek kabel Rx/Tx silang atau jumper belum terpasang!)");
//   }
  
//   // Jeda agar pembacaan di Serial Monitor tidak terlalu cepat
//   delay(50); 
// }
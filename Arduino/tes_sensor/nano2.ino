// #include <SoftwareSerial.h>
// #include <avr/wdt.h>


// // Deklarasi SoftwareSerial: RX = A0, TX = A1
// SoftwareSerial megaSerial(A1, A0);

// int b = 6;
// int a = 8;

// // Variabel penampung data dari Mega
// int16_t cmpsHeading = 0;
// int16_t s4 = 0, s7 = 0, s2 = 0, s5 = 0, s3 = 0, s1 = 0, s6 = 0;
// int8_t cmpsPitch = 0;

// // Array Data Pengiriman (17 int16_t -> 34 bytes)
// int16_t data_kirim[17] = {0};
// unsigned long lastComm = 0;

// void setup() {
//   Serial.begin(115200);     // Komunikasi ke PC / Serial Monitor
//   megaSerial.begin(9600);   // Terima data dari Arduino Mega
  
//   pinMode(a, INPUT_PULLUP);
//   pinMode(b, INPUT_PULLUP);
  
//   wdt_disable();
//   Serial.println("=== NANO DEBUG MODE START ===");
// }

// // Fungsi non-blocking untuk memecah data teks dari Arduino Mega
// void readDataFromMega() {
//   static char rxBuf[64];
//   static int rxIdx = 0;
  
//   while (megaSerial.available() > 0) {
//     char c = megaSerial.read();
//     if (c == '\n' || c == '\r') {
//       if (rxIdx > 0) {
//         rxBuf[rxIdx] = '\0'; // Null-terminate string
        
//         // --- TAMBAHAN DEBUGGING (CEK RAW DATA) ---
//         Serial.print("Data Masuk dari Mega: ");
//         Serial.println(rxBuf);
//         // -----------------------------------------

//         // Memecah CSV menggunakan strtok
//         char* token = strtok(rxBuf, ",");
//         if(token) cmpsHeading = atoi(token);
        
//         token = strtok(NULL, ","); if(token) s4 = atoi(token);
//         token = strtok(NULL, ","); if(token) s7 = atoi(token);
//         token = strtok(NULL, ","); if(token) s2 = atoi(token);
//         token = strtok(NULL, ","); if(token) s5 = atoi(token);
//         token = strtok(NULL, ","); if(token) s3 = atoi(token);
//         token = strtok(NULL, ","); if(token) s1 = atoi(token);
//         token = strtok(NULL, ","); if(token) s6 = atoi(token);
//         token = strtok(NULL, ","); if(token) cmpsPitch = atoi(token);
        
//         // --- TAMBAHAN DEBUGGING (CEK HASIL PARSING) ---
//         Serial.print("Hasil Parsing -> Heading:"); Serial.print(cmpsHeading);
//         Serial.print(" S4:"); Serial.print(s4);
//         Serial.print(" S7:"); Serial.print(s7);
//         Serial.print(" S2:"); Serial.print(s2);
//         Serial.print(" S5:"); Serial.print(s5);
//         Serial.print(" S3:"); Serial.print(s3);
//         Serial.print(" S1:"); Serial.print(s1);
//         Serial.print(" S6:"); Serial.print(s6);
//         Serial.print(" Pitch:"); Serial.println(cmpsPitch);
//         Serial.println("--------------------------------------------------");
//         // ----------------------------------------------

//         rxIdx = 0; // Reset index buffer
//       }
//     } else {
//       if (rxIdx < 60) {
//         rxBuf[rxIdx++] = c;
//       } else {
//         rxIdx = 0; // Reset buffer jika overflow
//       }
//     }
//   }
// }

// void loop() {
//   // 1. Baca data serial dari Arduino Mega secara kontinu
//   readDataFromMega();

//   // 2. Baca Tombol 
//   int valA = digitalRead(a);
//   int valB = digitalRead(b);

//   unsigned long currentMillis = millis();
//   if (currentMillis - lastComm >= 500) { // Diperlambat jadi 500ms agar Serial Monitor tidak spam
//     lastComm = currentMillis;

//     // Menampilkan status tombol ke Serial Monitor
//     Serial.print("Status Tombol -> Start (A): "); Serial.print(valA);
//     Serial.print(" | Reset (B): "); Serial.println(valB);
    
//     /* ========================================================
//     BLOK PENGIRIMAN BINER KE PYTHON DINONAKTIFKAN SEMENTARA
//     UNTUK DEBUGGING TEKS. JIKA DATA SUDAH BENAR, HAPUS TANDA 
//     KOMENTAR (/* dan * /) DI BAWAH INI UNTUK MENGAKTIFKAN KEMBALI
//     ========================================================
    
//     data_kirim[0] = cmpsHeading;
//     data_kirim[1] = s4;
//     data_kirim[2] = s7;
//     data_kirim[3] = s2;
//     data_kirim[4] = s5;
//     data_kirim[5] = valA; 
//     data_kirim[6] = valB; 
//     data_kirim[7] = s3;
//     data_kirim[8] = s1;
//     data_kirim[9] = s6;
//     data_kirim[10] = cmpsPitch;
    
//     byte calc_crc = 0;
//     byte* data_bytes = (byte*)data_kirim;
//     int payloadSize = 17 * sizeof(int16_t); // 34 byte

//     for (int i = 0; i < payloadSize; i++) {
//       calc_crc ^= data_bytes[i];
//     }

//     Serial.write(0xAA);
//     Serial.write(0x55);
//     Serial.write(data_bytes, payloadSize);
//     Serial.write(calc_crc);
//     Serial.write(0x0D);
//     Serial.write(0x0A);
//     */
//   }
// }
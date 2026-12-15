// // ESP32_Communication_Test.ino
// // Fokus: Menguji parsing data serial dari Flutter ke ESP32

// // --- DATA STRUCTURES ---
// int16_t targetSpeeds[12] = {0}; 
// unsigned long lastSerialTime = 0;
// unsigned long lastTelemetryTime = 0;

// // Buffer Serial Parsing State Machine
// byte rxBuffer[30];
// int rxIndex = 0;
// enum SerialState { HEADER1, HEADER2, DATA, CHECKSUM, END1, END2 };
// SerialState rxState = HEADER1;

// void setup() {
//   // Gunakan baudrate yang sama dengan Flutter
//   Serial.begin(115200);
//   delay(1000);
//   Serial.println("ESP32 Communication Test Ready...");
// }

// void loop() {
//   processSerial();

//   // Failsafe: Jika tidak ada data masuk selama 1 detik, reset target ke 0
//   if (millis() - lastSerialTime > 1000) {
//     for (int i = 0; i < 12; i++) targetSpeeds[i] = 0;
//   }

//   // Kirim balik Telemetry (Battery Status simulasi) tiap 100ms
//   if (millis() - lastTelemetryTime >= 100) {
//       sendTelemetry();
//       lastTelemetryTime = millis();
      
//       // OPTIONAL: Print ke Serial Monitor untuk Debugging (Hapus jika sudah lancar)
//       debugPrint(); 
//   }
// }

// void processSerial() {
//   while (Serial.available()) {
//     byte b = Serial.read();
    
//     switch (rxState) {
//       case HEADER1:
//         if (b == 0xAA) { rxState = HEADER2; rxIndex = 0; }
//         break;
//       case HEADER2:
//         if (b == 0x55) { rxState = DATA; }
//         else if (b == 0xAA) { rxState = HEADER2; } 
//         else { rxState = HEADER1; }
//         break;
//       case DATA:
//         rxBuffer[rxIndex++] = b;
//         if (rxIndex >= 24) { rxState = CHECKSUM; }
//         break;
//       case CHECKSUM:
//         rxBuffer[24] = b; 
//         rxState = END1;
//         break;
//       case END1:
//         if (b == 0x0D) { rxState = END2; }
//         else { rxState = HEADER1; }
//         break;
//       case END2:
//         if (b == 0x0A) { 
//           // Verifikasi XOR Checksum
//           byte calcXor = 0;
//           for (int i = 0; i < 24; i++) calcXor ^= rxBuffer[i];
          
//           if (calcXor == rxBuffer[24]) {
//              for(int i = 0; i < 12; i++) {
//                 targetSpeeds[i] = rxBuffer[i*2] | (rxBuffer[(i*2)+1] << 8);
//              }
//              lastSerialTime = millis(); 
//           }
//         }
//         rxState = HEADER1; 
//         break;
//     }
//   }
// }

// void sendTelemetry() {
//    int battVal = 1260; // Simulasi baterai 12.6V
//    byte pkt[7];
//    pkt[0] = 0xBB;
//    pkt[1] = 0x66;
//    pkt[2] = battVal & 0xFF;
//    pkt[3] = (battVal >> 8) & 0xFF;
//    pkt[4] = pkt[2] ^ pkt[3]; // Checksum
//    pkt[5] = 0x0D;
//    pkt[6] = 0x0A;
//    Serial.write(pkt, 7);
// }

// void debugPrint() {
//   // Menampilkan data motor pertama (M0) saja untuk memastikan data masuk
//   // Hapus fungsi ini saat melakukan pengujian kecepatan tinggi
//   if (targetSpeeds[0] != 0) {
//     // Gunakan Serial.printf jika di ESP32
//     // Serial.print("M0 Speed: "); Serial.println(targetSpeeds[0]);
//   }
// }
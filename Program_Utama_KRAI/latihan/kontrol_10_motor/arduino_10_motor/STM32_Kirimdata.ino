// // IRIS 2026 - Telemetry Dummy Generator
// unsigned long lastSend = 0;
// const int interval = 50; // 50ms = 20Hz

// void setup() {
//   Serial.begin(115200);
// }

// void loop() {
//   if (millis() - lastSend >= interval) {
//     lastSend = millis();
//     sendDummyTelemetry();
//   }
// }

// void sendDummyTelemetry() {
//   int16_t dummyData[12];
//   byte payload[24];
//   byte calcXor = 0;

//   // 1. Generate Data Dummy Random (-1000 sampai 1000)
//   for (int i = 0; i < 12; i++) {
//     dummyData[i] = random(-1000, 1001);
    
//     // 2. Pecah int16 ke 2 byte (Little Endian)
//     payload[i * 2]     = dummyData[i] & 0xFF;         // Low Byte
//     payload[i * 2 + 1] = (dummyData[i] >> 8) & 0xFF;  // High Byte
    
//     // 3. Hitung XOR Checksum dari data
//     calcXor ^= payload[i * 2];
//     calcXor ^= payload[i * 2 + 1];
//   }

//   // 4. Kirim Paket Lengkap
//   Serial.write(0xBB);          // Header 1
//   Serial.write(0x66);          // Header 2
//   Serial.write(payload, 24);   // Data (24 bytes)
//   Serial.write(calcXor);       // Checksum
//   Serial.write(0x0D);          // Footer 1 (\r)
//   Serial.write(0x0A);          // Footer 2 (\n)
// }
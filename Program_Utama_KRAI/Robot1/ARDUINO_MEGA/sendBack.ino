void kirimBalikKeESP() {
  byte status_kr = digitalRead(lm_kr);
  byte status_kn = digitalRead(lm_kn);
  Serial.print (status_kn);
  Serial.println (status_kr);
  
  // Buat checksum sederhana dengan XOR agar data aman dari noise
  byte checksumTX = status_kr ^ status_kn;
  
  // Format Paket TX: [Header1, Header2, Data1, Data2, Checksum, Trailer1, Trailer2]
  // Kita gunakan Header 0xBB dan 0x66 agar tidak tertukar dengan data masuk (0xAA 0x55)
  byte paketTX[7] = {
    0xBB,         // Header 1
    0x66,         // Header 2
    status_kr,    // Payload 1 (Sensor Kiri)
    status_kn,    // Payload 2 (Sensor Kanan)
    checksumTX,   // Checksum XOR
    0x0D,         // Trailer 1 (\r)
    0x0A          // Trailer 2 (\n)
  };
  
  // Kirim 7 byte data ke Serial2
  Serial2.write(paketTX, 7);
}
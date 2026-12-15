void Failsafe(){
    for (int i = 0; i < 17; i++){data_masuk[i] = 0;}
      // --- Monitoring ke Serial PC ---
    DEBUG_PRINT("Data dikirim (TX): ");
    for (int i = 0; i < 17; i++) {
      DEBUG_PRINT(data_masuk[i]);
      if (i < 16) DEBUG_PRINT(", ");
    }
    DEBUG_PRINTLN(); // Enter

    // 2. Kalkulasi Checksum & Persiapan Payload
    byte calc_crc = 0;
    byte* data_bytes = (byte*) data_masuk; 
    
    int payloadSize = 17 * sizeof(int16_t); // 34 byte payload
    
    for (int i = 0; i < payloadSize; i++) {
      calc_crc ^= data_bytes[i];
    }
    
    // 3. Kirim paket biner ke Arduino Mega via MySerial
    MySerial.write(0xAA);                  // Header 1
    MySerial.write(0x55);                  // Header 2
    MySerial.write(data_bytes, payloadSize); // Kirim 34 byte payload
    MySerial.write(calc_crc);              // Checksum
    MySerial.write(0x0D);                  // Trailer 1 (\r)
    MySerial.write(0x0A);                 // Trailer 2 (\n)

    failsafe = false;
}
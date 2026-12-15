void notify(); 

void setup() {
  Serial.begin(115200); 
  pinMode(pinLampu, OUTPUT);

  for (int i = 0; i < 2; i++) {
    pinMode(pinT[i], OUTPUT);
    pinMode(pinE[i], INPUT);
  }

  
  // Inisialisasi I2C untuk ESP32 (SDA, SCL)
  Wire.begin(22, 21);
  // Wire.begin(23, 22);
  
  // --- PING SENSOR CMPS ---
  Wire.beginTransmission(CMPS_ADDRESS);
  byte error_i2c = Wire.endTransmission();
  
  if (error_i2c == 0) {
    cmps_terdeteksi = true;
    DEBUG_PRINTLN("Sensor CMPS Terdeteksi! Menggunakan Mode PID Kompas.");
    
    // Mengambil data sudut pertama kali untuk mengunci posisi target awal di titik 0 derajat relatif
    Wire.beginTransmission(CMPS_ADDRESS);
    Wire.write(1); // Register data sudut 8-bit
    Wire.endTransmission();
    Wire.requestFrom(CMPS_ADDRESS, 1);
    
    if(Wire.available()) {
      float raw_start = map(Wire.read(), 0, 255, 0, 359);
      offset_angle = raw_start;
      first_read = false;
      
      // Karena posisi booting awal dijadikan acuan nol, target_angle otomatis dimulai dari 0
      target_angle = 0; 
      DEBUG_PRINT("[KALIBRASI] Arah 0 Derajat Relatif Diset Pada: ");
      DEBUG_PRINTLN(offset_angle);
    }
  } else {
    cmps_terdeteksi = false;
    DEBUG_PRINTLN("PERINGATAN: CMPS Tidak Ditemukan! Mengalihkan ke Kontrol Manual Penuh.");
    ESP.restart();
  }
  
  
  MySerial.begin(115200, SERIAL_8N1, RX_PIN, TX_PIN); // Memulai komunikasi Serial dengan Mega
  delay(100);
  Ps3.attach(notify);
  init_mac_address();
  
  DEBUG_PRINTLN("ESP32-S3 Ready. Menunggu koneksi Stick PS3...");
  data_masuk[9] = data_masuk[10] = data_masuk[11] = 1;
}

void loop() {
  // Hanya baca sensor jika saat setup tadi CMPS-nya berhasil di-ping
  if (cmps_terdeteksi && (millis() - timer_cmps > 50)) {
    Wire.beginTransmission(CMPS_ADDRESS);
    Wire.write(1); // Membaca register 1 (Sudut 0-255 untuk 0-359 derajat)
    Wire.endTransmission();
    
    Wire.requestFrom(CMPS_ADDRESS, 1);
    if (Wire.available()) {
      float raw_angle = map(Wire.read(), 0, 255, 0, 359);
      
      // Hitung selisih relatif terhadap sudut kalibrasi awal
      float sudut_relatif = raw_angle - offset_angle;
      
      // NORMALISASI KANAN/KIRI AGAR BERBASIS -180 HINGGA 180 DERAJAT
      if (sudut_relatif > 180) {
        sudut_relatif -= 360;
      } else if (sudut_relatif < -180) {
        sudut_relatif += 360;
      }
      
      current_angle = sudut_relatif;
    }
    Wire.beginTransmission(CMPS_ADDRESS);
    Wire.write(5); // Arahkan pointer ke Register 4 khusus Pitch
    Wire.endTransmission();
    
    Wire.requestFrom(CMPS_ADDRESS, 1);
    if (Wire.available()) {
      // Gunakan int8_t agar nilai negatif (menunduk/mendongak) terbaca benar
      int8_t raw_pitch = Wire.read(); 
      
      // Jika ingin menyimpannya ke variabel global, buat variabel 'current_pitch' di atas
      current_roll = raw_pitch;
      
      // Hapus tanda komentar di bawah ini jika ingin mengecek nilainya di Serial Monitor
      // DEBUG_PRINT("Pitch: "); DEBUG_PRINTLN(raw_pitch);
    }
    timer_cmps = millis();
  }

  change_controller();
  unsigned long currentMillis = millis();
  
  if (!Ps3.isConnected()) {
    if (failsafe) Failsafe();
    return;
  }
  failsafe = true;
  
  // Kirim Data Paket (Setiap 50ms)
  if (currentMillis - lastComm >= 50) {
    lastComm = currentMillis;

    // --- TAMBAHAN LOGIKA PENGECEKAN ---
    bool isDataValid = false; // Flag penanda apakah ada data bernilai selain 0
    // for (int i = 0; i < 17; i++) { // Cek index 0 sampai 16
    //   if (data_masuk[i] != 0) {
    //     isDataValid = true; // Ketemu minimal 1 data yang bukan 0
    //     break; // Hentikan loop karena sudah valid untuk dikirim
    //   }
    // }

    // Hanya kirim jika flag isDataValid bernilai true (ada data > 0 atau < 0)
    if (!isDataValid) {
      // DEBUG_PRINT("Current : "); DEBUG_PRINT(current_angle); DEBUG_PRINT(" | Target : "); DEBUG_PRINTLN(target_angle);

      // Kalkulasi Checksum & Persiapan Payload biner
      byte calc_crc = 0;
      byte* data_bytes = (byte*) data_masuk; 
      int payloadSize = 17 * sizeof(int16_t); // 34 byte payload
      
      for (int i = 0; i < payloadSize; i++) {
        calc_crc ^= data_bytes[i];
      }

      // Kirim paket biner ke Arduino Mega via MySerial
      MySerial.write(0xAA);                    // Header 1
      MySerial.write(0x55);                    // Header 2
      MySerial.write(data_bytes, payloadSize); // Kirim 34 byte payload
      MySerial.write(calc_crc);                // Checksum
      MySerial.write(0x0D);                    // Trailer 1 (\r)
      MySerial.write(0x0A);                    // Trailer 2 (\n)
    }
  }


  


  bacaBalasanMega();

  // Contoh penggunaan hasil:
  // DEBUG_PRINT("Kanan: "); DEBUG_PRINT(jarakKanan);
  // DEBUG_PRINT(" | Kiri: "); DEBUG_PRINTLN(jarakKiri);


  if (millis() > 5000) {
    
    if (millis() - waktu_terakhir_mega_hidup > BATAS_WAKTU_FREEZE) {
      DEBUG_PRINTLN("[FAILSAFE KRITIS] Mega Terdeteksi Freeze! Mengirim Sinyal Reset...");
      
      // Simulasikan penekanan "Tombol Kotak" untuk mengaktifkan Relay Reset
      digitalWrite(pinLampu, HIGH); 
      delay(500); // Tahan tombol/relay selama 200 milidetik agar Mega benar-benar mati
      digitalWrite(pinLampu, LOW); // Lepas kembali
      
      DEBUG_PRINTLN("[FAILSAFE KRITIS] Mega Sedang Booting Ulang...");
      
      // Beri Mega waktu 3 detik untuk hidup dan siap kembali 
      // sebelum ESP32 mulai mengecek status freeze lagi
      waktu_terakhir_mega_hidup = millis() + 3000; 
    }
  }
}


void bacaBalasanMega() {
  // Cek apakah ada data di buffer MySerial
  while (MySerial.available() > 0) {
    byte b = MySerial.read();

    switch (rxState) {
      case RX_WAIT_HEADER1:
        if (b == 0xBB) rxState = RX_WAIT_HEADER2;
        break;

      case RX_WAIT_HEADER2:
        if (b == 0x66) rxState = RX_WAIT_DATA1;
        else if (b != 0xBB) rxState = RX_WAIT_HEADER1;
        break;

      case RX_WAIT_DATA1:
        temp_kr = b;
        rxState = RX_WAIT_DATA2;
        break;

      case RX_WAIT_DATA2:
        temp_kn = b;
        rxState = RX_WAIT_CHECKSUM;
        break;

      case RX_WAIT_CHECKSUM:
        temp_checksum = b;
        rxState = RX_WAIT_TRAILER1;
        break;

      case RX_WAIT_TRAILER1:
        if (b == 0x0D) rxState = RX_WAIT_TRAILER2;
        else rxState = RX_WAIT_HEADER1; // Data corrupt
        break;

      case RX_WAIT_TRAILER2:
        if (b == 0x0A) {
          // Validasi Checksum XOR (Sama seperti logika di Mega)
          if ((temp_kr ^ temp_kn) == temp_checksum) {
            
            // Masukkan data valid ke variabel global
            status_kr_terima = temp_kr;
            status_kn_terima = temp_kn;
            

            waktu_terakhir_mega_hidup = millis();
            // Cek di Serial Monitor (Opsional)
            Serial.print("Balasan Mega -> Kiri: "); Serial.print(status_kr_terima);
            Serial.print(" | Kanan: "); Serial.println(status_kn_terima);
          }
        }
        // Ulangi untuk siklus baca berikutnya
        rxState = RX_WAIT_HEADER1;
        break;
    }
  }
}











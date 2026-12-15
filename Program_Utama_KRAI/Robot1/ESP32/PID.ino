void gerak_linear_pid(int lx, int ly) {
  
  // ==================== FILTER TOLERANSI JOYSTICK (DEADZONE) ====================
  // Jika digerakkan kuat ke Kiri/Kanan (> 90), abaikan sedikit gerakan Maju/Mundur (<= 20)
  if (abs(lx) > 90 && abs(ly) <= 50) {
    ly = 0;
  }
  // Jika digerakkan kuat ke Maju/Mundur (> 90), abaikan sedikit gerakan Kiri/Kanan (<= 20)
  else if (abs(ly) > 90 && abs(lx) <= 50) {
    lx = 0;
  }
  // ==============================================================================

  // 1. Konversi skala murni joystick (-128 s/d 128) menjadi skala basicSpeed saat ini
  // Kita buat terbalik pada sumbu ly jika perlu, tapi mengikuti nilai mentah bawaan Anda:
  int speed_y = map(ly, -128, 128, -basicSpeed, basicSpeed);
  int speed_x = map(lx, -128, 128, -basicSpeed, basicSpeed);

  // ==================== MODE 1: KONTROL MANUAL MURNI (CMPS TIDAK ADA) ====================
  if (!cmps_terdeteksi && current_roll < -4) {
    // Rumus Holonomic Drive tanpa intervensi kompas
    data_masuk[0] = constrain(speed_y - speed_x, -basicSpeed, basicSpeed);
    data_masuk[1] = constrain(speed_y + speed_x, -basicSpeed, basicSpeed);
    data_masuk[2] = constrain(-speed_y + speed_x, -basicSpeed, basicSpeed);
    data_masuk[3] = constrain(-speed_y - speed_x, -basicSpeed, basicSpeed);
    return; // Keluar dari fungsi
  }

  // ==================== MODE 2: TRANSLASI FLEKSIBEL + PID KOMPAS CMPS ====================
  // PID dihitung jika joystick ditekan cukup dalam
  if (abs(ly) >= 110 || abs(lx) >= 110) {
    error_pid = current_angle - target_angle;
    if (error_pid > 180)  error_pid -= 360;
    if (error_pid < -180) error_pid += 360;

    integral += error_pid;
    derivative = error_pid - prev_error;
    kor = (Kp * error_pid) + (Ki * integral) + (Kd * derivative);
    prev_error = error_pid;
  } else {
    // Jika stik digerakkan pelan atau dilepas, kunci sudut
    kor = 0; integral = 0; prev_error = 0;
    target_angle = current_angle; 
  }

  // --- EKSEKUSI ARAH HOLONOMIC 360 DERAJAT + KOREKSI ROTASI PID (- kor) ---
  // Robot bisa bergerak maju-serong dengan kecepatan bervariasi sesuai kemiringan stik analog Anda!
  data_masuk[0] = constrain(speed_y - speed_x - kor, -basicSpeed, basicSpeed);
  data_masuk[1] = constrain(speed_y + speed_x - kor, -basicSpeed, basicSpeed);
  data_masuk[2] = constrain(-speed_y + speed_x - kor, -basicSpeed, basicSpeed);
  data_masuk[3] = constrain(-speed_y - speed_x - kor, -basicSpeed, basicSpeed);

  // DEBUG_PRINT(data_masuk[0]);DEBUG_PRINT(data_masuk[1]);DEBUG_PRINT(data_masuk[2]);DEBUG_PRINTLN(data_masuk[3]);
}


bool putar_ke_sudut_blocking(float target) {
  if (!cmps_terdeteksi) return false;

  // --- NORMALISASI TARGET BARU (Wajib agar tidak berputar lewat jalur terjauh) ---
  if (target > 180)  target -= 360;
  if (target < -180) target += 360;

  unsigned long last_send = 0;
  float local_integral = 0;
  float local_prev_error = 0;

  DEBUG_PRINT("Sistem Mengunci: Berputar 90 derajat menuju target baru: ");
  DEBUG_PRINTLN(target);

  while (true) {
    // 1. Baca data internal CMPS
    Wire.beginTransmission(CMPS_ADDRESS);
    Wire.write(1);
    Wire.endTransmission();
    Wire.requestFrom(CMPS_ADDRESS, 1);
    
    if (Wire.available()) {
      float raw_angle = map(Wire.read(), 0, 255, 0, 359);
      float sudut_relatif = raw_angle - offset_angle;
      if (sudut_relatif > 180)       sudut_relatif -= 360;
      else if (sudut_relatif < -180) sudut_relatif += 360;
      
      current_angle = sudut_relatif;
    }

    // 2. Hitung deviasi jarak terdekat menuju target baru
    float error_lokal = current_angle - target;
    if (error_lokal > 180)  error_lokal -= 360;
    if (error_lokal < -180) error_lokal += 360;

    // 3. Jika sudah sampai, matikan motor dan break loop
    if (abs(error_lokal) <= 3) {
      data_masuk[0] = 0; data_masuk[1] = 0; data_masuk[2] = 0; data_masuk[3] = 0;
      kirim_paket_mega();
      break; 
    }

    // 4. Kalkulasi Daya Motor PID
    local_integral += error_lokal;
    float derivative_lokal = error_lokal - local_prev_error;
    float output_kor = (Kp * error_lokal) + (Ki * local_integral) + (Kd * derivative_lokal);
    local_prev_error = error_lokal;

    // Masukkan ke array motor sesuai speed_putar global Anda
    data_masuk[0] = constrain(-output_kor, -speed_putar, speed_putar);
    data_masuk[1] = constrain(-output_kor, -speed_putar, speed_putar);
    data_masuk[2] = constrain(-output_kor, -speed_putar, speed_putar);
    data_masuk[3] = constrain(-output_kor, -speed_putar, speed_putar);

    if (millis() - last_send >= 20) {
      last_send = millis();
      kirim_paket_mega();
    }
    delay(1);
  }

  // Kunci sudut baru pasca-rotasi sebagai jangkar target_angle translasi manual berikutnya
  target_angle = current_angle; 
  return true;
}



void kirim_paket_mega() {
  byte calc_crc = 0;
  byte* data_bytes = (byte*) data_masuk; 
  int payloadSize = 17 * sizeof(int16_t);
  
  for (int i = 0; i < payloadSize; i++) {
    calc_crc ^= data_bytes[i];
  }
  
  MySerial.write(0xAA);                  
  MySerial.write(0x55);                  
  MySerial.write(data_bytes, payloadSize); 
  MySerial.write(calc_crc);              
  MySerial.write(0x0D);                  
  MySerial.write(0x0A);                  
}
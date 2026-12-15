

void setupmotor() {
  pinMode(lm_kn, INPUT_PULLUP);
  pinMode(lm_kr, INPUT_PULLUP);
  for (int i = 0; i < 6; i++) {
    
    // Set pin Arah/PWM
    pinMode(PIN_PWM_R[i], OUTPUT); 
    pinMode(PIN_PWM_L[i], OUTPUT);
    
    // Pastikan motor mati saat awal menyala
    analogWrite(PIN_PWM_R[i], 0);
    analogWrite(PIN_PWM_L[i], 0);
  }

  for (int i = 0; i < 12; i++) {pinMode(PIN_ENB[i], OUTPUT); digitalWrite(PIN_ENB[i], HIGH);}
  for (int i = 0; i < 3; i++) {pinMode(relay_pin[i], OUTPUT); digitalWrite(relay_pin[i], HIGH);}
}



void loopmotor() {
  // Index 0 sampai 5 digunakan untuk 6 motor
  for (int i = 0; i < 4; i++) {
    setMotor(i, data_terima[i]);
  }

  setMotor(4, data_terima[12]);
  setMotor(5, data_terima[13]);

  for (int i = 0; i < 5; i++) {
    int indexData = 8 - i; // Menghasilkan urutan 8, 7, 6, 5
    setPcaMotor(i, data_terima[indexData]);
  }
  
}

// Fungsi untuk mematikan semua motor (Failsafe)
// Fungsi untuk mematikan semua motor (Failsafe)
void stopAllMotors() {
  // 1. Matikan motor 0 s/d 3
  for (int i = 0; i < 4; i++) {
    data_terima[i] = 0; 
    setMotor(i, 0);     
  }

  // 2. Matikan motor 4 & 5 (di luar loop agar tidak dipanggil berkali-kali)
  data_terima[12] = 0; setMotor(4, 0);
  data_terima[13] = 0; setMotor(5, 0);

  // 3. Matikan motor PCA
  for (int i = 0; i < 5; i++) {
    data_terima[8 - i] = 0;
    setPcaMotor(i, 0);
  }
}

// Fungsi untuk mengontrol 1 motor dengan rentang -255 s/d 255
void setMotor(int index, int16_t speed) {
  // Batasi nilai agar aman tidak melebihi PWM limit
  speed = constrain(speed, -255, 255);

  if (speed > 0) {
    // Putar Kanan/Maju
    analogWrite(PIN_PWM_R[index], speed);
    analogWrite(PIN_PWM_L[index], 0);
  } 
  else if (speed < 0) {
    // Putar Kiri/Mundur (gunakan abs() untuk mengubah nilai minus jadi positif)
    analogWrite(PIN_PWM_R[index], 0);
    analogWrite(PIN_PWM_L[index], abs(speed));
  } 
  else {
    // Berhenti
    analogWrite(PIN_PWM_R[index], 0);
    analogWrite(PIN_PWM_L[index], 0);
  }
}


void setPcaMotor(int index, int16_t speed) {
  // Catatan: Jika PCA Anda menggunakan 12-bit, maksimal nilainya 4095.
  // Sesuaikan nilai constrain dengan resolusi data_terima Anda (misal 255 atau 4095)
  // speed = constrain(speed, -4095, 4095); 

  if (speed > 0) {
    // Putar Kanan/Maju
    pca.setPWM(pcaChRight[index], 0, speed);
    pca.setPWM(pcaChLeft[index], 0, 0);
  } 
  else if (speed < 0) {
    // Putar Kiri/Mundur
    pca.setPWM(pcaChRight[index], 0, 0);
    pca.setPWM(pcaChLeft[index], 0, abs(speed));
  } 
  else {
    // Berhenti
    pca.setPWM(pcaChRight[index], 0, 0);
    pca.setPWM(pcaChLeft[index], 0, 0);
  }
}

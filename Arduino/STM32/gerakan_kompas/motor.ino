void setup_motor(){

  const int pwmR[] = {M1_R_PWM, M2_R_PWM, M3_R_PWM, M4_R_PWM};
  const int pwmL[] = {M1_L_PWM, M2_L_PWM, M3_L_PWM, M4_L_PWM};
  const int enR[]  = {M1_R_EN,  M2_R_EN,  M3_R_EN,  M4_R_EN};
  const int enL[]  = {M1_L_EN,  M2_L_EN,  M3_L_EN,  M4_L_EN};

  for (int i = 0; i < 4; i++) {
    pinMode(pwmR[i], OUTPUT);
    pinMode(pwmL[i], OUTPUT);
    pinMode(enR[i], OUTPUT);
    pinMode(enL[i], OUTPUT);
    digitalWrite(enR[i], HIGH);
    digitalWrite(enL[i], HIGH);
  }
}


void maju() {

  // 1. Baca kompas
  readCMPS12();

  // 2. Hitung PID berdasarkan bearing
  PID(0);

  // 3. Pastikan PWM aman
  int pwmKiri  = constrain(speedX, 0, PWM_MAX);
  int pwmKanan = constrain(speedY, 0, PWM_MAX);

  // ===============================
  // MOTOR MAJU (semua arah maju)
  // ===============================

  // Motor 1 (kanan depan)
  analogWrite(M1_R_PWM, pwmKanan);
  analogWrite(M1_L_PWM, 0);

  // Motor 2 (kiri depan)
  analogWrite(M2_R_PWM, pwmKiri);
  analogWrite(M2_L_PWM, 0);

  // Motor 3 (kanan belakang)
  analogWrite(M3_R_PWM, pwmKanan);
  analogWrite(M3_L_PWM, 0);

  // Motor 4 (kiri belakang)
  analogWrite(M4_R_PWM, pwmKiri);
  analogWrite(M4_L_PWM, 0);
}






void stop(){
  analogWrite(M2_R_PWM, 0);
  analogWrite(M3_R_PWM, 0);

  analogWrite(M2_L_PWM, 0);
  analogWrite(M3_L_PWM, 0);

  analogWrite(M4_L_PWM, 0);
  analogWrite(M1_L_PWM, 0);

  analogWrite(M4_R_PWM, 0);
  analogWrite(M1_R_PWM, 0);
  
}


void putar(int targetPutar) {
  // 1. Baca data kompas terbaru
  readCMPS12();

  // 2. Hitung error dan pidOutput (sesuai target angle)
  PID(targetPutar);

  // 3. Logika Rotasi:
  // Jika pidOutput positif, robot perlu berputar ke satu arah.
  // Jika negatif, ke arah sebaliknya.
  // Kita gunakan pidOutput langsung sebagai nilai PWM untuk rotasi.
  
  int pwmPutar = pidOutput;
  
  // Batasi kecepatan putar agar tidak terlalu agresif/pelan
  pwmPutar = constrain(pwmPutar, -150, 150); 

  if (pwmPutar > 0) {
    // BERPUTAR KE KANAN (Contoh: Kiri Maju, Kanan Mundur)
    // Motor Kiri (M2 & M4) Maju
    analogWrite(M1_R_PWM, abs(pwmPutar)); analogWrite(M1_L_PWM, 0);
    analogWrite(M3_R_PWM, abs(pwmPutar)); analogWrite(M3_L_PWM, 0);
    // Motor Kanan (M1 & M3) Mundur
    analogWrite(M2_R_PWM, 0); analogWrite(M2_L_PWM, abs(pwmPutar));
    analogWrite(M4_R_PWM, 0); analogWrite(M4_L_PWM, abs(pwmPutar));
  } 
  else {
    // BERPUTAR KE KIRI (Contoh: Kanan Maju, Kiri Mundur)
    // Motor Kiri (M2 & M4) Mundur
    analogWrite(M1_R_PWM, 0); analogWrite(M1_L_PWM, abs(pwmPutar));
    analogWrite(M3_R_PWM, 0); analogWrite(M3_L_PWM, abs(pwmPutar));
    // Motor Kanan (M1 & M3) Maju
    analogWrite(M2_R_PWM, abs(pwmPutar)); analogWrite(M2_L_PWM, 0);
    analogWrite(M4_R_PWM, abs(pwmPutar)); analogWrite(M4_L_PWM, 0);
  }
}

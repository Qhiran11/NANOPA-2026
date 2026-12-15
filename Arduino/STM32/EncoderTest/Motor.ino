void setupMotor(){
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

  // Set Motor 1 ke LOW agar bisa diputar manual (Freewheel)
  digitalWrite(enR[0], LOW);
  digitalWrite(enL[0], LOW);
}


/// untuk maju/mundur 
void gerakDenganEncoder() {

  static unsigned long lastTime = 0;
  unsigned long currentTime = millis();
  int dt = currentTime - lastTime;

  if (dt >= 20) {
    // 1. Hitung Kecepatan Motor 1 (SEKARANG JADI PATOKAN/SETPOINT)
    static long prevEncPatokan = 0;
    long currentEncPatokan = enc[0]; // Indeks 0 = Motor 1
    long setpointSpeed = currentEncPatokan - prevEncPatokan; 
    prevEncPatokan = currentEncPatokan;

    // 2. Loop untuk Motor 2, 3, dan 4 (Indeks 1, 2, 3)
    // i dimulai dari 1 karena indeks 0 adalah patokan
    for (int i = 1; i < 4; i++) { 
      static long prevEnc[4] = {0, 0, 0, 0}; 
      long currentEnc = enc[i];
      long actualSpeed = currentEnc - prevEnc[i];
      prevEnc[i] = currentEnc;

      // 3. Hitung Error Kecepatan
      float error = setpointSpeed - actualSpeed;
      
      // 4. Perhitungan PID
      errorI[i] += error;
      errorI[i] = constrain(errorI[i], -100, 100); 
      float dError = error - lastError[i];
      
      float output = (Kp * error) + (Ki * errorI[i]) + (Kd * dError);
      lastError[i] = error;

      // 5. Akumulasi PWM
      motorPWM[i] += (int)output;
      motorPWM[i] = constrain(motorPWM[i], -255, 255);

      // 6. Terapkan ke Motor
      applyMotorPWM(i, motorPWM[i]);
    }
    lastTime = currentTime;
  }
}

void applyMotorPWM(int motorIdx, int pwmValue) {
  int rPin, lPin;
  // Update: Sekarang mendukung indeks 0 sampai 3
  if (motorIdx == 0)      { rPin = M1_R_PWM; lPin = M1_L_PWM; }
  else if (motorIdx == 1) { rPin = M2_R_PWM; lPin = M2_L_PWM; }
  else if (motorIdx == 2) { rPin = M3_R_PWM; lPin = M3_L_PWM; }
  else if (motorIdx == 3) { rPin = M4_R_PWM; lPin = M4_L_PWM; }

  if (pwmValue < 0) {
    analogWrite(rPin, 0);
    analogWrite(lPin, abs(pwmValue));
  } else if (pwmValue > 0) {
    analogWrite(rPin, abs(pwmValue));
    analogWrite(lPin, 0);
  } else {
    analogWrite(rPin, 0);
    analogWrite(lPin, 0);
  }
}



void gerakDenganEncoder2() {

  int tempENC[4];
  static unsigned long lastTime = 0;
  unsigned long currentTime = millis();
  int dt = currentTime - lastTime;
  // noInterrupts();
  for (int i = 0; i < 4; i++)tempENC[i] = enc[i];
  tempENC[1] = tempENC[1] * -1;
  tempENC[2] = tempENC[2] * -1;
  // noInterrupts();

  if (dt >= 20) {
    // 1. Hitung Kecepatan Motor 1 (SEKARANG JADI PATOKAN/SETPOINT)
    static long prevEncPatokan = 0;
    long currentEncPatokan = tempENC[0]; // Indeks 0 = Motor 1
    long setpointSpeed = currentEncPatokan - prevEncPatokan; 
    prevEncPatokan = currentEncPatokan;

    // 2. Loop untuk Motor 2, 3, dan 4 (Indeks 1, 2, 3)
    // i dimulai dari 1 karena indeks 0 adalah patokan
    for (int i = 1; i < 4; i++) { 
      static long prevEnc[4] = {0, 0, 0, 0}; 
      long currentEnc = tempENC[i];
      long actualSpeed = currentEnc - prevEnc[i];
      prevEnc[i] = currentEnc;

      // 3. Hitung Error Kecepatan
      float error = setpointSpeed - actualSpeed;
      
      // 4. Perhitungan PID
      errorI[i] += error;
      errorI[i] = constrain(errorI[i], -100, 100); 
      float dError = error - lastError[i];
      
      float output = (Kp * error) + (Ki * errorI[i]) + (Kd * dError);
      lastError[i] = error;

      // 5. Akumulasi PWM
      motorPWM[i] += (int)output;
      motorPWM[i] = constrain(motorPWM[i], -255, 255);

      // 6. Terapkan ke Motor
      if (i ==3)applyMotorPWM(i, motorPWM[i]);
      else applyMotorPWM2(i, motorPWM[i]);
    }
    lastTime = currentTime;
  }
}

void applyMotorPWM2(int motorIdx, int pwmValue) {
  int rPin, lPin;
  // Update: Sekarang mendukung indeks 0 sampai 3
  if (motorIdx == 0)      { rPin = M1_R_PWM; lPin = M1_L_PWM; }
  else if (motorIdx == 1) { rPin = M2_R_PWM; lPin = M2_L_PWM; }
  else if (motorIdx == 2) { rPin = M3_R_PWM; lPin = M3_L_PWM; }
  else if (motorIdx == 3) { rPin = M4_R_PWM; lPin = M4_L_PWM; }

  if (pwmValue > 0) {
    analogWrite(rPin, 0);
    analogWrite(lPin, abs(pwmValue));
  } else if (pwmValue < 0) {
    analogWrite(rPin, abs(pwmValue));
    analogWrite(lPin, 0);
  } else {
    analogWrite(rPin, 0);
    analogWrite(lPin, 0);
  }
}




void EncoderSet(){
  pinMode(ENC1_A, INPUT_PULLUP); pinMode(ENC1_B, INPUT_PULLUP);
  pinMode(ENC2_A, INPUT_PULLUP); pinMode(ENC2_B, INPUT_PULLUP);
  pinMode(ENC3_A, INPUT_PULLUP); pinMode(ENC3_B, INPUT_PULLUP);
  pinMode(ENC4_A, INPUT_PULLUP); pinMode(ENC4_B, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(ENC1_A), isr1, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENC1_B), isr1, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENC2_A), isr2, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENC2_B), isr2, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENC3_A), isr3, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENC3_B), isr3, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENC4_A), isr4, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENC4_B), isr4, CHANGE);

}


void handleEnc(int i, int A, int B) {
  int a = digitalRead(A);
  int b = digitalRead(B);
  
  // Menggabungkan bit A dan B menjadi satu angka biner (00, 01, 10, atau 11)
  int encNow = (a << 1) | b;
  
  // Menggabungkan status sebelumnya dan status sekarang (4 bit)
  int sum = (lastEnc[i] << 2) | encNow;

  // Logika Quadrature: Cek perubahan state untuk menentukan tambah atau kurang
  if (sum == 0b1101 || sum == 0b0100 || sum == 0b0010 || sum == 0b1011) enc[i]++;
  if (sum == 0b1110 || sum == 0b0111 || sum == 0b0001 || sum == 0b1000) enc[i]--;
  
  lastEnc[i] = encNow;
}

// Handler khusus untuk masing-masing motor
void isr1() { handleEnc(0, ENC1_B, ENC1_A); }
void isr2() { handleEnc(1, ENC2_B, ENC2_A); }
void isr3() { handleEnc(2, ENC3_B, ENC3_A); }
void isr4() { handleEnc(3, ENC4_B, ENC4_A); }


// ================= FUNGSI SERIAL PRINT =================
void printEncoderData() {
  for (int i = 0; i < 4; i++){
    if (tempenc[i] != enc[i]){
        Serial.print("M1: ");
        Serial.print(enc[0]);
        Serial.print(" | M2: ");
        Serial.print(enc[1]);
        Serial.print(" | M3: ");
        Serial.print(enc[2]);
        Serial.print(" | M4: ");
        Serial.println(enc[3]);
        tempenc[i] = enc[i];
    }
  }

}


void resetNilaiEncoder(){
  for (int i = 0; i < 4; i++){
    tempenc[i] = enc[i] = 0;
  }
    Serial.print("M1: ");
    Serial.print(enc[0]);
    Serial.print(" | M2: ");
    Serial.print(enc[1]);
    Serial.print(" | M3: ");
    Serial.print(enc[2]);
    Serial.print(" | M4: ");
    Serial.println(enc[3]);

}







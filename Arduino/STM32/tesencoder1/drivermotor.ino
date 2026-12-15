// --- Definisi Pin (Sesuai Request Anda) ---
#define PIN_CLK    PA4   // Encoder A
#define PIN_DT     PA5  // Encoder B

#define R_PWM      PE9  // Kontrol PWM Putaran Kanan (Maju)
#define L_PWM      PE10  // Kontrol PWM Putaran Kiri (Mundur)
#define R_EN       PE7  // Enable Kanan
#define L_EN       PE8  // Enable Kiri

void setup() {
  Serial.begin(115200);

  // Set Mode Pin Motor sebagai OUTPUT
  pinMode(R_PWM, OUTPUT);
  pinMode(L_PWM, OUTPUT);
  pinMode(R_EN, OUTPUT);
  pinMode(L_EN, OUTPUT);

  // Set Mode Pin Encoder sebagai INPUT
  pinMode(PIN_CLK, INPUT_PULLUP);
  pinMode(PIN_DT, INPUT_PULLUP);

  // Mengaktifkan Driver (Enable harus HIGH agar motor bisa bergerak pada BTS7960)
  digitalWrite(R_EN, HIGH);
  digitalWrite(L_EN, HIGH);
  
  Serial.println("Sistem Motor Siap 24V");
}

void loop() {
  // --- Contoh Skenario Gerakan ---

  // 1. Maju (Kecepatan sedang: 100 dari 255)
  Serial.println("Motor Maju");
  motorMaju(100); 
  delay(2000); 

  // 2. Berhenti
  Serial.println("Motor Berhenti");
  motorStop();
  delay(1000);

  // 3. Mundur (Kecepatan penuh: 255 dari 255)
  Serial.println("Motor Mundur");
  motorMundur(255);
  delay(2000);

  // 4. Berhenti lagi
  Serial.println("Motor Berhenti");
  motorStop();
  delay(1000);
}

// --- Fungsi Kontrol Motor ---

// Fungsi untuk bergerak MAJU
void motorMaju(int speed) {
  // Batasi kecepatan antara 0 - 255
  speed = constrain(speed, 0, 255);
  
  analogWrite(R_PWM, speed); // Berikan PWM ke pin Kanan
  analogWrite(L_PWM, 0);     // Matikan PWM pin Kiri
}

// Fungsi untuk bergerak MUNDUR
void motorMundur(int speed) {
  // Batasi kecepatan antara 0 - 255
  speed = constrain(speed, 0, 255);
  
  analogWrite(R_PWM, 0);     // Matikan PWM pin Kanan
  analogWrite(L_PWM, speed); // Berikan PWM ke pin Kiri
}

// Fungsi untuk BERHENTI (Rem)
void motorStop() {
  analogWrite(R_PWM, 0);
  analogWrite(L_PWM, 0);
}
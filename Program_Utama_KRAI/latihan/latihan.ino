//   // --- Konfigurasi Pin 6 Motor ---
// // Menggunakan Array untuk efisiensi: [Motor 1, 2, 3, 4, 5, 6]
// const int PIN_ENB[]   = {30, 26, 24, 28, 32, 34};
// const int PIN_PWM_R[] = {7,  11, 13,  9,  3,  5};
// const int PIN_PWM_L[] = {6,  10, 12,  8,  2,  4};

// int firstRun = 1;

// void setup() {
//   Serial.begin(115200);
// }

// void loop() {
//   driver_motor(); 
// }

// // --- Fungsi Inisialisasi Pin ---
// void setup_pin_motor() {
//   for (int i = 0; i < 6; i++) {
//     pinMode(PIN_ENB[i], OUTPUT);
//     pinMode(PIN_PWM_R[i], OUTPUT);
//     pinMode(PIN_PWM_L[i], OUTPUT);

//     // Aktifkan semua Driver (High)
//     digitalWrite(PIN_ENB[i], HIGH);
//   }
  
//   Serial.println("Sistem 6 Motor Ready...");
//   Serial.println("Masukkan angka 0 s/d 255 (Maju) atau -1 s/d -255 (Mundur):");
// }

// // --- Fungsi Kendali Motor ---
// void driver_motor() {
//   if (firstRun == 1) {
//     setup_pin_motor();
//     firstRun = 0;
//   }

//   if (Serial.available() > 0) {
//     String input = Serial.readStringUntil('\n');
//     input.trim();

//     if (input.length() == 0) return;

//     int speed = input.toInt(); 
    
//     // MAJU (Input Positif 0 s/d 255)
//     if (speed >= 0 && speed <= 255) {
//       Serial.print("Maju Bersama - PWM : ");
//       Serial.println(speed);
      
//       for (int i = 0; i < 6; i++) {
//         analogWrite(PIN_PWM_R[i], 0);      // Matikan sisi Mundur
//         analogWrite(PIN_PWM_L[i], speed);  // Jalankan sisi Maju
//       }
//     }
//     // MUNDUR (Input Negatif -1 s/d -255)
//     else if (speed < 0 && speed >= -255) {
//       int positivePwm = speed * -1;
//       Serial.print("Mundur Bersama - PWM : ");
//       Serial.println(positivePwm);
      
//       for (int i = 0; i < 6; i++) {
//         analogWrite(PIN_PWM_R[i], positivePwm); // Jalankan sisi Mundur
//         analogWrite(PIN_PWM_L[i], 0);           // Matikan sisi Maju
//       }
//     }
//     else {
//       Serial.print("Input Error/Diluar Jangkauan: ");
//       Serial.println(speed);
//     }
//   }
// }


#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

// Inisialisasi PCA9685 (Alamat default 0x40)
Adafruit_PWMServoDriver pca = Adafruit_PWMServoDriver(0x40);

// --- Konfigurasi Pin Digital (Microcontroller) ---
// Index: [M1, M2, M3, M4, M5, M6, M7, M8]
const int PIN_ENB[] = {22, 35, 33, 31, 29, 27, 29, 27}; 

// --- Konfigurasi Channel PCA9685 ---
const int CH_PWM_R[] = {-1, -1, -1, -1, -1, -1, -1, -1};
// const int CH_PWM_L[] = {-1, -1, -1, -1, -1, -1, -1, -1};

// const int CH_PWM_R[] = {7, 5, 0, 2, 9, 11, 14, 12};
const int CH_PWM_L[] = {6, 4, 1, 3, 8, 10, 15, 13};

int firstRun = 1;

void setup() {
  Serial.begin(115200);
  
  pca.begin();
  pca.setPWMFreq(1600); // Frekuensi PWM standar untuk motor (bisa 50-1600Hz)
}

void loop() {
  driver_motor(); 
}

// --- Fungsi Inisialisasi Pin & Driver ---
void setup_pin_motor() {
  for (int i = 0; i < 8; i++) {
    pinMode(PIN_ENB[i], OUTPUT);
    digitalWrite(PIN_ENB[i], HIGH); // Aktifkan driver
    
    // Pastikan semua motor berhenti di awal
    pca.setPWM(CH_PWM_R[i], 0, 0);
    pca.setPWM(CH_PWM_L[i], 0, 0);
  }
  
  Serial.println("Sistem 8 Motor (PCA9685) Ready...");
  Serial.println("Input: 0 s/d 4095 (Maju) atau negatif untuk Mundur");
}

// --- Fungsi Kendali Motor ---
void driver_motor() {
  if (firstRun == 1) {
    setup_pin_motor();
    firstRun = 0;
  }

  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim();

    if (input.length() == 0) return;

    int speed = input.toInt(); 
    
    // PCA9685 menggunakan resolusi 12-bit (0 - 4095)
    // MAJU (Input Positif)
    // --- Logika Kendali dengan Mapping 0-255 ke 0-4095 ---
    
    // MAJU (Input 1 s/d 255)
    if (speed > 0 && speed <= 255) {
      // Konversi nilai 0-255 menjadi 0-4095 untuk PCA9685
      int pcaSpeed = map(speed, 0, 255, 0, 4095);
      
      Serial.print("Maju Bersama - Input: ");
      Serial.print(speed);
      Serial.print(" (PCA PWM: ");
      Serial.print(pcaSpeed);
      Serial.println(")");
      
      for (int i = 0; i < 8; i++) {
        setMotorSpeed(i, pcaSpeed, true);
      }
    }
    // MUNDUR (Input -1 s/d -255)
    else if (speed < 0 && speed >= -255) {
      int positiveInput = abs(speed);
      // Konversi nilai 0-255 menjadi 0-4095
      int pcaSpeed = map(positiveInput, 0, 255, 0, 4095);
      
      Serial.print("Mundur Bersama - Input: ");
      Serial.print(speed);
      Serial.print(" (PCA PWM: ");
      Serial.print(pcaSpeed);
      Serial.println(")");
      
      for (int i = 0; i < 8; i++) {
        setMotorSpeed(i, pcaSpeed, false);
      }
    }
    // BERHENTI (Input 0)
    else if (speed == 0) {
      Serial.println("Motor Berhenti (STOP)");
      for (int i = 0; i < 8; i++) {
        pca.setPWM(CH_PWM_R[i], 0, 0);
        pca.setPWM(CH_PWM_L[i], 0, 0);
      }
    }
    else {
      Serial.println("Input Error: Gunakan jangkauan -255 s/d 255");
    }
  }
}

// Fungsi pembantu untuk set PWM ke PCA9685
void setMotorSpeed(int motorIndex, int pwmVal, bool forward) {
  if (forward) {
    // PCA9685 setPWM(channel, on, off)
    pca.setPWM(CH_PWM_R[motorIndex], 0, 0);      // R Mati
    pca.setPWM(CH_PWM_L[motorIndex], 0, pwmVal); // L Jalan
  } else {
    pca.setPWM(CH_PWM_R[motorIndex], 0, pwmVal); // R Jalan
    pca.setPWM(CH_PWM_L[motorIndex], 0, 0);      // L Mati
  }
}
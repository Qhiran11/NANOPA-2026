// #include <Wire.h>
// #include <Adafruit_PWMServoDriver.h>

// // Inisialisasi PCA9685 (Alamat default 0x40)
// Adafruit_PWMServoDriver pca = Adafruit_PWMServoDriver(0x40);

// // --- Konfigurasi Pin Digital (Arduino Due) ---
// // Hanya Motor 1 dan Motor 8 yang diaktifkan
// const int PIN_ENB_M1 = 22; // Pin digital 1 ganti ke 22
// const int PIN_ENB_M8 = 23; // Digital 8 = 27

// // --- Konfigurasi Channel PCA9685 ---
// // Motor 1
// const int CH_M1_R = 7;
// const int CH_M1_L = 6;
// // Motor 8
// const int CH_M8_R = 12;
// const int CH_M8_L = 13;

// void setup() {
//   Serial.begin(115200);

//   pca.begin();
//   pca.setPWMFreq(200); // lebih stabil

//   pinMode(PIN_ENB_M1, OUTPUT);
//   pinMode(PIN_ENB_M8, OUTPUT);

//   digitalWrite(PIN_ENB_M1, LOW);
//   digitalWrite(PIN_ENB_M8, LOW);

//   stopAllMotors();

//   delay(500);

//   digitalWrite(PIN_ENB_M1, HIGH);
//   digitalWrite(PIN_ENB_M8, HIGH);
// }

// void loop() {
//   if (Serial.available() > 0) {
//     String input = Serial.readStringUntil('\n');
//     input.trim();

//     if (input.length() == 0) return;

//     int speed = input.toInt(); 
    
//     // MAJU (Input 1 s/d 255)
//     if (speed > 0 && speed <= 255) {
//       int pcaSpeed = map(speed, 0, 255, 0, 4095); // Mapping ke 12-bit PCA9685
//       Serial.print("Gerak Maju - PWM: "); Serial.println(pcaSpeed);
      
//       controlMotor(1, pcaSpeed, true);  // Motor 1 Maju
//       controlMotor(8, pcaSpeed, true);  // Motor 8 Maju
//     }
//     // MUNDUR (Input -1 s/d -255)
//     else if (speed < 0 && speed >= -255) {
//       int pcaSpeed = map(abs(speed), 0, 255, 0, 4095);
//       Serial.print("Gerak Mundur - PWM: "); Serial.println(pcaSpeed);
      
//       controlMotor(1, pcaSpeed, false); // Motor 1 Mundur
//       controlMotor(8, pcaSpeed, false); // Motor 8 Mundur
//     }
//     // BERHENTI (Input 0)
//     else if (speed == 0) {
//       Serial.println("Motor STOP");
//       stopAllMotors();
//     }
//     else {
//       Serial.println("Input Error: Gunakan rentang -255 s/d 255");
//     }
//   }
// }

// // Fungsi bantu untuk mengontrol arah dan kecepatan per motor
// void controlMotor(int motorNum, int pwmVal, bool forward) {
//   int chR, chL;

//   // Tentukan channel berdasarkan nomor motor
//   if (motorNum == 1) {
//     chR = CH_M1_R; chL = CH_M1_L;
//   } else if (motorNum == 8) {
//     chR = CH_M8_R; chL = CH_M8_L;
//   } else {
//     return; // Keluar jika bukan motor 1 atau 8
//   }

//   if (forward) {
//     // Logika Maju
//     pca.setPWM(chR, 0, 0);      // Channel R Mati
//     pca.setPWM(chL, 0, pwmVal); // Channel L Jalan
//   } else {
//     // Logika Mundur
//     pca.setPWM(chR, 0, pwmVal); // Channel R Jalan
//     pca.setPWM(chL, 0, 0);      // Channel L Mati
//   }
// }

// void stopAllMotors() {
//   pca.setPWM(CH_M1_R, 0, 0);
//   pca.setPWM(CH_M1_L, 0, 0);
//   pca.setPWM(CH_M8_R, 0, 0);
//   pca.setPWM(CH_M8_L, 0, 0);
// }
// #define NUM_TARGET_SENSORS 6
// #define FILTER_SIZE 5
// #define MAX_DELTA_CM 15    
// #define MAX_REJECT_COUNT 3 

// // Daftar pin yang tersedia sesuai konfigurasi Anda
// const int pinPool[] = {28, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, A0, A1};
// const int numPins = sizeof(pinPool) / sizeof(pinPool[0]);

// // Variabel untuk menyimpan hasil pencarian pin
// int foundTrig[NUM_TARGET_SENSORS];
// int foundEcho[NUM_TARGET_SENSORS];
// bool pinUsed[numPins] = {false};
// int sensorsFound = 0;
// bool calibrationDone = false;

// // Variabel untuk Filter
// int history[NUM_TARGET_SENSORS][FILTER_SIZE]; 
// unsigned long lastUltra = 0;
// uint8_t current_sensor = 0;

// // =======================================================
// // FUNGSI FILTER 
// // =======================================================
// int getFiltered(uint8_t idx, int newVal) {
//   static uint8_t pos[NUM_TARGET_SENSORS] = {0};
//   history[idx][pos[idx]] = newVal;
//   pos[idx] = (pos[idx] + 1) % FILTER_SIZE;

//   int temp[FILTER_SIZE];
//   for (int i = 0; i < FILTER_SIZE; i++) temp[i] = history[idx][i];

//   // Algoritma Bubble Sort
//   for (int i = 0; i < FILTER_SIZE - 1; i++) {
//     for (int j = i + 1; j < FILTER_SIZE; j++) {
//       if (temp[j] < temp[i]) {
//         int t = temp[i];
//         temp[i] = temp[j];
//         temp[j] = t;
//       }
//     }
//   }
//   return temp[FILTER_SIZE / 2]; 
// }

// int getRobustDistance(uint8_t idx, int newVal) {
//   static int lastValid[NUM_TARGET_SENSORS] = {0};
//   static int rejectCount[NUM_TARGET_SENSORS] = {0};

//   if (lastValid[idx] == 0 || newVal <= 0) {
//     lastValid[idx] = newVal > 0 ? newVal : lastValid[idx];
//     return getFiltered(idx, newVal); 
//   }

//   if (abs(newVal - lastValid[idx]) > MAX_DELTA_CM) {
//     rejectCount[idx]++;
//     if (rejectCount[idx] < MAX_REJECT_COUNT) {
//       return getFiltered(idx, lastValid[idx]);
//     }
//   }

//   rejectCount[idx] = 0;
//   lastValid[idx] = newVal;
//   return getFiltered(idx, newVal);
// }

// // =======================================================
// // SETUP AWAL
// // =======================================================
// void setup() {
//   Serial.begin(115200); // Komunikasi ke PC
//   Serial1.begin(9600);  // Komunikasi ke US-100 UART (Pin 18 TX1, Pin 19 RX1)

//   Serial.println("=========================================");
//   Serial.println("MEMULAI KALIBRASI BRUTE-FORCE US-100 & TES UART");
//   Serial.println("Mohon hadapkan sensor ke area kosong (20cm - 150cm)");
//   Serial.println("Pastikan JUMPER di belakang sensor S7 (UART) TERPASANG!");
//   Serial.println("=========================================");

//   // Jadikan semua pin di pool sebagai INPUT terlebih dahulu demi keamanan arus
//   for(int i = 0; i < numPins; i++) {
//     pinMode(pinPool[i], INPUT);
//   }
// }

// // =======================================================
// // LOOP UTAMA
// // =======================================================
// void loop() {
//   if (!calibrationDone) {
//     runCalibration();
//   } else {
//     runSensorReadings();
//   }
// }

// // =======================================================
// // ALGORITMA PENCARIAN PIN (BRUTE-FORCE)
// // =======================================================
// void runCalibration() {
//   for (int i = 0; i < numPins; i++) {
//     if (pinUsed[i]) continue; 

//     for (int j = 0; j < numPins; j++) {
//       if (i == j || pinUsed[j]) continue; 

//       int testTrig = pinPool[i];
//       int testEcho = pinPool[j];

//       long dist = testSensor(testTrig, testEcho);

//       if (dist > 2 && dist < 300) { 
//         delay(50); 
//         long dist2 = testSensor(testTrig, testEcho);
        
//         if (dist2 > 2 && dist2 < 300) {
//           foundTrig[sensorsFound] = testTrig;
//           foundEcho[sensorsFound] = testEcho;
          
//           pinUsed[i] = true;
//           pinUsed[j] = true;
//           sensorsFound++;

//           Serial.print("[INFO] Sensor ke-"); Serial.print(sensorsFound);
//           Serial.print(" Ditemukan! -> Trig: "); Serial.print(testTrig);
//           Serial.print(", Echo: "); Serial.println(testEcho);

//           if (sensorsFound >= NUM_TARGET_SENSORS) {
//             Serial.println("=========================================");
//             Serial.print("KALIBRASI SELESAI. ");
//             Serial.print(NUM_TARGET_SENSORS);
//             Serial.println(" SENSOR TRIGGER/ECHO TERIDENTIFIKASI.");
//             Serial.println("SENSOR S7 (UART) DIAKTIFKAN DI SERIAL1.");
            
//             // Set permanen pinMode untuk mode pembacaan jarak
//             for (int k = 0; k < NUM_TARGET_SENSORS; k++) {
//               pinMode(foundTrig[k], OUTPUT);
//               pinMode(foundEcho[k], INPUT);
//             }

//             Serial.println("Beralih ke mode pembacaan jarak dalam 3 detik...");
//             Serial.println("=========================================");
//             calibrationDone = true;
//             delay(3000);
//             return; 
//           }
//           break; 
//         }
//       }
//     }
//   }

//   if (!calibrationDone) {
//     Serial.print("[WARNING] Pemindaian selesai, baru ditemukan "); 
//     Serial.print(sensorsFound); Serial.println(" sensor.");
//     Serial.println("Mencoba memindai ulang pin yang tersisa dalam 3 detik...");
//     delay(3000);
//   }
// }

// long testSensor(int trig, int echo) {
//   pinMode(trig, OUTPUT);
//   pinMode(echo, INPUT);
  
//   digitalWrite(trig, LOW);
//   delayMicroseconds(2);
//   digitalWrite(trig, HIGH);
//   delayMicroseconds(10);
//   digitalWrite(trig, LOW);
  
//   long duration = pulseIn(echo, HIGH, 25000); 
  
//   pinMode(trig, INPUT); 
  
//   if (duration == 0) return 0;
//   return duration * 0.0343 / 2;
// }

// // =======================================================
// // FUNGSI PEMBACAAN SENSOR UART (S7)
// // =======================================================
// float readSensorS7_UART() {
//   // Bersihkan buffer
//   while(Serial1.available()) {
//     Serial1.read();
//   }
  
//   // Minta data
//   Serial1.write(0x55); 
  
//   // Tunggu balasan dengan timeout singkat agar tidak memblokir program (max 30ms)
//   unsigned long startWait = millis();
//   while(Serial1.available() < 2 && millis() - startWait < 30) {
//     // Menunggu...
//   }
  
//   // Jika data tersedia
//   if (Serial1.available() >= 2) {
//     byte highByte = Serial1.read();
//     byte lowByte  = Serial1.read();
//     int jarak_mm = (highByte * 256) + lowByte;
//     return jarak_mm / 10.0; // Return dalam cm
//   }
  
//   return -1.0; // Kode error jika sensor gagal membalas
// }

// // =======================================================
// // MODE PEMBACAAN NORMAL
// // =======================================================
// void runSensorReadings() {
//   unsigned long currentMillis = millis();

//   if (currentMillis - lastUltra >= 15) {
//     lastUltra = currentMillis;

//     // 1. Baca Sensor Trigger/Echo (S1 - S6)
//     int activeTrig = foundTrig[current_sensor];
//     int activeEcho = foundEcho[current_sensor];

//     digitalWrite(activeTrig, LOW);
//     delayMicroseconds(2);
//     digitalWrite(activeTrig, HIGH);
//     delayMicroseconds(10);
//     digitalWrite(activeTrig, LOW);

//     long duration = pulseIn(activeEcho, HIGH, 30000);
//     int jarak = duration * 0.0343 / 2;
    
//     int jarakValid = getRobustDistance(current_sensor, jarak);

//     Serial.print("S"); Serial.print(current_sensor + 1); Serial.print(":");
//     Serial.print(jarakValid); Serial.print("cm  ");

//     // Geser ke sensor berikutnya
//     current_sensor = (current_sensor + 1) % NUM_TARGET_SENSORS; 
    
//     // 2. Jika siklus S1-S6 selesai, baca dan print S7 (UART) lalu pindah baris
//     if (current_sensor == 0) {
//       float jarakS7 = readSensorS7_UART();
      
//       Serial.print("S7:");
//       if (jarakS7 >= 0) {
//         Serial.print(jarakS7, 1); // Print dengan 1 angka di belakang koma
//         Serial.print("cm");
//       } else {
//         Serial.print("ERR"); // Print error jika kabel rx/tx bermasalah
//       }
      
//       Serial.println(); // Enter untuk siklus pembacaan berikutnya
//     }
//   }
// }
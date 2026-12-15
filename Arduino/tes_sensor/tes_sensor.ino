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

// // Variabel untuk Filter (Sesuai fungsi Anda)
// int history[NUM_TARGET_SENSORS][FILTER_SIZE]; 
// unsigned long lastUltra = 0;
// uint8_t current_sensor = 0;

// // =======================================================
// // FUNGSI FILTER (Diadaptasi untuk 7 Sensor)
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
//   Serial.begin(115200);
//   Serial.println("=========================================");
//   Serial.println("MEMULAI KALIBRASI BRUTE-FORCE US-100");
//   Serial.println("Mohon hadapkan sensor ke area kosong (20cm - 150cm)");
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
//     if (pinUsed[i]) continue; // Lewati jika pin sudah jadi milik sensor lain

//     for (int j = 0; j < numPins; j++) {
//       if (i == j || pinUsed[j]) continue; // Trig dan Echo tidak boleh sama/sudah dipakai

//       int testTrig = pinPool[i];
//       int testEcho = pinPool[j];

//       // Tes kombinasi pin ini
//       long dist = testSensor(testTrig, testEcho);

//       // Jika jarak rasional (bukan 0 dan bukan noise terlalu jauh)
//       if (dist > 2 && dist < 300) { 
//         delay(50); // Tunggu sebentar untuk memvalidasi ulang (menghindari pantulan palsu)
//         long dist2 = testSensor(testTrig, testEcho);
        
//         // Verifikasi dua kali pembacaan berhasil
//         if (dist2 > 2 && dist2 < 300) {
//           foundTrig[sensorsFound] = testTrig;
//           foundEcho[sensorsFound] = testEcho;
          
//           pinUsed[i] = true;
//           pinUsed[j] = true;
//           sensorsFound++;

//           Serial.print("[INFO] Sensor ke-"); Serial.print(sensorsFound);
//           Serial.print(" Ditemukan! -> Trig: "); Serial.print(testTrig);
//           Serial.print(", Echo: "); Serial.println(testEcho);

//           // Jika semua sensor sudah ketemu
//           // Jika semua sensor sudah ketemu
//           if (sensorsFound >= NUM_TARGET_SENSORS) {
//             Serial.println("=========================================");
//             Serial.print("KALIBRASI SELESAI. ");
//             Serial.print(NUM_TARGET_SENSORS);
//             Serial.println(" SENSOR TERIDENTIFIKASI.");
            
//             // ===== TAMBAHKAN KODE INI =====
//             // Set permanen pinMode untuk mode pembacaan jarak
//             for (int k = 0; k < NUM_TARGET_SENSORS; k++) {
//               pinMode(foundTrig[k], OUTPUT);
//               pinMode(foundEcho[k], INPUT);
//             }
//             // ==============================

//             Serial.println("Beralih ke mode pembacaan jarak dalam 3 detik...");
//             Serial.println("=========================================");
//             calibrationDone = true;
//             delay(3000);
//             return; 
//           }
//           break; // Putus loop J (Echo), lanjut cari Trig untuk sensor berikutnya
//         }
//       }
//     }
//   }

//   // Jika sudah looping semua pin tapi belum genap 7 sensor
//   if (!calibrationDone) {
//     Serial.print("[WARNING] Pemindaian selesai, baru ditemukan "); 
//     Serial.print(sensorsFound); Serial.println(" sensor.");
//     Serial.println("Mencoba memindai ulang pin yang tersisa dalam 3 detik...");
//     delay(3000);
//   }
// }

// // Fungsi helper untuk tes tembak sensor tunggal
// long testSensor(int trig, int echo) {
//   pinMode(trig, OUTPUT);
//   pinMode(echo, INPUT);
  
//   digitalWrite(trig, LOW);
//   delayMicroseconds(2);
//   digitalWrite(trig, HIGH);
//   delayMicroseconds(10);
//   digitalWrite(trig, LOW);
  
//   // Timeout 25ms (~4 meter) agar brute-force tidak terlalu lama menunggu
//   long duration = pulseIn(echo, HIGH, 25000); 
  
//   // Kembalikan ke INPUT agar tidak mengganggu pin lain jika gagal
//   pinMode(trig, INPUT); 
  
//   if (duration == 0) return 0;
//   return duration * 0.0343 / 2;
// }

// // =======================================================
// // MODE PEMBACAAN NORMAL (NON-BLOCKING)
// // =======================================================
// void runSensorReadings() {
//   unsigned long currentMillis = millis();

//   if (currentMillis - lastUltra >= 15) {
//     lastUltra = currentMillis;

//     int activeTrig = foundTrig[current_sensor];
//     int activeEcho = foundEcho[current_sensor];

//     digitalWrite(activeTrig, LOW);
//     delayMicroseconds(2);
//     digitalWrite(activeTrig, HIGH);
//     delayMicroseconds(10);
//     digitalWrite(activeTrig, LOW);

//     long duration = pulseIn(activeEcho, HIGH, 300000);
//     int jarak = duration * 0.0343 / 2;
    
//     // Terapkan filter Anda
//     int jarakValid = getRobustDistance(current_sensor, jarak);

//     // Format Cetak ke Serial Monitor
//     Serial.print("S"); Serial.print(current_sensor + 1); Serial.print(":");
//     Serial.print(jarakValid); Serial.print("cm  ");

//     // Geser ke sensor berikutnya
//     current_sensor = (current_sensor + 1) % NUM_TARGET_SENSORS; 
    
//     // Pindah baris (Enter) jika sudah membaca semua 7 sensor
//     if (current_sensor == 0) {
//       Serial.println(); 
//     }
//   }
// }
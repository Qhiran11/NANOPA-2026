// #include <Wire.h>

// #define CMPS12_ADDRESS 0x60
// #define NUM_TARGET_SENSORS 7
// #define FILTER_SIZE 5
// #define MAX_DELTA_CM 15    
// #define MAX_REJECT_COUNT 3 

// // S1(Bwh Tgh), S2(Kanan), S3(Bwh Dpn), S4(Depan), S5(Blkg), S6(Bwh Blkg)
// const int trigPins[NUM_TARGET_SENSORS] = {28, 32, 33, 36, 37, 41, 18};
// const int echoPins[NUM_TARGET_SENSORS] = {30, 34, 31, 38, 35, 39, 19};

// int history[NUM_TARGET_SENSORS][FILTER_SIZE];
// int16_t jarak_filter[NUM_TARGET_SENSORS] = {0};
// unsigned long lastUltra = 0;
// unsigned long lastComm = 0;
// uint8_t current_sensor = 0;

// int cmpsHeading = 0;
// int8_t cmpsPitch = 0;

// // =======================================================
// // FUNGSI CMPS12 (I2C)
// // =======================================================
// int readCMPS12() {
//   Wire.beginTransmission(CMPS12_ADDRESS);
//   Wire.write(2); 
//   Wire.endTransmission();
//   Wire.requestFrom(CMPS12_ADDRESS, 6); 
  
//   if (Wire.available() >= 6) {
//     cmpsHeading = ((Wire.read() << 8) | Wire.read()) / 10;
//     cmpsPitch   = (int8_t)Wire.read(); 
//     while(Wire.available()) { Wire.read(); }
//     return cmpsHeading;
//   }
//   return cmpsHeading;
// }

// // =======================================================
// // FUNGSI FILTER (Ultrasonik)
// // =======================================================
// int getFiltered(uint8_t idx, int newVal) {
//   static uint8_t pos[NUM_TARGET_SENSORS] = {0};
//   history[idx][pos[idx]] = newVal;
//   pos[idx] = (pos[idx] + 1) % FILTER_SIZE;

//   int temp[FILTER_SIZE];
//   for (int i = 0; i < FILTER_SIZE; i++) temp[i] = history[idx][i];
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
//   Serial.begin(115200); // Tambahan untuk debug ke PC (Serial Monitor)
//   Serial2.begin(9600); // Komunikasi ke Nano
  
//   Wire.begin();
//   Wire.setClock(400000); // I2C Fast Mode
//   readCMPS12();

//   for (int k = 0; k < NUM_TARGET_SENSORS; k++) {
//     pinMode(trigPins[k], OUTPUT);
//     pinMode(echoPins[k], INPUT);
//   }
  
//   Serial.println("=== PROGRAM MEGA SIAP ===");
// }

// // =======================================================
// // LOOP UTAMA
// // =======================================================
// void loop() {
//   unsigned long currentMillis = millis();

//   // 1. Baca Ultrasonik S1-S6 (Sistem Giliran 15ms)
//   if (currentMillis - lastUltra >= 15) {
//     lastUltra = currentMillis;
//     int activeTrig = trigPins[current_sensor];
//     int activeEcho = echoPins[current_sensor];

//     digitalWrite(activeTrig, LOW); delayMicroseconds(2);
//     digitalWrite(activeTrig, HIGH); delayMicroseconds(10);
//     digitalWrite(activeTrig, LOW);
    
//     long duration = pulseIn(activeEcho, HIGH, 150000); 
//     int jarak = duration * 0.0343 / 2;
//     jarak_filter[current_sensor] = getRobustDistance(current_sensor, jarak);
    
//     current_sensor = (current_sensor + 1) % NUM_TARGET_SENSORS;
//     if (current_sensor == 0) {
//       readCMPS12();
//     }
//   }

//   // 2. Kirim data ke Nano setiap 50ms dalam format string CSV
//   if (currentMillis - lastComm >= 50) {
//     lastComm = currentMillis;
    
//     // --- MENGIRIM KE NANO VIA TX2 ---
//     // Format: Heading, S4, S7, S2, S5, S3, S1, S6, Pitch
//     Serial2.print(cmpsHeading); Serial2.print(",");
//     Serial2.print(jarak_filter[3]); Serial2.print(","); // S4
//     Serial2.print(jarak_filter[6]); Serial2.print(","); // S7
//     Serial2.print(jarak_filter[1]); Serial2.print(","); // S2
//     Serial2.print(jarak_filter[4]); Serial2.print(","); // S5
//     Serial2.print(jarak_filter[2]); Serial2.print(","); // S3
//     Serial2.print(jarak_filter[0]); Serial2.print(","); // S1
//     Serial2.print(jarak_filter[5]); Serial2.print(","); // S6
//     Serial2.println(cmpsPitch);                         // Pitch

//     // --- MENAMPILKAN DI SERIAL MONITOR PC UNTUK PENGECEKAN ---
//     Serial.print("Terkirim -> H:"); Serial.print(cmpsHeading);
//     Serial.print(" S4:"); Serial.print(jarak_filter[3]);
//     Serial.print(" S7:"); Serial.print(jarak_filter[6]);
//     Serial.print(" S2:"); Serial.print(jarak_filter[1]);
//     Serial.print(" S5:"); Serial.print(jarak_filter[4]);
//     Serial.print(" S3:"); Serial.print(jarak_filter[2]);
//     Serial.print(" S1:"); Serial.print(jarak_filter[0]);
//     Serial.print(" S6:"); Serial.print(jarak_filter[5]);
//     Serial.print(" P:"); Serial.println(cmpsPitch);
//   }
// }
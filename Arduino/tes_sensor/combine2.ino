// #include <Wire.h>

// #define CMPS12_ADDRESS 0x60
// #define NUM_TARGET_SENSORS 6
// #define FILTER_SIZE 5
// #define MAX_DELTA_CM 15    
// #define MAX_REJECT_COUNT 3 

// // =======================================================
// // VARIABEL & PIN
// // =======================================================
// // S1(Bwh Tgh), S2(Kanan), S3(Bwh Dpn), S4(Depan), S5(Blkg), S6(Bwh Blkg)
// const int trigPins[NUM_TARGET_SENSORS] = {28, 32, 33, 36, 37, 41};
// const int echoPins[NUM_TARGET_SENSORS] = {30, 34, 31, 38, 35, 39};

// // Variabel untuk Filter Ultrasonik
// int history[NUM_TARGET_SENSORS][FILTER_SIZE]; 
// unsigned long lastUltra = 0;
// uint8_t current_sensor = 0;

// // Variabel Data Eksternal
// int nanoDataA = 1;
// int nanoDataB = 1;
// int cmpsHeading = 0;
// int8_t cmpsPitch = 0;

// // =======================================================
// // FUNGSI CMPS12 (I2C)
// // =======================================================
// void readCMPS12() {
//   Wire.beginTransmission(CMPS12_ADDRESS);
//   Wire.write(2); // Mulai dari register 2 (Bearing High)
//   Wire.endTransmission();
  
//   Wire.requestFrom(CMPS12_ADDRESS, 6); 
//   if (Wire.available() >= 6) {
//     // 2 Byte pertama untuk Heading, 1 Byte berikutnya untuk Pitch (Register 4)
//     cmpsHeading = ((Wire.read() << 8) | Wire.read()) / 10; 
//     cmpsPitch   = (int8_t)Wire.read(); 
    
//     // Bersihkan sisa buffer dari request 6 byte
//     while(Wire.available()) {
//       Wire.read();
//     }
//   }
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
// // FUNGSI SENSOR UART & KOMUNIKASI NANO
// // =======================================================
// float readSensorS7_UART() {
//   while(Serial1.available()) Serial1.read();
  
//   Serial1.write(0x55); 
  
//   unsigned long startWait = millis();
//   while(Serial1.available() < 2 && millis() - startWait < 30) {}
  
//   if (Serial1.available() >= 2) {
//     byte highByte = Serial1.read();
//     byte lowByte  = Serial1.read();
//     int jarak_mm = (highByte * 256) + lowByte;
//     return jarak_mm / 10.0; 
//   }
//   return -1.0; 
// }

// void readDataFromNano() {
//   while (Serial2.available() > 0) {
//     String incomingData = Serial2.readStringUntil('\n'); 
//     int commaIndex = incomingData.indexOf(',');
    
//     if (commaIndex > 0) {
//       nanoDataA = incomingData.substring(0, commaIndex).toInt();
//       nanoDataB = incomingData.substring(commaIndex + 1).toInt();
//     }
//   }
// }

// // =======================================================
// // SETUP AWAL
// // =======================================================
// void setup() {
//   Serial.begin(115200); // Komunikasi ke PC
//   Serial1.begin(9600);  // US-100 UART (S7 Kiri) -> TX1 18, RX1 19
//   Serial2.begin(9600);  // Komunikasi Nano -> TX2 16, RX2 17

//   // Setup I2C untuk CMPS12
//   Wire.begin();
//   Wire.setClock(400000); // I2C Fast Mode

//   Serial.println("=========================================");
//   Serial.println("SISTEM SENSOR, CMPS12 & NANO DIMULAI");
//   Serial.println("=========================================");

//   for (int k = 0; k < NUM_TARGET_SENSORS; k++) {
//     pinMode(trigPins[k], OUTPUT);
//     pinMode(echoPins[k], INPUT);
//   }
// }

// // =======================================================
// // LOOP UTAMA
// // =======================================================
// void loop() {
//   // 1. Cek pesan masuk dari Nano secara kontinyu
//   readDataFromNano();

//   unsigned long currentMillis = millis();

//   // 2. Baca Ultrasonik S1-S6 (Sistem Giliran 15ms)
//   if (currentMillis - lastUltra >= 15) {
//     lastUltra = currentMillis;

//     int activeTrig = trigPins[current_sensor];
//     int activeEcho = echoPins[current_sensor];

//     digitalWrite(activeTrig, LOW);
//     delayMicroseconds(2);
//     digitalWrite(activeTrig, HIGH);
//     delayMicroseconds(10);
//     digitalWrite(activeTrig, LOW);

//     long duration = pulseIn(activeEcho, HIGH, 95000);
//     int jarak = duration * 0.0343 / 2;
    
//     int jarakValid = getRobustDistance(current_sensor, jarak);

//     Serial.print("S"); Serial.print(current_sensor + 1); Serial.print(":");
//     Serial.print(jarakValid); Serial.print(" ");

//     current_sensor = (current_sensor + 1) % NUM_TARGET_SENSORS; 
    
//     // 3. Jika 1 siklus ultrasonik selesai, panggil CMPS12 & sensor lainnya
//     if (current_sensor == 0) {
      
//       // Update data kompas
//       readCMPS12();
      
//       // Update sensor ultrasonik S7 (UART)
//       float jarakS7 = readSensorS7_UART();
      
//       // Cetak S7
//       Serial.print("S7(Kiri):");
//       if (jarakS7 >= 0) {
//         Serial.print(jarakS7, 1); Serial.print("cm  ");
//       } else {
//         Serial.print("ERR  "); 
//       }
      
//       // Cetak Data Kompas
//       Serial.print("| CMPS_Hdg:"); Serial.print(cmpsHeading); Serial.print("° ");
//       Serial.print("Pitch:"); Serial.print(cmpsPitch); Serial.print("  ");

//       // Cetak Data Nano
//       Serial.print("| Nano_A:"); Serial.print(nanoDataA);
//       Serial.print(" Nano_B:"); Serial.print(nanoDataB);
      
//       Serial.println(); // Pindah baris untuk siklus baru
//     }
//   }
// }
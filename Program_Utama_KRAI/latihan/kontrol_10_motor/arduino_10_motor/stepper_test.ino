// // Definisi Pin
// const int STP1_ENA  = 37;
// const int STP1_DIR  = 39;
// const int STP1_PULL = 41; // Biasanya disebut PUL atau STEP

// const int STP2_ENA  = 43;
// const int STP2_DIR  = 47;
// const int STP2_PULL = 49;

// // Variabel konfigurasi
// const int delayWaktu = 400; // Kecepatan (semakin kecil, semakin cepat)

// void setup() {
//   // Set semua pin sebagai output
//   pinMode(STP1_ENA, OUTPUT);
//   pinMode(STP1_DIR, OUTPUT);
//   pinMode(STP1_PULL, OUTPUT);

//   // Aktifkan driver (tergantung driver, biasanya LOW adalah aktif/Enable)
//   digitalWrite(STP1_ENA, LOW); 
  
//   // Set arah putaran
//   digitalWrite(STP1_DIR, LOW);


//   pinMode(STP2_ENA, OUTPUT);
//   pinMode(STP2_DIR, OUTPUT);
//   pinMode(STP2_PULL, OUTPUT);

//   // Aktifkan driver (tergantung driver, biasanya LOW adalah aktif/Enable)
//   digitalWrite(STP2_ENA, LOW); 
  
//   // Set arah putaran
//   digitalWrite(STP2_DIR, HIGH); 
//   Serial.begin(115200);
//   Serial.println("Tunggu");
//   delay(3000);
// }

// int i = 0;
// bool balik = false;

// void loop() {
//   while (i < 800){  
//     digitalWrite(STP2_PULL, HIGH);
//     digitalWrite(STP1_PULL, HIGH);
//     delayMicroseconds(delayWaktu);
//     digitalWrite(STP2_PULL, LOW);
//     digitalWrite(STP1_PULL, LOW);
//     delayMicroseconds(delayWaktu);
//     i += 1;
//     Serial.println(i);
//   }
//   delay(200);
//   i = 0;
//   if (balik == true){
//     digitalWrite(STP1_DIR, HIGH);
//     digitalWrite(STP2_DIR, LOW);
//     balik = false;
//   }
//   else {
//     digitalWrite(STP1_DIR, LOW);
//     digitalWrite(STP2_DIR, HIGH);
//     balik = true;
//   }
// }
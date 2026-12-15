// #define PIN_CLK PA0
// #define PIN_DT  PA1

// // Variabel penampung nilai (Global Variable)
// volatile long encoderValue = 0;
// volatile int lastEncoded = 0;

// void setup() {
//   Serial.begin(115200);
//   while (!Serial);

//   pinMode(PIN_CLK, INPUT_PULLUP);
//   pinMode(PIN_DT, INPUT_PULLUP);

//   // Mengaktifkan "Bel Pintu" (Interrupt)
//   attachInterrupt(digitalPinToInterrupt(PIN_CLK), updateEncoder, CHANGE);
//   attachInterrupt(digitalPinToInterrupt(PIN_DT), updateEncoder, CHANGE);
  
//   Serial.println("Encoder Siap. Ketik 'r' untuk Reset ke 0.");
// }

// void loop() {
//   // 1. Tampilkan data jika berubah
//   static long lastValue = 0;
//   if (encoderValue != lastValue) {
//     Serial.print("Posisi: ");
//     Serial.println(encoderValue);
//     lastValue = encoderValue;
//   }
  
//   // 2. Cek apakah user minta RESET lewat Serial Monitor?
//   if (Serial.available() > 0) {
//     char command = Serial.read();
    
//     // Jika user mengetik 'r' atau 'R'
//     if (command == 'r' || command == 'R') {
      
//       // --- INI CARA RESETNYA ---
//       // Cukup timpa variabelnya dengan angka 0
//       encoderValue = 0; 
//       lastValue = 0; // Reset juga lastValue agar tidak langsung nge-print ulang
      
//       Serial.println(">>> NILAI DI-RESET KE 0 <<<");
//       Serial.println(encoderValue);
//     }
//   }
  
// }

// // Fungsi Interrupt (Jalan otomatis di background)
// void updateEncoder() {
//   int MSB = digitalRead(PIN_CLK); 
//   int LSB = digitalRead(PIN_DT);  

//   int encoded = (MSB << 1) | LSB; 
//   int sum = (lastEncoded << 2) | encoded; 

//   if(sum == 0b1101 || sum == 0b0100 || sum == 0b0010 || sum == 0b1011) encoderValue++;
//   if(sum == 0b1110 || sum == 0b0111 || sum == 0b0001 || sum == 0b1000) encoderValue--;

//   lastEncoded = encoded;
// }
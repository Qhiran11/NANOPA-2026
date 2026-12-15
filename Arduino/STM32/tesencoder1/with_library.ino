// #define ENCODER_DO_NOT_USE_INTERRUPTS // <--- Tambahkan baris ini PALING AT
// #include <Encoder.h> // Pastikan library "Encoder" by Paul Stoffregen sudah diinstall

// // --- Definisi Pin ---

// #define PIN_CLK PB6
// #define PIN_DT  PB7

// // Inisialisasi library
// Encoder myEncoder1(PIN_CLK, PIN_DT);

// void setup(){
  
//   Serial.begin(115200);
//   while (!Serial); 
  
//   Serial.println("Tes Encoder Dimulai...");
// }

// long oldPosition  = -999;

// void loop(){
//   long newPosition = myEncoder1.read();
//   if (newPosition != oldPosition) {
//     oldPosition = newPosition;
//     Serial.println(newPosition);
//   }
//   delay(10); 
// }
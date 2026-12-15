// #include <SoftwareSerial.h>

// // Deklarasi SoftwareSerial: RX = 10, TX = 11
// SoftwareSerial nanoSerial(A1, A0); 

// int b = 6;
// int a = 8;

// void setup() {
//   Serial.begin(9600);      // Untuk debugging ke PC (opsional)
//   nanoSerial.begin(9600);  // Komunikasi ke Arduino Mega
  
//   pinMode(a, INPUT_PULLUP);
//   pinMode(b, INPUT_PULLUP);
// }

// void loop() {
//   int valA = digitalRead(a);
//   int valB = digitalRead(b);

//   // Kirim data dengan format: "A,B" (contoh: "1,0" atau "1,1")
//   nanoSerial.print(valA);
//   nanoSerial.print(",");
//   nanoSerial.println(valB);

//   // Beri sedikit jeda agar buffer Mega tidak penuh
//   Serial.print(valB);Serial.println(valA);
//   delay(50); 
// }
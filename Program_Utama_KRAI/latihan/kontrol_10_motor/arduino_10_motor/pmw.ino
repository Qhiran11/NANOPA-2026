// #include <SPI.h>
// #include "Bitcraze_PMW3901.h"

// const int PIN_CS = 48;

// Bitcraze_PMW3901 flow(PIN_CS);

// // Variabel untuk menyimpan koordinat akumulasi
// long kordinatX = 0;
// long kordinatY = 0;

// void setup() {
//   Serial.begin(9600);

//   // Pastikan kabel terhubung dengan benar ke pin Mega 50, 51, 52
//   if (!flow.begin()) {
//     Serial.println("--- SENSOR TIDAK TERDETEKSI! ---");
//     Serial.println("1. Periksa kabel MISO(50), MOSI(51), SCK(52)");
//     Serial.println("2. Pastikan Pin CS di 48");
//     Serial.println("3. Pastikan sensor dapat power 3.3V");
//     while (1); 
//   }
//   Serial.println("Sensor Berhasil Diinisialisasi.");
// }

// void loop() {
//   int16_t deltaX, deltaY;

//   // Membaca pergerakan frame ini
//   flow.readMotionCount(&deltaX, &deltaY);

//   // Jika angka yang keluar 255 atau -1 secara terus menerus, 
//   // berarti ada error di kabel/komunikasi SPI.
  
//   // Akumulasi delta menjadi koordinat
//   kordinatX += deltaX;
//   kordinatY += deltaY;

//   // Tampilkan hanya jika ada pergerakan (agar serial monitor tidak penuh)
//   if (deltaX != 0 || deltaY != 0) {
//     Serial.print("DeltaX: "); Serial.print(deltaX);
//     Serial.print("\tDeltaY: "); Serial.print(deltaY);
//     Serial.print("\t| Posisi X: "); Serial.print(kordinatX);
//     Serial.print("\tPosisi Y: "); Serial.println(kordinatY);
//   }

//   delay(10); // Pembacaan cepat agar tidak kehilangan data (100Hz)
// }
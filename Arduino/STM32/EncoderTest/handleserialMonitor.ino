void bacaSerial() {
  
  if (Serial.available() > 0) {
      input = Serial.read();
  }

//   if (Serial.available() >= 3) {
//       // Pastikan variabel 'a' dideklarasikan di luar loop agar bisa diakses nanti
//       String a = ""; 
//       for (int i = 0; i < 3; i++) {
//           input2[i] = Serial.read();
//           a += input2[i];
//       }

//       int b = a.toInt();
//       Serial.println(b);
//   }
}
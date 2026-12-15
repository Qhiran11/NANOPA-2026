// #define PIN_CLK PB6
// #define PIN_DT  PB7

// // Variabel penampung nilai (Global Variable)
// volatile long encoderValue = 0;
// volatile int lastEncoded = 0;


// void setup() {
  
//   Serial.begin(115200);
//   while (!Serial) {
//     delay(10);
//   }
//   Serial.println("USB CDC OK");

//   // Motor 1 (Sesuai request Anda)
//   // Format: (Enable1, Enable2, PWM_Kiri, PWM_Kanan)
//   setup_pin_motor(PB11, PB12, PB13, PB14); 

//   // Motor 2 (Contoh: Kiri Depan)
//   // setup_pin_motor(PA10, PA11, PA8, PA9);

//   // Motor 3 (Contoh: Kiri Belakang)
//   // setup_pin_motor(PB5, PB4, PB0, PB1);

//   // Motor 4 (Contoh: Kanan Belakang)
//   // setup_pin_motor(PA5, PA4, PA6, PA7);


//   pinMode(PIN_CLK, INPUT_PULLUP);
//   pinMode(PIN_DT, INPUT_PULLUP);

//   // Mengaktifkan "Bel Pintu" (Interrupt)
//   attachInterrupt(digitalPinToInterrupt(PIN_CLK), updateEncoder, CHANGE);
//   attachInterrupt(digitalPinToInterrupt(PIN_DT), updateEncoder, CHANGE);
  
//   Serial.println("Encoder Siap. Ketik 'r' untuk Reset ke 0.");
  
// }

// void loop() {
//   // Tes Motor 1
//   driver_motor(PB11, PB12, PB13, PB14);

//   // Tes Motor 2
//   // driver_motor(PA10, PA11, PA8, PA9);

//   // Tes Motor 3
//   // driver_motor(PB5, PB4, PB0, PB1);

//   // Tes Motor 4
//   // driver_motor(PA5, PA4, PA6, PA7);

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


// int a =1;
// void setup_pin_motor(int enb1, int enb2, int pwm1, int pwm2) {
//     pinMode(enb1, OUTPUT);
//     pinMode(enb2, OUTPUT);
//     pinMode(pwm1, OUTPUT);
//     pinMode(pwm2, OUTPUT);

//     digitalWrite(enb1, HIGH);
//     digitalWrite(enb2, HIGH);

  
// }

// void driver_motor(int enb1, int enb2, int pwm1, int pwm2) {
  

//   if (Serial.available() > 0) {
//     String input = Serial.readStringUntil('\n'); // Baca hingga karakter '\n' (newline)
//     input.trim(); // Hapus spasi kosong atau karakter '\r'

//     if (input.length() == 0) {
//       return; // Abaikan jika input kosong
//     }

//     int angle = input.toInt(); // Konversi string ke integer
    
//     if (angle >= 0 && angle <= 255) {
//       Serial.print("Nilai PWM : ");
//       Serial.println(angle);
//       analogWrite(pwm1, 0);  //roda kiri maju
//       analogWrite(pwm2, angle);
    
//     }
//     else if (angle < 0 && angle >= -255) {
//       Serial.print("Nilai PWM : ");
//       Serial.println(angle*-1);
//       analogWrite(pwm1, (angle * -1));  //roda kiri maju
//       analogWrite(pwm2, 0);
//     }
    
//     else {
//       Serial.print("Nilai PWM salah : ");
//       Serial.println(angle);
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

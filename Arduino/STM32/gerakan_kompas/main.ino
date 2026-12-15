void setup() {
  Serial.begin(115200);
  
  // Memulai I2C3
  Wire3.begin();
  
  // PENTING: Inisialisasi pin motor
  setup_motor(); 
  
  Serial.println("CMPS12 + STM32F4 Ready!");
  delay(1000);
}

void loop() {
  // 1. Jalankan fungsi utama (Baca sensor -> PID -> Gerak Motor)
  // maju(); 
  putar(10);
  // Contoh cara memanggil di loop utama


  // 2. Serial Print untuk Monitoring
  Serial.print("Bearing: ");
  Serial.print(bearing);           // Dari file gerakan_kompas.ino [cite: 29]
  
  Serial.print(" | PID Out: ");
  Serial.print(pidOutput);         // Dari file PID.ino [cite: 2]
  
  Serial.print(" | PWM Kiri (X): ");
  Serial.print(speedX);            // Dari file gerakan_kompas.ino [cite: 33]
  
  Serial.print(" | PWM Kanan (Y): ");
  Serial.println(speedY);          // Dari file gerakan_kompas.ino [cite: 33]

  // Delay sedikit agar data di Serial Monitor tidak terlalu cepat/berantakan
  delay(100); 
}
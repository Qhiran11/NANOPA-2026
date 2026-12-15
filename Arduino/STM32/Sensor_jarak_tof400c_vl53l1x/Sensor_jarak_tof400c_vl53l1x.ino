/*
 * Program Tes VL53L1X untuk STM32F407 (DevEBox)
 * Menggunakan Library Pololu VL53L1X
 * * Koneksi Pin:
 * VCC   -> 3.3V atau 5V
 * GND   -> G
 * SDA   -> PB7
 * SCL   -> PB6
 */

#include <Wire.h>
#include <VL53L1X.h>

VL53L1X sensor;

void setup() {
  // 1. Inisialisasi Serial untuk Monitor (USB CDC)
  // Tidak perlu set baudrate spesifik untuk USB Virtual COM, tapi 115200 umum dipakai.
  Serial.begin(115200);
  delay(2000); // Tunggu sebentar agar USB stabil setelah reset/upload
  
  Serial.println("Mulai Inisialisasi Sensor VL53L1X...");

  // 2. Setting Pin I2C Khusus (PENTING!)
  // Kita paksa pakai PB6 dan PB7 agar sesuai dengan rangkaian Anda sebelumnya
  Wire.setSCL(PB6);
  Wire.setSDA(PB7);
  Wire.begin();
  
  // Set kecepatan I2C ke 400kHz (Fast Mode) agar sensor responsif
  Wire.setClock(400000); 

  // 3. Inisialisasi Sensor
  sensor.setTimeout(500);
  if (!sensor.init()) {
    Serial.println("GAGAL! Sensor tidak ditemukan.");
    Serial.println("Cek kabel SDA (PB7) dan SCL (PB6) apakah tertukar?");
    while (1); // Stop di sini jika error
  }

  // 4. Konfigurasi Mode Jarak Jauh (Long Distance)
  // Pilihan: Short, Medium, Long. Kita pakai Long agar mirip kode STM32Cube sebelumnya.
  sensor.setDistanceMode(VL53L1X::Long);
  
  // Set waktu pengukuran (timing budget)
  // Semakin tinggi semakin akurat tapi lambat. 50ms (50000us) adalah kompromi yang baik.
  sensor.setMeasurementTimingBudget(50000);

  // Mulai pengukuran kontinyu (terus menerus)
  sensor.startContinuous(50);
  
  Serial.println("Sensor Siap! Menunggu data...");
}

void loop() {
  // Baca jarak dalam milimeter
  uint16_t jarak = sensor.read();
  
  // Cek apakah ada timeout (sensor macet)
  if (sensor.timeoutOccurred()) { 
    Serial.print(" TIMEOUT"); 
  } else {
    // Tampilkan hasil
    Serial.print("Jarak: ");
    Serial.print(jarak / 10);
    Serial.println(" cm");
  }
  
  // Delay agar monitor tidak terlalu cepat (opsional)
  delay(100);
}
#include <Wire.h>

// Definisi Alamat I2C CMPS12
#define CMPS12_ADDRESS 0x60

// Definisi Pin I2C3 (Karena I2C1 terpakai Motor)
#define I2C3_SCL PA8
#define I2C3_SDA PC9

// Instance I2C Khusus untuk I2C3
TwoWire Wire3(I2C3_SDA, I2C3_SCL);

// Variabel Data Sensor
int bearing = 0;
int8_t pitch = 0;
int8_t roll = 0;

// --- PIN MOTOR (Sesuai List Anda) ---
// Hanya contoh define agar tidak bentrok
#define R3_PWM PB6 
#define L3_PWM PB7
#define R4_PWM PB8
#define L4_PWM PB9

void setup() {
  Serial.begin(115200);
  
  // Memulai I2C3
  Wire3.begin();
  
  Serial.println("CMPS12 + STM32F4 Ready!");
  delay(1000);
}

void loop() {
  readCMPS12();
  
  // Print hasil ke Serial Monitor
  // Serial.print("Bearing: ");
  // Serial.print(bearing);
  // Serial.print(" | Pitch: ");
  // Serial.print(pitch);
  // Serial.print(" | Roll: ");
  // Serial.println(roll);

  // delay(100); // Update rate 10Hz
  Serial.print("Bearing: ");
  Serial.println(bearing);
}

void readCMPS12() {
  // 1. Meminta data dari register 0x02 (Bearing 16-bit, Pitch, Roll)
  // Kita baca 4 byte sekaligus: Bearing High, Bearing Low, Pitch, Roll
  Wire3.beginTransmission(CMPS12_ADDRESS);
  Wire3.write(0x02); 
  Wire3.endTransmission();

  Wire3.requestFrom(CMPS12_ADDRESS, 4);

  if (Wire3.available() >= 4) {
    uint8_t highByte = Wire3.read();
    uint8_t lowByte = Wire3.read();
    pitch = Wire3.read();
    roll = Wire3.read();

    // Menggabungkan High dan Low Byte untuk Bearing (0-3599)
    uint16_t rawBearing = (highByte << 8) | lowByte;
    bearing = rawBearing / 10; // Konversi ke derajat (0-359.9)

    if (bearing > 180)bearing = bearing - 360;

  }
}
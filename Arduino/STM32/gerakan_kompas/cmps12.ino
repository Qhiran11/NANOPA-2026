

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
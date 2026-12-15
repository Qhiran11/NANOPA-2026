const int pinPool[] = {28, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, A0, A1};
const int numPins = sizeof(pinPool) / sizeof(pinPool[0]);

void setup() {
  // Gunakan baud rate 115200 agar pembacaan lebih responsif
  Serial.begin(115200);
  
  // Set semua pin sebagai INPUT
  for (int i = 0; i < numPins; i++) {
    pinMode(pinPool[i], INPUT); 
    // Tips: Jika nilai sensor terus berubah-ubah (floating), 
    // ganti INPUT menjadi INPUT_PULLUP
  }
  
  Serial.println("Memulai Brute Force Cek Pin Sensor Proximity...");
  delay(1000);
}

void loop() {
  Serial.println("=== HASIL SCAN PIN ===");
  
  for (int i = 0; i < numPins; i++) {
    int sensorState = digitalRead(pinPool[i]);
    
    Serial.print("Pin ");
    
    // Format khusus agar A0 dan A1 tercetak sebagai teks, bukan angka integer analognya
    if (pinPool[i] == A0) {
      Serial.print("A0");
    } else if (pinPool[i] == A1) {
      Serial.print("A1");
    } else {
      Serial.print(pinPool[i]);
    }
    
    Serial.print("\t: ");
    
    // Cetak status HIGH atau LOW
    if (sensorState == HIGH) {
      Serial.println("HIGH");
    } else {
      Serial.println("LOW");
    }
  }
  
  Serial.println("======================\n");
  
  // Jeda 1 detik agar Serial Monitor tidak terlalu spam dan mudah dibaca
  delay(1000); 
}
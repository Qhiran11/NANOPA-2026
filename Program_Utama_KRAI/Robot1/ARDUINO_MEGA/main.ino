int16_t data_terima[17] = {0}; // Array untuk menyimpan hasil

// --- Tambahkan variabel timer ini di bagian atas (Global) ---
unsigned long lastHeartbeatTx = 0;
const unsigned long INTERVAL_HEARTBEAT = 50; // Kirim status setiap 50ms

// Variabel untuk Failsafe (mendeteksi jika data terputus)
unsigned long lastReceiveTime = 0;
const unsigned long TIMEOUT_MS = 500; // Jika 500ms tidak ada data, matikan motor

// Definisi State (Langkah-langkah membaca paket)
enum State { WAIT_HEADER1, WAIT_HEADER2, READ_PAYLOAD, WAIT_CHECKSUM, WAIT_TRAILER1, WAIT_TRAILER2 };
State currentState = WAIT_HEADER1;

byte payloadBuffer[34]; // Buffer untuk menampung 34 byte
int payloadIndex = 0;
byte receivedChecksum = 0;

void setup() {
  #if DEBUG_MODE == 1
    Serial.begin(115200);   // Untuk monitoring di PC
  #endif

  Serial2.begin(115200);  // Menerima data dari ESP32 (Pin 19 / RX1)
  
  setupmotor(); // Inisialisasi pin motor
  pca.begin();
  pca.setPWMFreq(2000);
  myServo.attach(servo_pin);
  DEBUG_PRINTLN("Arduino Mega RX Ready. Menunggu paket data...");
}

void loop() {
  // Selama ada data masuk dari ESP32
  while (Serial2.available() > 0) {
    byte b = Serial2.read();

    switch (currentState) {
      case WAIT_HEADER1:
        if (b == 0xAA) currentState = WAIT_HEADER2;
        break;

      case WAIT_HEADER2:
        if (b == 0x55) {
          currentState = READ_PAYLOAD;
          payloadIndex = 0; // Reset index buffer
        } else if (b != 0xAA) {
          currentState = WAIT_HEADER1; // Gagal, ulangi dari awal
        }
        break;

      case READ_PAYLOAD:
        payloadBuffer[payloadIndex++] = b;
        if (payloadIndex >= 34) currentState = WAIT_CHECKSUM; // 34 byte terkumpul
        break;

      case WAIT_CHECKSUM:
        receivedChecksum = b;
        currentState = WAIT_TRAILER1;
        break;

      case WAIT_TRAILER1:
        if (b == 0x0D) currentState = WAIT_TRAILER2;
        else currentState = WAIT_HEADER1; // Data corrupt, reset
        break;

      case WAIT_TRAILER2:
        if (b == 0x0A) {
          // Paket lengkap diterima! Sekarang kita verifikasi Checksum
          byte calc_crc = 0;
          for (int i = 0; i < 34; i++) {
            calc_crc ^= payloadBuffer[i];
          }

          if (calc_crc == receivedChecksum) {
            // Jika valid, ubah 34 byte kembali menjadi 17 int16_t
            memcpy(data_terima, payloadBuffer, 34);
            
            // --- EKSEKUSI MOTOR ---
            lastReceiveTime = millis(); // Reset timer karena mendapat data valid
            loopmotor();                // Update kecepatan motor
            // ----------------------
            digitalWrite(relay_pin[0], data_terima[9]);
            digitalWrite(relay_pin[1], data_terima[10]);
            // digitalWrite(relay_pin[2], data_terima[11]); // ==> relay control
            myServo.write(data_terima[11]); // Sesuaikan angka [12] dengan index array dari ESP32 yang berisi nilai sudut (0-180)

            // Print hasil di Serial Monitor Mega (Opsional, matikan jika bikin delay)
            DEBUG_PRINT("Data Valid (RX): ");
            for (int i = 0; i < 17; i++) {
              DEBUG_PRINT(data_terima[i]);
              if (i < 16) DEBUG_PRINT(", ");
            }
            DEBUG_PRINTLN();
            
          } else {
            DEBUG_PRINTLN("Peringatan: Checksum Mismatch (Data Corrupt)!");
          }
        }
        // Selesai satu siklus, tunggu paket berikutnya
        currentState = WAIT_HEADER1; 
        break;
    }
  }

  if (millis() - lastHeartbeatTx >= INTERVAL_HEARTBEAT) {
    kirimBalikKeESP();
    lastHeartbeatTx = millis();
  }

  // myServo.write(0);
  

  if (millis() - lastReceiveTime > TIMEOUT_MS) {
    stopAllMotors();
  }
}
/*
·····································································
:       ███╗   ██╗ █████╗ ███╗   ██╗ ██████╗ ██████╗  █████╗        :
:       ████╗  ██║██╔══██╗████╗  ██║██╔═══██╗██╔══██╗██╔══██╗       :
:       ██╔██╗ ██║███████║██╔██╗ ██║██║   ██║██████╔╝███████║       :
:       ██║╚██╗██║██╔══██║██║╚██╗██║██║   ██║██╔═══╝ ██╔══██║       :
:       ██║ ╚████║██║  ██║██║ ╚████║╚██████╔╝██║     ██║  ██║       :
:       ╚═╝  ╚═══╝╚═╝  ╚═╝╚═╝  ╚═══╝ ╚═════╝ ╚═╝     ╚═╝  ╚═╝       :
:                                                                   :
:               ██████╗  ██████╗ ██████╗  ██████╗                   :
:               ╚════██╗██╔═████╗╚════██╗██╔════╝                   :
:                █████╔╝██║██╔██║ █████╔╝███████╗                   :
:               ██╔═══╝ ████╔╝██║██╔═══╝ ██╔═══██╗                  :
:               ███████╗╚██████╔╝███████╗╚██████╔╝                  :
:               ╚══════╝ ╚═════╝ ╚══════╝ ╚═════╝                   :
·····································································




*/

#include <Adafruit_PWMServoDriver.h>
Adafruit_PWMServoDriver pca = Adafruit_PWMServoDriver(0x40);

const int pcaChLeft[5]   = {6, 8, 13, 1, 15};
const int pcaChRight[5]  = {7, 9, 12, 0, 14};


/////////////////////////1   2    3  4   5   6   7   8   9   10  11  12
const int PIN_ENB[]   = {29, 23, 25, 27, 30, 26, 24, 28, 32, 34, 36, 38};
const int PIN_PWM_R[] = {7,  11, 13,  9,  3,  5};
const int PIN_PWM_L[] = {6,  10, 12,  8,  2,  4}; 

const int relay_pin[] = {45, 42, 40};

const int lm_kn = 35;const int lm_kr = 37;

#include <Servo.h>
Servo myServo;
const int servo_pin = 46;


#define DEBUG_MODE 1 

#if DEBUG_MODE == 1
  #define DEBUG_PRINT(x)    Serial.print(x)
  #define DEBUG_PRINTLN(x)  Serial.println(x)
#else
  #define DEBUG_PRINT(x)
  #define DEBUG_PRINTLN(x)
#endif














































/*
int16_t data_terima[17] = {0}; // Array untuk menyimpan hasil

// Definisi State (Langkah-langkah membaca paket)
enum State { WAIT_HEADER1, WAIT_HEADER2, READ_PAYLOAD, WAIT_CHECKSUM, WAIT_TRAILER1, WAIT_TRAILER2 };
State currentState = WAIT_HEADER1;

byte payloadBuffer[34]; // Buffer untuk menampung 34 byte
int payloadIndex = 0;
byte receivedChecksum = 0;

void setup() {
  Serial.begin(115200);   // Untuk monitoring di PC
  Serial2.begin(115200);  // Menerima data dari ESP32 (Pin 19 / RX1)
  
  Serial.println("Arduino Mega RX Ready. Menunggu paket data...");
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
            
            // Print hasil di Serial Monitor Mega
            Serial.print("Data Valid (RX): ");
            for (int i = 0; i < 17; i++) {
              Serial.print(data_terima[i]);
              if (i < 16) Serial.print(", ");
            }
            Serial.println();
          } else {
            Serial.println("Peringatan: Checksum Mismatch (Data Corrupt)!");
          }
        }
        // Selesai satu siklus, tunggu paket berikutnya
        currentState = WAIT_HEADER1; 
        break;
    }

    
  }
}
*/
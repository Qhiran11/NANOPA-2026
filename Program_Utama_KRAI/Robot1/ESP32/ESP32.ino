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

#include <HardwareSerial.h>
#include <Ps3Controller.h>
#include <Preferences.h>
#include <Wire.h>

Preferences preferences;
String currentMAC = ""; 

#define RX_PIN 16
#define TX_PIN 17

HardwareSerial MySerial(1); 

#define DEBUG_MODE 0

#if DEBUG_MODE == 0
  #define DEBUG_PRINT(x)    Serial.print(x)
  #define DEBUG_PRINTLN(x)  Serial.println(x)
#else
  #define DEBUG_PRINT(x)
  #define DEBUG_PRINTLN(x)
#endif

int16_t data_masuk[17] = {0}; // Array global untuk menyimpan data payload
unsigned long lastComm = 0;   // => waktu

const int kecepatan_putar_capit = 3000;

int pwm;
int basicSpeed = 75;


int capit_naik_turun = 120;
bool failsafe = true;

/*===================================== INISIALISASI CMPS =====================================*/
#define CMPS_ADDRESS 0x60 // Alamat I2C default untuk CMPS11 / CMPS12
bool cmps_terdeteksi = false;

long timer_cmps = 0;
float current_angle = 0;
float target_angle = 0;

// Parameter PID disesuaikan dengan GerakanDasar.py
float Kp = 3.0, Ki = 0.004, Kd = 2.0;
float error_pid = 0, prev_error = 0, integral = 0, derivative = 0, kor = 0;

// Variabel Kalibrasi & Normalisasi Offset Kompas (-180 s/d 180)
float offset_angle = 0;
bool first_read = true;
const int speed_putar = 180;


const int pinLampu = 4;


// servo nilai
const int nilai_awal = 180;
const int nilai_akhir = 0; // Ubah ke 90 derajat

bool checking = false;
bool servo_ganti = false;


unsigned long waktu_mulai1 = 0;     // <-- Harus pakai angka 1 menyesuaikan fungsi Anda
bool proses_muat_berjalan = false; 
// Atur waktu masing-masing di sini (dalam milidetik)
const unsigned long batas_waktu_56 = 3000; // Contoh: 1.5 detik untuk motor 5 & 6
const unsigned long batas_waktu_78 = 1200; // Contoh: 3.0 detik untuk motor 7 & 8


const int pinT[2] = {33, 26}; 
const int pinE[2] = {25, 27};
const long timeout[2] = {10000, 10000}; 
int jarakKanan = 0;
int jarakKiri = 0;
int current_roll;



unsigned long timer_20_detik = 0;

// --- Variabel Failsafe Mega Freeze ---
unsigned long waktu_terakhir_mega_hidup = 0;
const unsigned long BATAS_WAKTU_FREEZE = 100; // 1.5 Detik tanpa balasan = Mega Freeze
bool proses_reset_berjalan = false;


// --- VARIABEL UNTUK MENERIMA BALASAN DARI MEGA ---
byte status_kr_terima = 0; // Menyimpan status Limit Switch Kiri dari Mega
byte status_kn_terima = 0; // Menyimpan status Limit Switch Kanan dari Mega

// State Machine untuk Serial RX di ESP32
enum RxStateESP { RX_WAIT_HEADER1, RX_WAIT_HEADER2, RX_WAIT_DATA1, RX_WAIT_DATA2, RX_WAIT_CHECKSUM, RX_WAIT_TRAILER1, RX_WAIT_TRAILER2 };
RxStateESP rxState = RX_WAIT_HEADER1;

byte temp_kr = 0;
byte temp_kn = 0;
byte temp_checksum = 0;
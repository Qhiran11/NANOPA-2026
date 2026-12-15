<div align="center">
  <img src="./docs/logo.png" alt="Logo Tim NANOPA Tadulako" width="220" />
  <h1>NANOPA — KRAI 2026 (UKM Robotech Tadulako)</h1>
  <p>
    <strong>Repositori Sistem Robotika Terintegrasi (Robot 1 &amp; Robot 2) untuk Kontes Robot ABU Indonesia (KRAI) 2026</strong><br/>
    Divisi NANOPA · UKM Robotech Tadulako · Universitas Tadulako
  </p>
<!-- asasasa -->
  <p>
    <img src="https://img.shields.io/badge/Kompetisi-KRAI%202026-red?style=flat-square" alt="KRAI 2026" />
    <img src="https://img.shields.io/badge/Platform-Jetson%20%7C%20STM32F4%20%7C%20ESP32%20%7C%20Arduino-blue?style=flat-square" alt="Hardware Stack" />
    <img src="https://img.shields.io/badge/Software-Python%203%20%7C%20C%2FC%2B%2B%20%7C%20TensorFlow%20%7C%20OpenCV-green?style=flat-square" alt="Software Stack" />
    <img src="https://img.shields.io/badge/Lisensi-MIT-yellow?style=flat-square" alt="MIT License" />
  </p>
</div>

---

## Daftar Isi

- [Tentang Proyek](#tentang-proyek)
- [Arsitektur Sistem](#arsitektur-sistem)
  - [Robot 1 (R1 — Manual / Semi-Otonom)](#robot-1-r1--manual--semi-otonom)
  - [Robot 2 (R2 — Otonom)](#robot-2-r2--otonom)
  - [Diagram Alir & Komunikasi Sistem](#diagram-alir--komunikasi-sistem)
- [Struktur Direktori](#struktur-direktori)
- [Protokol Komunikasi Serial Biner](#protokol-komunikasi-serial-biner)
- [Subsistem Computer Vision & AI (KFS Classifier)](#subsistem-computer-vision--ai-kfs-classifier)
- [Desain Elektronika & PCB](#desain-elektronika--pcb)
- [Perangkat Lunak Pendukung & Utilitas](#perangkat-lunak-pendukung--utilitas)
- [Instalasi & Panduan Penggunaan](#instalasi--panduan-penggunaan)
- [Konfigurasi Dinamis & Telemetri](#konfigurasi-dinamis--telemetri)
- [Keamanan & Keselamatan Operasional](#keamanan--keselamatan-operasional)
- [Kontribusi & Lisensi](#kontribusi--lisensi)

---

## Tentang Proyek

**NANOPA** adalah proyek riset dan pengembangan robotika kompetisi yang dibangun oleh **Tim NANOPA — UKM Robotech Tadulako, Universitas Tadulako** untuk menghadapi **Kontes Robot ABU Indonesia (KRAI) 2026** (mengacu pada aturan ABU Robocon 2026 *Kung Fu Quest*).

Sistem dirancang untuk mengeksekusi misi kolaboratif dua robot pada tiga zona pertandingan utama:

1. **Zona 1 — Martial Club (Assembly):** Kolaborasi pengambilan tongkat (*Staff*) oleh R1 dan mata tombak (*Spearhead*) oleh R2, diikuti perakitan senjata utuh dengan sinkronisasi posisi ultrasonik, kompas, dan deteksi QR Code.
2. **Zona 2 — Meihua Forest (Hutan Meihua):** Navigasi otonom R2 melintasi 12 petak bertingkat (elevasi `20 cm`, `40 cm`, `60 cm`) dengan mekanisme pengangkat *Power Window* untuk mendeteksi dan mengambil **KFS (*Kung Fu Scroll*)** asli sambil menghindari KFS palsu (*Fake KFS*). Sementara itu, R1 menyusuri *R1 Pathway* untuk mengumpulkan R1 KFS.
3. **Zona 3 — Arena (Battle & Scoring):** Navigasi tanjakan menuju arena utama untuk strategi *Attack*, *Scoring*, serta manuver kolaboratif *Assist R2* (*Megazord Bergabung*) guna menempatkan KFS pada *Tic-Tac-Toe Rack*.

<p align="center">
  <img src="./docs/cover.jpeg" alt="Desain Mekanik 3D Robot NANOPA" width="640" />
  <br/>
  <em>Desain mekanik 3D sistem robot NANOPA (rangka omnidirectional/mecanum, mekanisme pengangkat, dan lengan aktuator).</em>
</p>

---

## Arsitektur Sistem

### Robot 1 (R1 — Manual / Semi-Otonom)

Firmware berada di [`Program_Utama_KRAI/Robot1/`](./Program_Utama_KRAI/Robot1/).

| Komponen | Perangkat / Modul | Fungsi Utama |
| :--- | :--- | :--- |
| **Kontroler Utama** | ESP32 (Bluetooth + I2C + UART1) | Menerima input stik PS3 DualShock (`Ps3Controller`), menghitung kinematika holonomic 360° dengan koreksi PID kompas, dan mengirim perintah paket biner ke Arduino Mega. |
| **Kontroler Aktuator** | Arduino Mega 2560 + PCA9685 (`0x40`) | Menggerakkan 4 motor roda omnidirectional/mecanum, motor lengan capit tombak & KFS, 3 relay pneumatik/aktuator, servo, serta membaca 2 limit switch umpan balik. |
| **Sensor & Umpan Balik** | CMPS12 (`0x60`), 2× Ultrasonik, 2× Limit Switch | Stabilisasi sudut heading (PID: `Kp=3.0, Ki=0.004, Kd=2.0`), auto-rotasi ±90° (`L3`/`R3`), deteksi kemiringan/roll, dan indikator LED baterai stik PS3. |
| **Failsafe** | Watchdog Komunikasi & Deteksi Disconnect | Menghentikan seluruh aktuator otomatis saat koneksi Bluetooth PS3 terputus atau Arduino Mega mengalami *freeze*. |

Detail pemetaan tombol kontroler PS3 dan prosedur mode pengujian (*Checking Mode*) tersedia di [`ROBOT 1 MANUAL BOOK.docx`](./ROBOT%201%20MANUAL%20BOOK.docx).

### Robot 2 (R2 — Otonom)

Program utama berada di [`Program_Utama_KRAI/python/`](./Program_Utama_KRAI/python/) dengan dukungan firmware mikrokontroler di [`Program_Utama_KRAI/python/Arduino.Main/`](./Program_Utama_KRAI/python/Arduino.Main/), [`STM32/`](./STM32/), dan [`Arduino/`](./Arduino/).

| Subsistem | Perangkat / Stack | Tanggung Jawab |
| :--- | :--- | :--- |
| **Otak Utama (High-Level)** | NVIDIA Jetson (Python 3) | State machine non-blocking (`ProsesUtama2.py`), PID adaptif + *Twiddle Auto-Tuner* (`GerakanDasar.py`), perencanaan rute Hutan Meihua (`MappingHutan.py`), *Optical Flow* (`MappingArena.py`), visi komputer (`InputKameraQR.py`, `InputKamera.py`), dan server telemetri (`TelemetriJetson.py`). |
| **Hub Sensor (Input)** | Arduino Mega (`/dev/ttyUSB0`) + Arduino Nano | Akuisisi kompas & pitch CMPS12 (400 kHz I2C, 100 Hz), ultrasonik dengan filter median + *spike rejection*, sensor proximity, tombol Start/Reset (via Nano `Serial2`), serta *Watchdog Reset* anti-freeze (`'R'`). |
| **Kontroler Aktuator (Output)** | Arduino Due / Mega (`/dev/ttyACM0`) + PCA9685 | Penerima array 15 channel aktuator (4 motor roda Mecanum + 2 motor *Power Window* naik-turun + 1 kanal PCA9685 + 3 relay aktif-LOW) dengan *acceleration ramping* 200 ms dan failsafe 300 ms. |
| **Subsistem STM32F4** | STM32F407VET6 / VGT6 (CubeIDE HAL & Arduino) | Driver presisi sensor laser ToF **VL53L1X** (`zvl53l1x.c/.h`, I2C1 + USB CDC 168 MHz) serta eksperimen kontrol kecepatan 4 motor Mecanum berbasis quadrature encoder (514 PPR) + PID. |

### Diagram Alir & Komunikasi Sistem

```mermaid
flowchart LR
    subgraph R2["Robot 2 (Otonom)"]
        NANO["Arduino Nano\n(Start / Reset)"] -->|UART 9600| MEGA_IN["Arduino Mega\n(Sensor Hub)"]
        SENS["CMPS12 + Ultrasonik\n+ Proximity"] --> MEGA_IN
        MEGA_IN -->|"Binary 39B @ 50Hz\n/dev/ttyUSB0"| JETSON["NVIDIA Jetson\n(ProsesUtama2.py)"]
        CAM["USB / CSI Camera\n(QR & CNN KFS)"] --> JETSON
        STM["STM32F407\n(VL53L1X ToF / Encoder)"] -.->|"USB CDC / UART"| JETSON
        JETSON -->|"Binary 35B @ 115200\n/dev/ttyACM0"| DUE_OUT["Arduino Due / Mega\n(Actuator + Ramping)"]
        DUE_OUT --> ACT["4× Mecanum + 2× Power Window\n+ PCA9685 + 3× Relay"]
    end

    subgraph MON["Stasiun Operator (Laptop)"]
        JETSON <-->|"UDP :5006 Discovery\nTCP :5005 JSON 20Hz"| DASH["MonitorDasbor2.py\n(PyQt6 + Remote Config)"]
    end

    subgraph R1["Robot 1 (Manual / Semi-Otonom)"]
        PS3["PS3 DualShock\n(Bluetooth)"] --> ESP["ESP32 + CMPS12\n(Holonomic PID)"]
        ESP <-->|"Binary 39B\nUART 115200"| MEGA_R1["Arduino Mega R1\n+ PCA9685"]
    end
```

---

## Struktur Direktori

```text
NANOPA/
├── Program_Utama_KRAI/           # Kode produksi utama Robot 1 & Robot 2
│   ├── python/                   # Otak utama R2 (Jetson) & firmware Arduino I/O
│   │   ├── MainFile/             # Entry point (ProsesUtama2.py), Input/Output, MonitorDasbor2.py
│   │   │   └── data_robot/       # State manager (robot_data.py), ConfigManager.py, config.json
│   │   ├── Arduino.Main/         # Firmware Mega Sensor Hub (Input.ino) & Due Aktuator (Output.ino)
│   │   ├── GerakanDasar.py       # Kinematika Mecanum, PID Kompas/Jarak, & PIDTwiddleTuner
│   │   ├── GerakanAmbilPasangRakitSenjata.py  # State machine perakitan tombak (Zona 1)
│   │   ├── GerakanNaikTurun.py   # State machine panjat/turun blok Meihua (Zona 2)
│   │   ├── GerakanAmbilKFS.py    # State machine pengambilan KFS
│   │   ├── MappingHutan.py       # Peta 12-blok Meihua & kalkulasi rute naik/turun
│   │   ├── MappingArena.py       # Visual odometry (Optical Flow)
│   │   ├── InputKameraQR.py      # Deteksi QR Code real-time multithread (OpenCV + PyZbar)
│   │   ├── InputKamera.py        # Deteksi objek berbasis HSV + kalibrasi trackbar
│   │   ├── TelemetriJetson.py    # Server telemetri UDP/TCP & remote config updater
│   │   ├── ManualControl.py      # GUI CustomTkinter kendali manual 15-channel + Phone Link
│   │   └── Zona3.py              # State machine navigasi tanjakan & Zona 3
│   ├── Robot1/                   # Firmware Robot 1
│   │   ├── ESP32/                # Bluetooth PS3, CMPS12 PID, failsafe, & pengiriman paket biner
│   │   └── ARDUINO_MEGA/         # Eksekutor motor, PCA9685, relay, servo, & feedback limit switch
│   ├── arduino/                  # Kerangka modul Arduino per zona
│   └── latihan/                  # Utilitas kalibrasi & uji 10-13 motor serial
├── STM32/                        # Proyek STM32CubeIDE (STM32F407VGTx HAL)
│   └── STM32_NANOPA1/            # Driver VL53L1X ToF (I2C1) + USB CDC Virtual COM Port
├── Arduino/                      # Eksperimen & unit test firmware (STM32-Arduino, ESP32, Sensor)
│   ├── Ardin/                    # Kontrol kecepatan PID 4 motor Mecanum STM32 (514 PPR)
│   ├── STM32/                    # Uji CMPS12, Encoder, PID 1/2/4 motor, VL53L1X, PS3
│   └── tes_sensor/               # Uji kombinasi sensor ultrasonik, proximity, & RX/TX Mega/Nano
├── Python/                       # Pipeline Computer Vision & Deep Learning (KFS 30-Class CNN)
│   ├── tes1.py                   # Generator augmentasi dataset KFS (rotasi, zoom, brightness, noise)
│   ├── 3_training_cnn.py         # Training Transfer Learning MobileNetV3Small (30 kelas)
│   ├── 4_test_webcam.py          # Deteksi real-time (4-Point Perspective Warp + inferensi CNN)
│   ├── Data sheet/               # 30 kelas simbol KFS (real_01..15 & fake_01..15)
│   └── tes 1/                    # Simulasi visualisasi 8 sensor R2 berbasis Pygame
├── Elektronika/                  # Desain PCB (DipTrace .dip, KiCad, SKiDL, PDF/PPTX layout)
├── Flowchar Umum/                # Diagram alur umum R1 & R2 (.svg, .png, .pptx)
├── HTML/                         # Aplikasi web Timer Resmi Pertandingan KRAI (index.html)
├── docs/                         # Aset dokumentasi (logo & render CAD robot)
├── RISET.md                      # Artikel riset untuk Portal Inovasi & Riset UKM Robotech Tadulako
├── requirements.txt              # Daftar dependensi Python
├── CONTRIBUTING.md               # Panduan kontribusi & standar keselamatan pengembangan
├── CHANGELOG.md                  # Catatan riwayat perubahan versi
├── SECURITY.md                   # Kebijakan keamanan kredensial & keselamatan operasional robot
└── LICENSE                       # Lisensi MIT
```

---

## Protokol Komunikasi Serial Biner

Seluruh komunikasi serial berkecepatan tinggi (`115200 bps`) antara **Jetson ↔ Arduino Mega/Due** serta **ESP32 ↔ Arduino Mega (R1)** menggunakan bingkai biner deterministik dengan verifikasi integritas **XOR Checksum**:

```text
+-----------+-----------+-----------------------------+----------+-----------+-----------+
| Header 1  | Header 2  | Payload (Little-Endian)     | Checksum | Trailer 1 | Trailer 2 |
|   0xAA    |   0x55    | N × int16_t (2N bytes)      | XOR Byte |   0x0D    |   0x0A    |
+-----------+-----------+-----------------------------+----------+-----------+-----------+
```

| Jalur Komunikasi | Jumlah Kanal (`N`) | Ukuran Paket | Frekuensi / Failsafe |
| :--- | :---: | :---: | :--- |
| **Mega Sensor → Jetson** (`Input.py`) | 17 (`<17h`, 34 B) | 39 byte | 50 Hz · Auto-reconnect & kirim `'R'` (WDT reset) jika timeout > 1.5 s |
| **Jetson → Due/Mega Aktuator** (`Output.py`) | 15 (`<15h`, 30 B) | 35 byte | On-change / 100 Hz · Failsafe motor OFF jika tanpa paket > 300 ms |
| **ESP32 → Mega R1** (`Robot1/ESP32`) | 17 (`<17h`, 34 B) | 39 byte | 20 Hz (50 ms) · Failsafe otomatis saat PS3 disconnect / Mega freeze |

### Pemetaan Kanal Output R2 (`MotorCommand.get_array_output`)

| Index | Aktuator | Rentang Nilai | Keterangan |
| :---: | :--- | :---: | :--- |
| `0` | Power Window Kanan (`mDorong1`) | `-255 .. 255` | Pengangkat/pendorong sisi kanan (ramping 200 ms) |
| `1` | Power Window Kiri (`mDorong2`) | `-255 .. 255` | Pengangkat/pendorong sisi kiri (ramping 200 ms) |
| `2..5` | Motor Roda `FR`, `FL`, `BR`, `BL` | `-255 .. 255` | 4 motor penggerak Mecanum (ramping 200 ms) |
| `6` | Motor PCA9685 (`pca_motor`) | `-4095 .. 4095` | Kanal PWM 12-bit 1.6 kHz via I2C `0x40` |
| `7` | Relay 1 (`CapitTombakNaikTurun`) | `0` / `1` | Active-LOW — penggerak naik/turun capit tombak |
| `8` | Relay 2 (`CapitTombakJepit`) | `0` / `1` | Active-LOW — mekanisme jepit/lepas tombak |
| `9` | Relay 3 (`relayCapitKFSJepit`) | `0` / `1` | Active-LOW — aktuator capit KFS |
| `10..14` | Cadangan (*Unused*) | `0` | Slot ekspansi aktuator |

---

## Subsistem Computer Vision & AI (KFS Classifier)

Simbol pada blok KFS menggunakan aksara kuno *Oracle Bone Script* (甲骨文) yang tidak dapat dibaca oleh OCR Mandarin standar (lihat analisis lengkap di [`ComputerVision.pdf`](./ComputerVision.pdf)). Tim NANOPA mengimplementasikan pendekatan **2 tahap** di direktori [`Python/`](./Python/):

1. **Deteksi & Pelurusan Perspektif (`4_test_webcam.py`):** *Adaptive Gaussian Thresholding* → pencarian kontur segiempat (`approxPolyDP` 4 sudut, area > 2000 px²) → *Four-Point Perspective Transform* untuk menghasilkan potongan persegi lurus.
2. **Klasifikasi CNN 30-Kelas (`3_training_cnn.py`):**
   - **Arsitektur:** Transfer Learning `MobileNetV3Small` (`weights='imagenet'`, *frozen base*), input `128×128×3`, augmentasi *in-model* (`RandomFlip`, `RandomRotation`, `RandomZoom`, `RandomContrast`), `GlobalAveragePooling2D`, `Dropout(0.2)`, dan `Dense(30, activation='softmax')`.
   - **Dataset:** 30 kelas (`real_01`–`real_15` dan `fake_01`–`fake_15`). Skrip [`Python/tes1.py`](./Python/tes1.py) mengaugmentasi tiap gambar master menjadi 50 variasi (rotasi ±20°, zoom 0.8–1.2×, brightness 0.5–1.5×, Gaussian noise) sehingga total ~1.530 sampel.
   - **Pelatihan:** Optimizer `Adam(lr=1e-3)`, `categorical_crossentropy`, `EarlyStopping(patience=5)`, dan `ModelCheckpoint`.

> **Catatan Git:** Gambar hasil augmentasi (`aug_*.png`) dan bobot model terlatih (`*.keras`) dimasukkan ke `.gitignore` agar ukuran repositori tetap ringan. Jalankan `tes1.py` lalu `3_training_cnn.py` untuk mereproduksi model secara lokal.

---

## Desain Elektronika & PCB

Seluruh berkas desain perangkat keras tersedia di folder [`Elektronika/`](./Elektronika/):

- **PCB Mainboard Arduino Due & Sensor** (`arduino due.dip`, `arduino due fix.pdf`, `arduino due_sensor.dip`, `sensor.dip`, `sensor.pdf`, `sensor bottom.pdf`).
- **PCB STM32F407VET6 Robot 2** (`PCB STM32 Robot 2.pdf`, `PCB STM32 Robot 2.pptx`, pinout `STM32F407VET6_STM32F4XX_M-3.jpg`).
- **Power Supply Robot 2** (`POWER SUPPLY ROBOT 2fix.pdf`).
- **Eksperimen KiCad & SKiDL** (`Elektronika/tes deign pcb 1/design1.py` untuk generator netlist STM32 + 4 motor + 4 encoder; `Elektronika/tes deign pcb 2/pcb2/`).

---

## Perangkat Lunak Pendukung & Utilitas

| Utilitas | Lokasi | Deskripsi |
| :--- | :--- | :--- |
| **Dashboard Telemetri PyQt6** | [`Program_Utama_KRAI/python/MainFile/MonitorDasbor2.py`](./Program_Utama_KRAI/python/MainFile/MonitorDasbor2.py) | Pemantauan sensor, PWM motor, state machine, status hardware real-time, mode Dark/Light, dan *auto-discovery* Jetson via UDP. |
| **Master Kontrol Manual GUI** | [`Program_Utama_KRAI/python/ManualControl.py`](./Program_Utama_KRAI/python/ManualControl.py) | Kendali manual 15 channel motor/relay, uji kinematika Mecanum, monitoring baterai, dan server TCP *Phone Link*. |
| **Timer Pertandingan KRAI** | [`HTML/index.html`](./HTML/index.html) | Papan timer berbasis browser (Waktu Persiapan `01:00` & Waktu Permainan `03:00`) untuk simulasi pertandingan Tim Merah vs Tim Biru. |
| **Simulasi Sensor 2D** | [`Python/tes 1/visualisasi.py`](./Python/tes%201/visualisasi.py) | Simulasi interaktif 8 posisi sensor R2 menggunakan Pygame (`W, A, S, D, Q, E, Z, C`). |
| **Generator QR Code** | [`Program_Utama_KRAI/python/generate_qr.py`](./Program_Utama_KRAI/python/generate_qr.py) | Membuat dokumen PDF QR Code kalibrasi untuk pengujian modul `InputKameraQR.py`. |

---

## Instalasi & Panduan Penggunaan

### 1. Prasyarat Lingkungan

- **Python:** `3.10` – `3.12`
- **Embedded Toolchain:** Arduino IDE 2.x (board Arduino AVR, SAM/Due, ESP32, STM32duino) dan STM32CubeIDE (untuk `STM32/STM32_NANOPA1`)
- **Pustaka Sistem (Linux/Jetson untuk PyZbar):**
  ```bash
  sudo apt-get update && sudo apt-get install -y libzbar0 python3-opencv
  ```

### 2. Instalasi Dependensi Python

```bash
python -m venv .venv

# Windows (PowerShell)
.\.venv\Scripts\Activate.ps1

# Linux / NVIDIA Jetson
source .venv/bin/activate

pip install --upgrade pip
pip install -r requirements.txt
```

### 3. Menjalankan Program Utama Robot 2 (di NVIDIA Jetson)

Pastikan Arduino Mega terhubung di `/dev/ttyUSB0` dan Arduino Due di `/dev/ttyACM0`, lalu jalankan:

```bash
cd Program_Utama_KRAI/python
python3 MainFile/ProsesUtama2.py
```

### 4. Menjalankan Dashboard Telemetri (di Laptop Operator)

Pastikan laptop dan Jetson berada pada jaringan Wi-Fi/LAN yang sama:

```bash
cd Program_Utama_KRAI/python
python MainFile/MonitorDasbor2.py
```

Dashboard akan otomatis mendeteksi broadcast UDP `NANOPA:NANOPA:5005` pada port `5006` dan terhubung ke TCP port `5005`.

### 5. Reproduksi Model CNN KFS

```bash
cd Python
python tes1.py            # 1. Augmentasi 30 kelas simbol KFS (50 gambar/kelas)
python 3_training_cnn.py  # 2. Training MobileNetV3Small -> model_kfs_fixed.keras
python 4_test_webcam.py   # 3. Pengujian inferensi webcam real-time
```

### 6. Flashing Firmware Mikrokontroler

- **Robot 1 (ESP32):** Buka `Program_Utama_KRAI/Robot1/ESP32/ESP32.ino` di Arduino IDE. Pastikan pustaka `Ps3Controller` terpasang dan MAC Address stik PS3 sudah disesuaikan.
- **Robot 1 (Arduino Mega):** Buka `Program_Utama_KRAI/Robot1/ARDUINO_MEGA/ARDUINO_MEGA.ino` (pustaka: `Adafruit_PWMServoDriver`, `Servo`).
- **Robot 2 (Mega Sensor Hub):** Flash `Program_Utama_KRAI/python/Arduino.Main/Input.ino`.
- **Robot 2 (Due/Mega Aktuator):** Aktifkan (uncomment) dan flash `Program_Utama_KRAI/python/Arduino.Main/Output.ino` atau `Output2.ino` sesuai revisi wiring relay/PCA9685.
- **STM32F407 ToF VL53L1X:** Buka proyek `STM32/STM32_NANOPA1` menggunakan **STM32CubeIDE**, build, dan flash melalui ST-Link.

---

## Konfigurasi Dinamis & Telemetri

Parameter kecepatan, batas PWM, sudut target, arena (`"merah"` / `"biru"`), titik referensi tombak, timing capit KFS, serta konstanta PID disimpan terpusat di:

- [`Program_Utama_KRAI/python/MainFile/data_robot/config.json`](./Program_Utama_KRAI/python/MainFile/data_robot/config.json)

`ConfigManager` memantau perubahan file secara dinamis (*hot-reload*) selama robot berjalan, dan `TelemetriJetson.py` mendukung perintah JSON `get_config` dan `update_config` dari stasiun operator tanpa perlu me-restart program utama.

---

## Keamanan & Keselamatan Operasional

- **Kredensial:** Jangan pernah melakukan commit file `.vscode/sftp.json`, kata sandi Wi-Fi, atau kredensial SSH Jetson ke repositori publik.
- **Keselamatan Fisik:** Selalu uji pergerakan motor dalam kondisi roda terangkat (*jack stand*) terlebih dahulu dan pastikan tombol **Emergency Stop / Master Reset** berfungsi sebelum mengaktifkan mode otonom.
- Lihat panduan lengkap di [`SECURITY.md`](./SECURITY.md) dan [`CONTRIBUTING.md`](./CONTRIBUTING.md).

---

## Kontribusi & Lisensi

- Dokumentasi artikel riset untuk katalog website **Inovasi & Riset UKM Robotech Tadulako** tersedia di [`RISET.md`](./RISET.md).
- Panduan kolaborasi, standar kode, dan konvensi commit tersedia di [`CONTRIBUTING.md`](./CONTRIBUTING.md).
- Riwayat rilis dan pembaruan tercatat di [`CHANGELOG.md`](./CHANGELOG.md).
- Proyek ini dilisensikan di bawah **MIT License** — lihat [`LICENSE`](./LICENSE) untuk detail lengkap.

---

<div align="center">
  <sub>Dikembangkan dengan dedikasi oleh <strong>Tim NANOPA — UKM Robotech Tadulako, Universitas Tadulako</strong> · KRAI 2026</sub>
</div>
#   N A N O P A - 2 0 2 6 
 
 
<p align="center">
  <img src="./docs/logo.png" alt="Logo Tim NANOPA Tadulako" width="180" />
</p>

<h1 align="center">NANOPA &mdash; KRAI 2026</h1>

<p align="center">
  <strong>Sistem Robotika Kolaboratif R1 &amp; R2 untuk Kontes Robot ABU Indonesia (KRAI) 2026</strong><br/>
  Divisi NANOPA &middot; UKM Robotech Tadulako &middot; Universitas Tadulako
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Kompetisi-KRAI%202026-D32F2F?style=flat-square" alt="KRAI 2026" />
  <img src="https://img.shields.io/badge/Hardware-Jetson%20%7C%20STM32F4%20%7C%20ESP32%20%7C%20Arduino-1976D2?style=flat-square" alt="Hardware Stack" />
  <img src="https://img.shields.io/badge/Software-Python%203%20%7C%20C%2FC%2B%2B%20%7C%20TensorFlow%20%7C%20OpenCV-2E7D32?style=flat-square" alt="Software Stack" />
  <img src="https://img.shields.io/badge/Lisensi-MIT-F9A825?style=flat-square" alt="MIT License" />
</p>

<p align="center">
  <a href="#tentang-proyek">Tentang</a> &bull;
  <a href="#arsitektur-sistem">Arsitektur</a> &bull;
  <a href="#struktur-direktori">Struktur</a> &bull;
  <a href="#protokol-komunikasi-serial">Protokol</a> &bull;
  <a href="#computer-vision-dan-ai">Vision &amp; AI</a> &bull;
  <a href="#instalasi-dan-penggunaan">Instalasi</a> &bull;
  <a href="./RISET.md">Artikel Riset</a>
</p>

---

## Tentang Proyek

**NANOPA** adalah proyek pengembangan robotika kompetisi oleh **Tim NANOPA — UKM Robotech Tadulako, Universitas Tadulako** untuk **Kontes Robot ABU Indonesia (KRAI) 2026** (tema ABU Robocon 2026 *Kung Fu Quest*).

Sistem terdiri dari dua robot yang bekerja kolaboratif melintasi tiga zona pertandingan:

- **Zona 1 (Martial Club):** Pengambilan *Staff* (R1) dan *Spearhead* (R2), dilanjutkan perakitan senjata utuh dengan sinkronisasi ultrasonik, kompas, dan QR Code.
- **Zona 2 (Meihua Forest):** Navigasi otonom R2 melintasi 12 blok bertingkat (`20 / 40 / 60 cm`) untuk mendeteksi serta mengambil **KFS (*Kung Fu Scroll*)** asli dan menghindari *Fake KFS*, sementara R1 menyusuri *R1 Pathway*.
- **Zona 3 (Arena Battle):** Pendakian tanjakan arena utama untuk eksekusi strategi *Attack*, *Scoring*, serta kolaborasi *Assist R2* (*Megazord Bergabung*) pada *Tic-Tac-Toe Rack*.

<p align="center">
  <img src="./docs/cover.jpeg" alt="Desain Mekanik 3D Robot NANOPA" width="560" />
  <br/>
  <sub><em>Desain mekanik 3D robot NANOPA: penggerak mecanum, mekanisme pengangkat, dan lengan aktuator.</em></sub>
</p>

---

## Arsitektur Sistem

### Robot 1 (Manual dan Semi-Otonom)

Firmware berada di [`Program_Utama_KRAI/Robot1/`](./Program_Utama_KRAI/Robot1/) dengan panduan operator di [`ROBOT 1 MANUAL BOOK.docx`](./ROBOT%201%20MANUAL%20BOOK.docx).

| Subsistem | Perangkat | Fungsi Utama |
| :--- | :--- | :--- |
| **Kontroler Utama** | ESP32 (Bluetooth, I2C, UART) | Input stik PS3 (`Ps3Controller`), kinematika holonomic 360°, PID heading kompas (`Kp=3.0, Ki=0.004, Kd=2.0`), auto-turn ±90° (`L3`/`R3`). |
| **Eksekutor Aktuator** | Arduino Mega 2560 + PCA9685 (`0x40`) | 4 motor roda, motor capit tombak & KFS, 3 relay pneumatik, servo, dan pembacaan 2 limit switch. |
| **Sensor & Failsafe** | CMPS12 (`0x60`), 2× Ultrasonik, LED | Stabilisasi orientasi, indikator baterai stik PS3, *Checking Mode*, dan stop otomatis saat PS3/Mega terputus. |

### Robot 2 (Otonom)

Kode utama berada di `Program_Utama_KRAI/python/`, didukung proyek firmware di [`STM32/`](./STM32/) dan [`Arduino/`](./Arduino/).

| Subsistem | Perangkat / Stack | Fungsi Utama |
| :--- | :--- | :--- |
| **Otak Utama** | NVIDIA Jetson (Python 3) | State machine non-blocking (`ProsesUtama2.py`), PID + *Twiddle Auto-Tuner* (`GerakanDasar.py`), *hot-reload* `config.json`, rute Meihua 12-blok, visi QR/HSV, dan server telemetri. |
| **Sensor Hub (Input)** | Arduino Mega (`/dev/ttyUSB0`) + Nano | Kompas & pitch `CMPS12` (I2C 400 kHz), ultrasonik filter median + *spike rejection*, proximity, tombol Start/Reset, dan *Watchdog Reset* (`'R'`). |
| **Aktuator (Output)** | Arduino Due / Mega (`/dev/ttyACM0`) + PCA9685 | 4 motor Mecanum, 2 motor *Power Window* panjat blok, 1 kanal PCA9685 (1.6 kHz), 3 relay aktif-LOW, *ramping* 200 ms, dan *failsafe* 300 ms. |
| **Subsistem STM32F4** | STM32F407VET6 / VGT6 | Driver laser ToF **VL53L1X** (`zvl53l1x.c/.h`, 168 MHz, USB CDC) serta eksperimen PID kecepatan 4 motor berbasis encoder (`514 PPR`). |

### Diagram Komunikasi Sistem

```mermaid
flowchart TB
    subgraph R2["Robot 2 (Otonom)"]
        direction TB
        SENS["CMPS12 + Ultrasonik + Proximity + Nano"] --> MEGA_IN["Arduino Mega<br/>(Sensor Hub)"]
        CAM["Kamera USB / CSI<br/>(QR PyZbar & CNN KFS)"] --> JETSON["NVIDIA Jetson<br/>(ProsesUtama2.py)"]
        MEGA_IN -->|"Biner 39B @ 50Hz<br/>/dev/ttyUSB0"| JETSON
        STM["STM32F407<br/>(VL53L1X ToF / Encoder)"] -.->|"USB CDC / UART"| JETSON
        JETSON -->|"Biner 35B @ 115200<br/>/dev/ttyACM0"| DUE_OUT["Arduino Due / Mega<br/>(Ramping 200ms + Failsafe)"]
        DUE_OUT --> ACT["4x Mecanum + 2x Power Window<br/>+ PCA9685 + 3x Relay"]
    end

    subgraph MON["Stasiun Operator"]
        DASH["MonitorDasbor2.py (PyQt6)<br/>Live Telemetry & Remote Config"]
    end

    subgraph R1["Robot 1 (Manual / Semi-Otonom)"]
        direction LR
        PS3["PS3 DualShock"] -->|Bluetooth| ESP["ESP32 + CMPS12<br/>(Holonomic PID)"]
        ESP <-->|"Biner 39B<br/>UART 115200"| MEGA_R1["Arduino Mega R1<br/>+ PCA9685"]
    end

    JETSON <-->|"UDP :5006 Discovery<br/>TCP :5005 JSON 20Hz"| DASH
```

---

## Struktur Direktori

```text
NANOPA/
├── Program_Utama_KRAI/   # Program utama R1 (ESP32/Mega) & R2 (Jetson/Due)
├── STM32/                # Proyek STM32CubeIDE (STM32F407 + VL53L1X ToF)
├── Arduino/              # Unit test STM32-Arduino (PID encoder, CMPS12, ToF)
├── Python/               # Dataset 30 kelas & training CNN KFS (MobileNetV3)
├── Elektronika/          # Desain PCB DipTrace (.dip), KiCad, SKiDL, & PDF
├── Flowchar Umum/        # Flowchart strategi R1 & R2 (.svg, .png, .pptx)
├── HTML/                 # Timer resmi pertandingan KRAI berbasis web
├── docs/                 # Aset gambar dokumentasi (logo & render 3D)
├── RISET.md              # Artikel riset untuk portal UKM Robotech Tadulako
├── requirements.txt      # Daftar dependensi Python
└── LICENSE               # Lisensi MIT
```

<details>
<summary><strong>Lihat rincian modul penting di dalam proyek</strong></summary>

| Path | Peran |
| :--- | :--- |
| `Program_Utama_KRAI/python/MainFile/ProsesUtama2.py` | Entry point program utama Robot 2 (NVIDIA Jetson) |
| `Program_Utama_KRAI/python/MainFile/MonitorDasbor2.py` | Dashboard telemetri PyQt6 dengan *auto-discovery* UDP & *remote config* |
| `Program_Utama_KRAI/python/MainFile/data_robot/config.json` | Konfigurasi dinamis arena, kecepatan, timing capit, dan gain PID |
| `Program_Utama_KRAI/python/GerakanDasar.py` | Kinematika Mecanum, `PIDController`, dan `PIDTwiddleTuner` |
| `Program_Utama_KRAI/python/GerakanAmbilPasangRakitSenjata.py` | State machine pengambilan & perakitan tombak (Zona 1) |
| `Program_Utama_KRAI/python/GerakanNaikTurun.py` & `MappingHutan.py` | Navigasi & pemetaan elevasi 12 blok Hutan Meihua (Zona 2) |
| `Program_Utama_KRAI/python/GerakanAmbilKFS.py` & `Zona3.py` | State machine pengambilan KFS & pendakian Zona 3 |
| `Program_Utama_KRAI/python/InputKameraQR.py` & `MappingArena.py` | Deteksi QR Code multithread (PyZbar) & *Visual Odometry* (*Optical Flow*) |
| `Program_Utama_KRAI/python/TelemetriJetson.py` & `ManualControl.py` | Server telemetri UDP/TCP & GUI kontrol manual 15-channel |
| `Program_Utama_KRAI/python/Arduino.Main/Input.ino` & `Output.ino` | Firmware Sensor Hub (Mega) & Kontroler Aktuator (Due/Mega) |
| [`Program_Utama_KRAI/Robot1/`](./Program_Utama_KRAI/Robot1/) | Firmware ESP32 (PS3 + CMPS12) dan Arduino Mega untuk Robot 1 |
| [`STM32/STM32_NANOPA1/`](./STM32/STM32_NANOPA1/) | Proyek STM32CubeIDE (STM32F407VGTx HAL + driver `zvl53l1x`) |
| [`Python/3_training_cnn.py`](./Python/3_training_cnn.py) & [`4_test_webcam.py`](./Python/4_test_webcam.py) | Training & uji webcam klasifikasi simbol KFS 30 kelas |

</details>

---

## Protokol Komunikasi Serial

Seluruh komunikasi serial kecepatan tinggi (`115200 bps`) memakai paket biner *little-endian* dengan integritas **XOR Checksum**:

| Bagian | Byte / Format | Ukuran | Keterangan |
| :--- | :--- | :---: | :--- |
| **Header** | `0xAA` `0x55` | 2 byte | Penanda awal paket |
| **Payload** | `N × int16_t` (`<Nh`) | `2N` byte | Data sensor (`N=17`) atau perintah aktuator (`N=15`) |
| **Checksum** | `XOR` seluruh byte payload | 1 byte | Validasi bebas korupsi noise motor |
| **Trailer** | `0x0D` `0x0A` | 2 byte | Penanda akhir paket (`\r\n`) |

### Ringkasan Jalur Komunikasi

| Jalur | Kanal (`N`) | Ukuran Paket | Frekuensi & Failsafe |
| :--- | :---: | :---: | :--- |
| **Mega Sensor → Jetson** (`Input.py`) | 17 | 39 byte | 50 Hz · Auto-reconnect & kirim `'R'` (WDT reset) jika timeout > 1.5 s |
| **Jetson → Due Aktuator** (`Output.py`) | 15 | 35 byte | On-change / 100 Hz · Motor stop otomatis jika timeout > 300 ms |
| **ESP32 → Mega R1** (`Robot1/ESP32`) | 17 | 39 byte | 20 Hz · Failsafe saat PS3 terputus atau Mega freeze |

<details>
<summary><strong>Lihat pemetaan 15 kanal output aktuator R2</strong></summary>

| Index | Aktuator | Rentang | Fungsi |
| :---: | :--- | :---: | :--- |
| `0` | `mDorong1` (Power Window Kanan) | `-255 .. 255` | Pengangkat/pendorong sisi kanan (ramping 200 ms) |
| `1` | `mDorong2` (Power Window Kiri) | `-255 .. 255` | Pengangkat/pendorong sisi kiri (ramping 200 ms) |
| `2..5` | Motor Roda `FR`, `FL`, `BR`, `BL` | `-255 .. 255` | 4 roda Mecanum (ramping 200 ms) |
| `6` | `pca_motor` (PCA9685) | `-4095 .. 4095` | Kanal PWM 12-bit 1.6 kHz via I2C `0x40` |
| `7` | Relay 1 (`CapitTombakNaikTurun`) | `0` / `1` | Active-LOW — naik/turun capit tombak |
| `8` | Relay 2 (`CapitTombakJepit`) | `0` / `1` | Active-LOW — jepit/lepas tombak |
| `9` | Relay 3 (`relayCapitKFSJepit`) | `0` / `1` | Active-LOW — aktuator capit KFS |
| `10..14` | Cadangan | `0` | Slot ekspansi |

</details>

---

## Computer Vision dan AI

Simbol blok KFS menggunakan aksara *Oracle Bone Script* (甲骨文) yang tidak didukung OCR standar (kajian lengkap di [`ComputerVision.pdf`](./ComputerVision.pdf)). Implementasi pada direktori [`Python/`](./Python/) menggunakan pipeline 2 tahap:

1. **Deteksi & Pelurusan Perspektif ([`4_test_webcam.py`](./Python/4_test_webcam.py)):** *Adaptive Gaussian Thresholding* → pencarian kontur 4 sudut (`approxPolyDP`) → *Four-Point Perspective Transform*.
2. **Klasifikasi CNN 30-Kelas ([`3_training_cnn.py`](./Python/3_training_cnn.py)):** Transfer learning **`MobileNetV3Small`** (*frozen ImageNet base*, input `128×128×3`, augmentasi *in-model*, `GlobalAveragePooling2D`, `Dropout(0.2)`, `Dense(30, softmax)`) untuk membedakan `real_01..15` dan `fake_01..15`.

> **Catatan:** Gambar augmentasi (`aug_*.png`) dan bobot `.keras` dikecualikan di [`.gitignore`](./.gitignore) agar repositori tetap ringan. Jalankan `tes1.py` lalu `3_training_cnn.py` untuk mereproduksi model secara lokal.

---

## Elektronika dan Utilitas

| Kategori | Lokasi | Keterangan |
| :--- | :--- | :--- |
| **Desain PCB & Power** | [`Elektronika/`](./Elektronika/) | Layout DipTrace (`.dip`), KiCad, netlist SKiDL, PCB Arduino Due, Sensor Board, PCB STM32 Robot 2, & Power Supply |
| **Flowchart Strategi** | [`Flowchart Nanopa.pdf`](./Flowchart%20Nanopa.pdf) & [`Flowchart 2.pdf`](./Flowchart%202.pdf) | Diagram alir lengkap Zona 1–3 dan arsitektur Input–Proses–Output |
| **Timer Pertandingan** | [`HTML/index.html`](./HTML/index.html) | Timer web resmi KRAI (Persiapan `01:00` & Permainan `03:00`, Tim Merah vs Biru) |
| **Simulasi Sensor 2D** | [`Python/tes 1/visualisasi.py`](./Python/tes%201/visualisasi.py) | Visualisasi 8 posisi sensor R2 berbasis Pygame (`W, A, S, D, Q, E, Z, C`) |
| **Manual Operator R1** | [`ROBOT 1 MANUAL BOOK.docx`](./ROBOT%201%20MANUAL%20BOOK.docx) | Pemetaan lengkap tombol stik PS3 & mode pengujian aktuator |

---

## Instalasi dan Penggunaan

### 1. Prasyarat dan Dependensi Python

Dibutuhkan **Python 3.10–3.12**, **Arduino IDE 2.x** (AVR, SAM/Due, ESP32, STM32duino), dan **STM32CubeIDE**. Untuk Linux/Jetson, pasang pustaka `libzbar0` terlebih dahulu:

```bash
sudo apt-get update && sudo apt-get install -y libzbar0 python3-opencv
```

Buat virtual environment lalu instal dependensi dari [`requirements.txt`](./requirements.txt):

```bash
python -m venv .venv

# Windows (PowerShell)
.\.venv\Scripts\Activate.ps1

# Linux / NVIDIA Jetson
source .venv/bin/activate

pip install --upgrade pip
pip install -r requirements.txt
```

### 2. Menjalankan Sistem Robot 2 & Telemetri

```bash
# Di NVIDIA Jetson (pastikan Mega di /dev/ttyUSB0 & Due di /dev/ttyACM0)
cd Program_Utama_KRAI/python
python3 MainFile/ProsesUtama2.py

# Di Laptop Operator (jaringan Wi-Fi/LAN yang sama)
cd Program_Utama_KRAI/python
python MainFile/MonitorDasbor2.py
```

### 3. Reproduksi Model CNN KFS

```bash
cd Python
python tes1.py            # 1. Augmentasi 30 kelas simbol KFS (50 variasi/kelas)
python 3_training_cnn.py  # 2. Training MobileNetV3Small -> model_kfs_fixed.keras
python 4_test_webcam.py   # 3. Pengujian inferensi webcam real-time
```

<details>
<summary><strong>Panduan flashing firmware mikrokontroler (ESP32, Mega, Due, STM32)</strong></summary>

- **Robot 1 — ESP32:** Flash [`Program_Utama_KRAI/Robot1/ESP32/ESP32.ino`](./Program_Utama_KRAI/Robot1/ESP32/ESP32.ino) (pustaka: `Ps3Controller`, sesuaikan MAC Address stik PS3).
- **Robot 1 — Arduino Mega:** Flash [`Program_Utama_KRAI/Robot1/ARDUINO_MEGA/ARDUINO_MEGA.ino`](./Program_Utama_KRAI/Robot1/ARDUINO_MEGA/ARDUINO_MEGA.ino) (pustaka: `Adafruit_PWMServoDriver`, `Servo`).
- **Robot 2 — Mega Sensor Hub:** Flash `Program_Utama_KRAI/python/Arduino.Main/Input.ino`.
- **Robot 2 — Due/Mega Aktuator:** Aktifkan kode dan flash `Program_Utama_KRAI/python/Arduino.Main/Output.ino` atau `Output2.ino` sesuai revisi wiring.
- **STM32F407 ToF VL53L1X:** Buka [`STM32/STM32_NANOPA1`](./STM32/STM32_NANOPA1/) di **STM32CubeIDE**, build, dan flash melalui ST-Link.

</details>

---

## Dokumentasi, Keamanan dan Lisensi

- **Artikel Riset Portal:** [`RISET.md`](./RISET.md) — dokumentasi ringkas untuk katalog **Inovasi & Riset UKM Robotech Tadulako**.
- **Panduan Kontribusi:** [`CONTRIBUTING.md`](./CONTRIBUTING.md) — standar Git, gaya kode, dan *safety checklist* pengujian robot.
- **Keamanan & Failsafe:** [`SECURITY.md`](./SECURITY.md) — kebijakan kredensial (`.vscode/sftp.json`, `.env`) dan protokol keselamatan perangkat keras.
- **Riwayat Perubahan:** [`CHANGELOG.md`](./CHANGELOG.md) — catatan rilis versi proyek.
- **Lisensi:** Proyek ini dirilis di bawah **MIT License** — lihat [`LICENSE`](./LICENSE).

---

<p align="center">
  <sub>Dikembangkan oleh <strong>Tim NANOPA &mdash; UKM Robotech Tadulako, Universitas Tadulako</strong> &middot; KRAI 2026</sub>
</p>

---
title: "NANOPA — Sistem Robotika Kolaboratif R1 & R2 untuk KRAI 2026"
category: NANOPA
year: "2026"
authors: "Tim Divisi NANOPA (Muhammad Qhiran, dkk.) — UKM Robotech Tadulako"
description: "Pengembangan sistem dua robot terintegrasi (Robot 1 manual-PID berbasis ESP32 dan Robot 2 otonom berbasis NVIDIA Jetson, Arduino Mega/Due, STM32F407, serta klasifikasi simbol KFS CNN MobileNetV3Small 30-kelas) untuk Kontes Robot ABU Indonesia (KRAI) 2026."
tags: [KRAI 2026, NVIDIA Jetson, STM32F407, ESP32, Computer Vision, MobileNetV3, PID Control, Telemetri PyQt6, PCB]
status: published
version: v1.0.0
cover: ./docs/cover.jpeg
demo_url: ""
---

# NANOPA — Sistem Robotika Kolaboratif R1 & R2 untuk KRAI 2026

> Dokumen `RISET.md` ini dirancang khusus untuk ditampilkan pada portal **Inovasi & Riset UKM Robotech Tadulako** (terpisah dari `README.md` teknis di GitHub).

## 1. Latar Belakang & Tujuan

**Kontes Robot ABU Indonesia (KRAI) 2026** (mengadaptasi tema ABU Robocon 2026 *Kung Fu Quest*) menuntut koordinasi cepat dan presisi antara dua robot — **Robot 1 (R1)** dan **Robot 2 (R2)** — untuk menyelesaikan rangkaian misi lintas tiga zona arena:

1. **Zona 1 (*Martial Club — Assembly*):** Pengambilan tongkat (*Staff*) oleh R1 dan mata tombak (*Spearhead*) oleh R2, diikuti proses perakitan senjata secara kolaboratif sebelum R1 dan R2 keluar menuju zona berikutnya.
2. **Zona 2 (*Meihua Forest*):** Navigasi otonom R2 melintasi 12 blok bertingkat dengan variasi ketinggian `20 cm`, `40 cm`, dan `60 cm` untuk mengidentifikasi serta mengambil **KFS (*Kung Fu Scroll*)** asli dan menghindari KFS palsu (*Fake KFS*), sementara R1 menyusuri *R1 Pathway* di tepi hutan untuk mengambil R1 KFS.
3. **Zona 3 (*Arena — Battle & Scoring*):** Pendakian tanjakan arena utama untuk eksekusi strategi *Attack*, *Scoring*, serta manuver kolaborasi *Assist R2* (*Megazord Bergabung*) guna menempatkan KFS pada *Tic-Tac-Toe Rack*.

Tantangan teknis utama yang diselesaikan pada riset **NANOPA 2026** meliputi:

- **Kendali gerak holonomic/mecanum stabil** dengan koreksi heading kompas `CMPS12` dan optimasi parameter PID adaptif.
- **Mekanisme panjat-turun blok bertingkat** di Hutan Meihua menggunakan penggerak *Power Window* yang disinkronkan dengan sensor jarak bawah serta pembacaan kemiringan (*pitch*).
- **Pengenalan simbol kuno (*Oracle Bone Script* / 甲骨文)** pada blok KFS yang tidak dapat ditangani oleh OCR Mandarin konvensional, sehingga membutuhkan model klasifikasi *Computer Vision* berbasis CNN ringan untuk *edge device*.
- **Keandalan komunikasi multi-mikrokontroler** berkecepatan tinggi dengan proteksi integritas data (*XOR Checksum*), *watchdog anti-freeze*, *failsafe* otomatis, serta pemantauan telemetri dan *tuning* parameter jarak jauh secara *real-time*.

**Target Performa Sistem:**
- Siklus komunikasi sensor-aktuator deterministik pada `50–100 Hz` (`115200 bps`) dengan verifikasi CRC dan pemulihan otomatis (*auto-reconnect* / WDT reset `15 ms`).
- Latensi inferensi klasifikasi 30 kelas simbol KFS yang ringan pada resolusi `128×128 px` menggunakan *Transfer Learning* `MobileNetV3Small`.
- Pembaruan konfigurasi arena, batas PWM, timing aktuator, dan konstanta PID tanpa perlu menghentikan atau mem-flash ulang program utama.

---

## 2. Arsitektur Sistem

Sistem NANOPA memisahkan komputasi tingkat tinggi (*perception*, *state machine*, *planning*, dan *telemetry*) dari kontrol perangkat keras waktu nyata (*sensor acquisition*, *PWM ramping*, dan *failsafe*).

| Subsistem | Komponen / Stack | Keterangan |
| :--- | :--- | :--- |
| **Otak Utama R2 (High-Level)** | NVIDIA Jetson · Python 3 (`ProsesUtama2.py`) | Eksekusi *non-blocking state machine* terpusat (`SystemState`), PID adaptif + *Twiddle Auto-Tuner*, *hot-reload* `config.json`, perencanaan rute Meihua 12-blok, dan *Visual Odometry*. |
| **Sensor Hub R2 (Input)** | Arduino Mega (`/dev/ttyUSB0`) + Arduino Nano | Akuisisi kompas & *pitch* `CMPS12` (I2C 400 kHz, 100 Hz), ultrasonik dengan filter median + *spike rejection*, proximity capit, tombol Start/Reset (via Nano UART), dan *Watchdog Reset*. |
| **Kontroler Aktuator R2 (Output)** | Arduino Due / Mega (`/dev/ttyACM0`) + PCA9685 | Penggerak 4 motor roda Mecanum (FR, FL, BR, BL), 2 motor *Power Window* naik-turun, kanal PWM 12-bit PCA9685 (1.6 kHz), 3 relay aktif-LOW, *acceleration ramping* 200 ms, dan *failsafe* 300 ms. |
| **Subsistem Presisi STM32F4** | STM32F407VET6 / VGT6 (STM32CubeIDE HAL & Arduino) | Driver custom sensor jarak laser ToF **VL53L1X** (`zvl53l1x.c/.h`, I2C1 `0x52`, USB CDC, 168 MHz) serta eksperimen PID kecepatan 4 motor Mecanum berbasis quadrature encoder (`514 PPR`). |
| **Kontrol Utama R1 (Manual / Semi-Otonom)** | ESP32 + Stik PS3 Bluetooth + Arduino Mega + PCA9685 | Kinematika Holonomic 360° dengan koreksi PID kompas `CMPS12`, auto-rotasi ±90°, mode pengujian (*Checking Mode*), *failsafe* putus koneksi PS3/Mega, serta umpan balik 2 limit switch. |
| **Computer Vision & AI** | OpenCV, PyZbar, TensorFlow/Keras (`MobileNetV3Small`) | Deteksi QR Code multithread untuk sinkronisasi perakitan senjata (Zona 1), deteksi warna HSV, dan klasifikasi 30 kelas simbol KFS (15 *Real* + 15 *Fake*) dengan *4-Point Perspective Transform*. |
| **Telemetri & Stasiun Operator** | UDP Broadcast (`:5006`) + TCP JSON (`:5005`) · PyQt6 & CustomTkinter | Dashboard `MonitorDasbor2.py` (*auto-discovery* Jetson, pemantauan 20 Hz, *remote config update*), GUI `ManualControl.py` (15 channel + *Phone Link*), dan Timer KRAI Web (`HTML/index.html`). |
| **Elektronika & PCB** | DipTrace (`.dip`), KiCad (`.kicad_pcb`), SKiDL (Python) | Desain PCB mainboard Arduino Due, papan distribusi sensor, PCB STM32F407 Robot 2, serta modul *Power Supply* Robot 2. |

### Alur Komunikasi & Eksekusi Sistem

```mermaid
flowchart TB
    subgraph ZONA["Alur Misi KRAI 2026 (Non-Blocking State Machine)"]
        Z1["Zona 1: Martial Club\nAmbil Staff & Spearhead → Rakit Senjata (QR Sync)"]
        Z2["Zona 2: Meihua Forest\nMapping 12 Blok (20/40/60 cm) → Naik/Turun → Ambil KFS Real"]
        Z3["Zona 3: Arena Battle\nNaik Tanjakan → Attack / Scoring / Assist R2 (Tic-Tac-Toe Rack)"]
        Z1 --> Z2 --> Z3
    end

    subgraph R2HW["Arsitektur Perangkat Keras R2"]
        S["CMPS12 + Ultrasonik + Proximity + Nano"] -->|"UART/I2C"| MEGA["Arduino Mega\n(Sensor Hub)"]
        MEGA -->|"Paket Biner 39B\n0xAA 0x55 + XOR CRC @ 50Hz"| JET["NVIDIA Jetson\n(ProsesUtama2.py + Vision)"]
        CAM["Kamera USB/CSI\n(QR PyZbar + CNN KFS)"] --> JET
        JET -->|"Paket Biner 35B\n15×int16_t + XOR CRC"| DUE["Arduino Due/Mega\n(Ramping 200ms + Failsafe 300ms)"]
        JET <-->|"UDP :5006 / TCP :5005\nJSON 20Hz + Remote Config"| GUI["Laptop Operator\n(MonitorDasbor2.py)"]
    end
```

---

## 3. Metode & Implementasi

### 3.1. Kontrol Gerak PID Adaptif & *Twiddle Auto-Tuner*

Untuk menjaga lintasan lurus dan akurasi orientasi sudut pada manuver Mecanum/Holonomic, sistem menerapkan normalisasi galat sudut ke rentang `[-180°, 180°]` serta algoritma **Twiddle (*Coordinate Ascent*)** pada `Program_Utama_KRAI/python/GerakanDasar.py` guna mencari kombinasi parameter `[kp_max, kp_min, ki_min, Kd]` dengan waktu tempuh tercepat secara otomatis:

```python
class PIDController:
    def __init__(self, Kp=8.0, Ki=0.001, Kd=15.0):
        self.Kp, self.Ki, self.Kd = Kp, Ki, Kd
        self.prev_error = 0
        self.integral = 0

    def compute(self, target, current):
        error = current - target
        if error > 180:
            error -= 360
        if error < -180:
            error += 360

        self.integral += error
        derivative = error - self.prev_error
        output = (self.Kp * error) + (self.Ki * self.integral) + (self.Kd * derivative)
        self.prev_error = error
        return output
```

Pada **Robot 1 (ESP32)**, rumus kinematika Holonomic 360° dikombinasikan dengan koreksi rotasi PID kompas (`Kp=3.0, Ki=0.004, Kd=2.0`) dan filter *deadzone* joystick agar pergerakan translasi tetap stabil tanpa drift orientasi.

### 3.2. Protokol Komunikasi Biner Deterministik & Anti-Freeze

Seluruh tautan serial `115200 bps` menggunakan struktur bingkai biner dengan verifikasi **XOR Checksum** untuk mencegah korupsi data akibat interferensi elektromagnetik motor:

```text
[0xAA] [0x55] [Payload: N × int16_t Little-Endian] [XOR Checksum] [0x0D] [0x0A]
```

- **Input Mega → Jetson (`Input.py`):** 17 kanal (`34 byte` payload, total `39 byte`) pada `50 Hz`. Jika data tidak masuk selama `> 1.5 detik`, Jetson mengirim karakter `'R'` untuk memicu *Watchdog Timer Reset* (`WDTO_15MS`) di Arduino Mega lalu membuka ulang port serial.
- **Output Jetson → Due (`Output.py`):** 15 kanal (`30 byte` payload, total `35 byte`). Pada sisi mikrokontroler diterapkan *acceleration ramping* (`200 ms`) untuk mengurangi lonjakan arus start motor dan *failsafe timeout* (`300 ms`) yang mematikan seluruh aktuator bila koneksi terputus.
- **Akuisisi Ultrasonik Tahan Derau (`Input.ino`):** Menggunakan pembacaan bergiliran setiap `15 ms` dengan kombinasi *Median Filter* (`FILTER_SIZE = 5`) dan *Spike Rejection* (`MAX_DELTA_CM = 15 cm`, `MAX_REJECT_COUNT = 3`).

### 3.3. Navigasi Hutan Meihua & Perencanaan Elevasi

Pada `MappingHutan.py`, Hutan Meihua dimodelkan sebagai graf berbobot elevasi berisi 12 petak (`20 cm`, `40 cm`, `60 cm`) beserta pintu masuk (`0`) dan keluaran Zona 3 (`13`). Modul secara otomatis menghitung jenis aksi (`NAIK`, `TURUN`, `DATAR`) dan orientasi hadap robot — menghadap blok target saat naik dan membelakangi target (`sudut_tujuan - 180°`, dinormalisasi ke `[-180°, 180°]`) saat turun — yang dieksekusi oleh *state machine* `GerakanNaikTurun.py`. Selain itu, `MappingArena.py` menyediakan estimasi pergeseran posisi (*Visual Odometry*) berbasis *Optical Flow* untuk kamera hadap lantai.

### 3.4. Klasifikasi Simbol KFS 30-Kelas (CNN `MobileNetV3Small`)

Karena simbol pada KFS berbasis *Oracle Bone Script* tidak dikenali OCR standar, tim membangun pipeline dua tahap (`Python/tes1.py`, `Python/3_training_cnn.py`, `Python/4_test_webcam.py`):

1. **Pre-processing & Perspective Warping:** *Adaptive Gaussian Thresholding* → deteksi kontur segiempat (`approxPolyDP`) → *Four-Point Perspective Transform* agar simbol miring diluruskan menjadi citra persegi `128×128 px`.
2. **Transfer Learning CNN 30-Kelas:** Dataset terdiri dari 30 kelas (`real_01..15` dan `fake_01..15`), diaugmentasi menjadi `50` variasi per kelas (rotasi `±20°`, zoom `0.8–1.2×`, variasi *brightness* `0.5–1.5×`, dan *Gaussian noise*) sehingga total ~1.530 gambar:

```python
base_model = MobileNetV3Small(
    input_shape=(128, 128, 3),
    include_top=False,
    weights="imagenet",
)
base_model.trainable = False  # Frozen feature extractor

inputs = tf.keras.Input(shape=(128, 128, 3))
x = data_augmentation(inputs)
x = tf.keras.applications.mobilenet_v3.preprocess_input(x)
x = base_model(x, training=False)
x = layers.GlobalAveragePooling2D()(x)
x = layers.Dropout(0.2)(x)
outputs = layers.Dense(30, activation="softmax")(x)
```

---

## 4. Hasil Pengujian

Status validasi subsistem berdasarkan implementasi dan pengujian di laboratorium:

- [x] **Perancangan Mekanik & Elektronika PCB:** Model CAD 3D rangka robot selesai; desain PCB mainboard Arduino Due, sensor board, PCB STM32F407VET6 Robot 2, dan *Power Supply* Robot 2 telah difinalisasi.
- [x] **Pengujian Sensor & Driver Mikrokontroler:** Akuisisi `CMPS12` (heading & pitch), filter median ultrasonik, sensor laser ToF `VL53L1X` pada STM32F407 (168 MHz, USB CDC), serta pembacaan quadrature encoder (`514 PPR`) + PID 4 motor tervalidasi.
- [x] **Pengujian Sistem Kontrol Robot 1 (ESP32 + PS3 + Mega):** Kontrol Holonomic 360° dengan PID kompas, auto-rotasi ±90°, mode pengujian aktuator (*Checking Mode*), mekanisme capit tombak/KFS, dan *failsafe* putus koneksi terverifikasi.
- [x] **Validasi Computer Vision & AI:** Pipeline augmentasi dataset (1.530 citra / 30 kelas), pelatihan model `MobileNetV3Small`, deteksi *4-Point Perspective Warp* via webcam, serta deteksi QR Code real-time multithread (`InputKameraQR.py`) berhasil dijalankan.
- [x] **Validasi Telemetri & Remote Config:** *Auto-discovery* UDP (`:5006`), streaming telemetri TCP JSON `20 Hz` (`:5005`) ke dashboard PyQt6 (`MonitorDasbor2.py`), dan pembaruan `config.json` secara langsung berjalan stabil.
- [x] **Pengujian State Machine Zona 1 (Perakitan Senjata):** Alur pengambilan dan pelepasan capit tombak berbasis jarak ultrasonik, kompas, dan pemicu QR Code telah diimplementasikan pada `ProsesUtama2.py`.
- [ ] **Uji Coba Lapangan Terintegrasi Penuh (Zona 1 → Zona 2 Meihua → Zona 3 Arena):** Integrasi penuh navigasi panjat-turun Hutan Meihua, penempatan KFS pada *Tic-Tac-Toe Rack*, dan kolaborasi *Megazord Bergabung* R1–R2 masih dalam tahap penyempurnaan dan optimasi waktu siklus.

---

## 5. Dokumentasi & Media

### Desain Mekanik 3D & Identitas Tim

![Desain Mekanik 3D Robot NANOPA](./docs/cover.jpeg)

| Aset Dokumentasi | Lokasi di Repositori | Keterangan |
| :--- | :--- | :--- |
| **Logo Resmi NANOPA Tadulako** | [`./docs/logo.png`](./docs/logo.png) | Identitas visual tim Divisi NANOPA |
| **Peta Grid Hutan Meihua (12 Blok)** | [`./mainhua.png`](./mainhua.png) | Penomoran petak 1–12 acuan `MappingHutan.py` |
| **Flowchart Strategi R1 & R2** | [`./Flowchart Nanopa.pdf`](./Flowchart%20Nanopa.pdf) & [`./Flowchar Umum/`](./Flowchar%20Umum/) | Alur keputusan lengkap Zona 1, 2, dan 3 |
| **Arsitektur Program Utama R2** | [`./Flowchart 2.pdf`](./Flowchart%202.pdf) & [`./Program_Utama_KRAI/PROGAM UTAMA NANOPA.docx`](./Program_Utama_KRAI/PROGAM%20UTAMA%20NANOPA.docx) | Rancangan modul Input–Proses–Output |
| **Kajian Computer Vision KFS** | [`./ComputerVision.pdf`](./ComputerVision.pdf) | Analisis klasifikasi simbol *Oracle Bone Script* |
| **Buku Manual Operator Robot 1** | [`./ROBOT 1 MANUAL BOOK.docx`](./ROBOT%201%20MANUAL%20BOOK.docx) | Pemetaan stik PS3 & protokol paket biner |
| **Skematik & Layout PCB** | [`./Elektronika/`](./Elektronika/) | File DipTrace, KiCad, pinout STM32F407, & PDF PCB |
| **Aplikasi Timer Pertandingan KRAI** | [`./HTML/index.html`](./HTML/index.html) | Simulator timer persiapan (`01:00`) & laga (`03:00`) |

---

## 6. Tim & Referensi

- **Divisi:** NANOPA (Kontes Robot ABU Indonesia / KRAI)
- **Tim Peneliti & Pengembang:** Divisi Pemrograman, Elektronika, dan Mekanik Tim NANOPA (Muhammad Qhiran, dkk.)
- **Laboratorium:** Sekretariat UKM Robotech Tadulako, Universitas Tadulako, Palu, Sulawesi Tengah
- **Referensi Utama:**
  1. *Materi Sosialisasi Aturan Pertandingan Kontes Robot ABU Indonesia (KRAI) 2026* (`Materi Sosialisasi Aturan Pertandingan KRAI 2026.pdf`).
  2. Howard, A., et al. (2019). *Searching for MobileNetV3*. IEEE/CVF International Conference on Computer Vision (ICCV).
  3. STMicroelectronics. *STM32F407xx Reference Manual & VL53L1X Time-of-Flight Ranging Sensor API Documentation*.
  4. Robot Electronics. *CMPS12 Tilt Compensated Magnetic Compass Technical Specification (I2C Protocol)*.

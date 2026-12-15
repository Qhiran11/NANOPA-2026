# Changelog — NANOPA (KRAI 2026)

Seluruh perubahan penting pada proyek robotika **NANOPA** didokumentasikan dalam file ini dengan mengacu pada format [Keep a Changelog](https://keepachangelog.com/id-ID/1.0.0/).

---

## [1.0.0] - 2026-05-15

### Ditambahkan
- **Standarisasi Repositori:** Menambahkan `.gitignore` komprehensif (Python, ML/CNN, STM32CubeIDE, Arduino, KiCad/DipTrace, IDE/SFTP), `LICENSE` (MIT), `README.md`, `RISET.md`, `requirements.txt`, `CONTRIBUTING.md`, `SECURITY.md`, `.editorconfig`, dan `.gitattributes`.
- **Robot 2 (Otonom — Jetson + Mega + Due):**
  - Arsitektur non-blocking *state machine* terpusat (`ProsesUtama2.py` & `SystemState`).
  - Sistem *hot-reload* konfigurasi dinamis (`ConfigManager.py` & `config.json`) serta pembaruan jarak jauh via telemetri.
  - Protokol komunikasi biner 39-byte (Input) & 35-byte (Output) dengan verifikasi XOR Checksum, auto-reconnect, dan *Watchdog Reset* (`'R'`) anti-freeze pada Arduino Mega.
  - Modul `GerakanDasar.py` dengan PID Kompas/Jarak adaptif serta algoritma optimasi otomatis `PIDTwiddleTuner`.
  - Modul `GerakanAmbilPasangRakitSenjata.py` (Zona 1), `GerakanNaikTurun.py` + `MappingHutan.py` (Zona 2 Meihua Forest 12-blok), `GerakanAmbilKFS.py`, `MappingArena.py` (*Optical Flow*), dan `Zona3.py`.
  - Deteksi QR Code real-time multithread (`InputKameraQR.py` dengan OpenCV & PyZbar) dan deteksi objek HSV (`InputKamera.py`).
  - Server telemetri UDP Broadcast (`:5006`) + TCP JSON 20 Hz (`:5005`) (`TelemetriJetson.py`) dan aplikasi monitor **PyQt6** (`MonitorDasbor2.py`).
- **Robot 1 (Manual / Semi-Otonom — ESP32 + Arduino Mega):**
  - Kontrol Bluetooth stik PS3 (`Ps3Controller`) dengan kinematika Holonomic 360° + PID heading kompas CMPS12, auto-turn ±90° (`L3`/`R3`), mode *Checking*, *Failsafe* disconnect & *Mega freeze*, serta umpan balik limit switch (`sendBack.ino`).
  - Dokumentasi operator [`ROBOT 1 MANUAL BOOK.docx`](./ROBOT%201%20MANUAL%20BOOK.docx).
- **Computer Vision & AI (KFS Classifier):**
  - Pipeline augmentasi dataset 30 kelas simbol KFS (`Python/tes1.py`), pelatihan CNN Transfer Learning `MobileNetV3Small` (`Python/3_training_cnn.py`), dan uji deteksi webcam dengan *4-Point Perspective Transform* (`Python/4_test_webcam.py`).
- **Subsistem STM32F407 & Elektronika:**
  - Proyek STM32CubeIDE (`STM32/STM32_NANOPA1`) dengan driver custom sensor laser ToF **VL53L1X** (`zvl53l1x.c/.h`) + USB CDC.
  - Firmware uji PID 4-motor Mecanum + encoder 514 PPR (`Arduino/Ardin/` & `Arduino/STM32/`).
  - Desain PCB mainboard Arduino Due, papan sensor, PCB STM32F407 Robot 2, dan Power Supply Robot 2 (`Elektronika/`).
- **Utilitas Pendukung:**
  - GUI kendali manual 15-channel motor/relay + Phone Link (`ManualControl.py`), simulasi sensor Pygame (`Python/tes 1/visualisasi.py`), generator QR PDF (`generate_qr.py`), dan aplikasi web timer pertandingan KRAI (`HTML/index.html`).

## [0.1.0] - 2025-12-09

### Ditambahkan
- Analisis aturan pertandingan KRAI 2026 (*Kung Fu Quest*), penyusunan flowchart strategi R1 & R2 (`Flowchar Umum/`, `Flowchart Nanopa.pdf`, `Flowchart 2.pdf`), dan rancangan arsitektur perangkat lunak (`PROGAM UTAMA NANOPA.docx`).
- Riset metode *Computer Vision* klasifikasi simbol Oracle Bone Script KFS (`ComputerVision.pdf`).
- Pengujian awal sensor (CMPS12, ultrasonik, proximity, VL53L1X), encoder motor, dan prototipe awal PCB DipTrace/KiCad.

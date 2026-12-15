# Kebijakan Keamanan & Keselamatan — NANOPA (KRAI 2026)

## 1. Keamanan Kredensial & Jaringan

Proyek ini melibatkan perangkat *edge computing* (NVIDIA Jetson), mikrokontroler nirkabel (ESP32 Bluetooth), dan layanan telemetri jaringan lokal (UDP/TCP). Untuk menjaga keamanan sistem:

- **Larangan Commit Kredensial:** File konfigurasi lokal seperti `.vscode/sftp.json`, file `.env`, kata sandi Wi-Fi, dan kunci SSH **wajib diabaikan oleh Git** dan tidak boleh diunggah ke repositori publik.
- **Rotasi Kredensial Default:** Pastikan kata sandi SSH/SFTP NVIDIA Jetson dan token telemetri (`TelemetriJetson.py`) diubah dari nilai bawaan pengembangan sebelum digunakan di jaringan terbuka atau lokasi lomba.
- **Isolasi Jaringan Telemetri:** Layanan telemetri (`UDP :5006` dan `TCP :5005`) tidak menggunakan enkripsi TLS demi latensi rendah (20 Hz). Gunakan hanya pada jaringan LAN/Wi-Fi privat tim yang terisolasi.

## 2. Keselamatan Operasional Perangkat Keras (Robot Safety)

Keselamatan fisik operator dan perangkat menjadi prioritas utama:

- **Failsafe Serial Aktuator:** Firmware aktuator (`Output.ino` / `ARDUINO_MEGA.ino`) menerapkan batas waktu komunikasi (*failsafe timeout* 300 ms) untuk menghentikan seluruh PWM motor jika komunikasi dari Jetson atau ESP32 terputus.
- **Failsafe Kontroler R1:** ESP32 pada Robot 1 secara otomatis memicu fungsi `Failsafe()` apabila stik PS3 terputus dari Bluetooth atau Arduino Mega tidak merespons.
- **Watchdog Anti-Freeze:** Arduino Mega sensor hub R2 mendukung sinyal reset `'R'` via *Watchdog Timer* (15 ms) untuk pemulihan otomatis apabila jalur I2C/serial mengalami gangguan.
- **Hard Restart & Cleanup:** Program utama Jetson (`ProsesUtama2.py`) dilengkapi blok `try...except...finally` yang memastikan perintah stop dikirim ke motor dan seluruh port serial/kamera/GPIO ditutup saat terjadi error atau `Ctrl+C`.

## 3. Pelaporan Masalah Keamanan

Jika Anda menemukan kebocoran kredensial, celah keamanan pada layanan telemetri, atau bug failsafe kritis yang dapat membahayakan operasional robot, segera laporkan langsung kepada Koordinator Divisi NANOPA atau Pengurus **UKM Robotech Tadulako** sebelum mempublikasikannya secara terbuka.

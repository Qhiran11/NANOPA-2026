# Panduan Kontribusi — Tim NANOPA (KRAI 2026)

Terima kasih telah berkontribusi pada pengembangan repositori **NANOPA — UKM Robotech Tadulako**. Dokumen ini menetapkan standar alur kerja, konvensi kode, dan protokol keselamatan pengujian agar kolaborasi tim (Mekanik, Elektronika, Pemrograman, dan Visi Komputer) berjalan rapi dan aman.

---

## 1. Alur Kerja Git (Branching Workflow)

1. **Jangan push perubahan eksperimental langsung ke branch `main`.**
2. Buat branch baru berdasarkan jenis pekerjaan:
   - `feat/<nama-fitur>` — fitur baru (mis. `feat/zona2-meihua-climb`)
   - `fix/<nama-bug>` — perbaikan bug (mis. `fix/serial-crc-timeout`)
   - `hw/<nama-pcb>` — pembaruan desain PCB/skematik
   - `docs/<topik>` — pembaruan dokumentasi (`README.md`, `RISET.md`, manual)
3. Gunakan pesan commit yang jelas dan deskriptif (mengikuti gaya *Conventional Commits*):
   - `feat(r2): tambah state machine transisi naik blok Meihua`
   - `fix(r1): perbaiki failsafe saat koneksi stik PS3 terputus`
   - `docs(riset): lengkapi data hasil pengujian sensor CMPS12`
4. Sebelum membuat Pull Request, pastikan:
   - Tidak ada file sampah (`__pycache__/`, `tempCodeRunnerFile.py`, `Debug/`, `*.o`, `*.elf`).
   - Tidak ada file kredensial (`.vscode/sftp.json`, password Wi-Fi, token pribadi).
   - Perubahan telah diuji minimal pada bench test atau simulasi.

---

## 2. Standar Kode & Struktur File

- **Konfigurasi Editor:** Pastikan editor Anda menghormati file [`.editorconfig`](./.editorconfig) (UTF-8, line ending `LF` agar kode Python kompatibel langsung di NVIDIA Jetson Linux).
- **Python (Jetson & Vision):**
  - Hindari penggunaan `time.sleep()` panjang di dalam loop kendali utama; gunakan pola *non-blocking state machine* (`now - start_time`) atau `NonBlockingDelay`.
  - Simpan seluruh parameter tuning (kecepatan, jarak target, gain PID, timing relay) di `config.json` daripada melakukan *hardcode* di banyak file.
- **C/C++ & Arduino / STM32:**
  - Pastikan setiap komunikasi serial biner tetap konsisten dengan header `0xAA 0x55`, payload little-endian `int16_t`, XOR checksum, dan trailer `0x0D 0x0A`.
  - Selalu sertakan mekanisme *failsafe timeout* (mematikan PWM/relay jika paket serial berhenti diterima).
- **Elektronika / PCB:**
  - Setiap revisi `.dip` atau `.kicad_pcb` sebaiknya disertai ekspor PDF skematik/layout terbaru agar anggota tim lain dapat meninjau tanpa membuka software CAD.

---

## 3. Daftar Periksa Keselamatan Sebelum Pengujian Robot

Sebelum menjalankan firmware baru atau `ProsesUtama2.py` pada robot fisik:

- [ ] Roda robot dalam posisi terangkat (*jack stand*) saat pengujian pertama setelah perubahan logika motor/PWM.
- [ ] Tegangan baterai LiPo dan jalur power supply (12V/24V aktuator & 5V logika) telah diperiksa menggunakan multimeter.
- [ ] Tombol **Master Reset / Emergency Stop** mudah dijangkau dan teruji memutus perintah motor.
- [ ] Koneksi serial (`/dev/ttyUSB0`, `/dev/ttyACM0`, atau UART ESP32↔Mega) telah diverifikasi sebelum mengaktifkan daya motor utama.
- [ ] Area uji bebas dari kabel longgar atau penghalang yang tidak disengaja.

---

## 4. Pembaruan Dokumentasi

Setiap penambahan subsistem baru, perubahan pemetaan pin, atau perubahan indeks protokol serial wajib diikuti dengan pembaruan pada:

1. [`README.md`](./README.md) (dokumentasi teknis & pemetaan protokol).
2. [`RISET.md`](./RISET.md) (ringkasan riset & status pengujian untuk portal UKM Robotech Tadulako).
3. [`CHANGELOG.md`](./CHANGELOG.md) (catatan perubahan versi).

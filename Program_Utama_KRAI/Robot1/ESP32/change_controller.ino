//controller 24:dc:c3:a7:26:c2
//controller 00:19:1d:00:00:01
//controller 20:bd:1d:68:fd:43

// --- 1. FUNGSI VALIDASI FORMAT MAC ADDRESS ---
// Memastikan user menginput format yang benar (contoh: 24:dc:c3:a7:26:c2)
bool isValidMAC(String mac) {
  if (mac.length() != 17) return false;
  for (int i = 0; i < 17; i++) {
    if (i % 3 == 2) {
      if (mac[i] != ':') return false; // Karakter ke 3, 6, 9 harus titik dua
    } else {
      char c = mac[i];
      // Harus berupa angka 0-9 atau huruf A-F (Hexadesimal)
      if (!((c >= '0' && c <= '9') || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f'))) {
        return false;
      }
    }
  }
  return true;
}

// --- 2. FUNGSI SETUP MAC (Panggil ini di void setup() utama) ---
void init_mac_address() {
  preferences.begin("ps3-config", false);
  // Ambil MAC dari memory permanen. Jika belum pernah disetting, gunakan default
  currentMAC = preferences.getString("mac", "00:19:1d:00:00:01"); 
  
  DEBUG_PRINT("MAC Address Tersimpan: ");
  DEBUG_PRINTLN(currentMAC);
  
  // Memulai PS3 dengan MAC yang tersimpan di memori
  Ps3.begin((char*)currentMAC.c_str());
}

// --- 3. FUNGSI GANTI CONTROLLER ---
void change_controller() {
  if (Serial.available() > 0) {
    String inputString = Serial.readStringUntil('\n');
    inputString.trim(); 
    
    // Buat string menjadi huruf kecil semua agar User-Friendly (tidak case sensitive)
    String inputLower = inputString;
    inputLower.toLowerCase(); 

    // Fitur Tambahan: Ketik "cek mac" untuk melihat mac saat ini
    if (inputLower == "cek mac" || inputLower == "info") {
      DEBUG_PRINT("MAC PS3 saat ini: ");
      DEBUG_PRINTLN(currentMAC);
      return;
    }

    if (inputLower.startsWith("controller ")) {
      // Ambil string MAC (dari inputString asli agar huruf A-F tidak berubah jika diperlukan)
      String macAddress = inputString.substring(11);
      macAddress.trim();

      // Validasi ketat format MAC
      if (isValidMAC(macAddress)) {
        DEBUG_PRINTLN("Memutus koneksi lama...");
        
        // Failsafe lokal: Pastikan motor mati sebelum ganti koneksi
        for (int i = 0; i < 17; i++) { data_masuk[i] = 0; }
        
        Ps3.end(); 
        
        // Delay dikurangi drastis menjadi 100ms agar robot tidak hang
        delay(100); 

        DEBUG_PRINT("Mendaftarkan & Menyimpan MAC Baru: ");
        DEBUG_PRINTLN(macAddress);
        DEBUG_PRINTLN("Restarting...");

        // Simpan MAC baru ke Memory Permanen (NVS)
        preferences.putString("mac", macAddress);
        currentMAC = macAddress;

        Serial.flush(); // Tunggu sampai pesan terkirim sepenuhnya
        ESP.restart();  // Reset ESP32

        // Mulai kembali PS3
        Ps3.begin((char*)currentMAC.c_str()); 
        DEBUG_PRINTLN("Selesai! Silakan tekan tombol PS pada stik Anda.");

        
      } else {
        DEBUG_PRINTLN("ERROR: Format MAC Salah!");
        DEBUG_PRINTLN("Gunakan format 17 karakter, contoh: 24:dc:c3:a7:26:c2");
      }
    }
  }
}
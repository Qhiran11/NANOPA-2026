bool MuatKFS() {
    // Hitung selisih waktu sejak tombol R1 ditekan
    unsigned long waktu_berjalan = millis() - waktu_mulai1;
    
    bool selesai_56 = false;
    bool selesai_78 = false;

    // --- 1. Logika untuk Motor 5 & 6 ---
    if (waktu_berjalan < batas_waktu_56) {
        data_masuk[5] = 4095; 
        data_masuk[6] = -4095;    
    } else {
        data_masuk[5] = 0; 
        data_masuk[6] = 0;
        selesai_56 = true; // Tandai bahwa motor 5 & 6 sudah selesai
    }

    // --- 2. Logika untuk Motor 7 & 8 ---
    if (waktu_berjalan < batas_waktu_78) {
        data_masuk[7] = -4095; 
        data_masuk[8] = -4095;
    } else {
        data_masuk[7] = 0; 
        data_masuk[8] = 0;
        selesai_78 = true; // Tandai bahwa motor 7 & 8 sudah selesai
    }

    // --- 3. Cek Status Keseluruhan ---
    // Fungsi ini hanya akan mengembalikan 'true' (proses KFS selesai total)
    // JIKA motor 5&6 DAN motor 7&8 sudah selesai bergerak.
    if (selesai_56 == true && selesai_78 == true) {
        return true; 
    } else {
        return false;
    }
}
bool safe = false;
void check_motor(int kecepatan) {
  int i = -1;
  
  // Menghapus 'lx' dan memperbaiki fungsi map
  // Asumsi 'kecepatan' memiliki rentang dari -128 hingga 128
  int kecepatan_pwm = map(kecepatan, -128, 128, -180, 180);
  int kecepatan_pca = map(kecepatan, -128, 128, -4095, 4095);

  // --- Tombol Aksi Kanan ---
  if (Ps3.data.button.circle)        i = 13; 
  else if (Ps3.data.button.cross)    i = -1; // -1 artinya diabaikan (aman)
  else if (Ps3.data.button.triangle) i = 12; 
  else if (Ps3.data.button.square)   i = 4; 

  // --- Tombol D-Pad (Arah) ---
  else if (Ps3.data.button.up)       i = 8; 
  else if (Ps3.data.button.right)    i = 5; 
  else if (Ps3.data.button.down)     i = 6; 
  else if (Ps3.data.button.left)     i = 7; 

  // --- Tombol Bumper & Trigger Atas ---
  else if (Ps3.data.button.l1)       i = 0; 
  else if (Ps3.data.button.r1)       i = 1; 
  else if (Ps3.data.button.l2)       i = 2; 
  else if (Ps3.data.button.r2)       i = 3;
  else {
    if (!safe){
      Failsafe();
      safe = !safe;
    }
  }

  // --- EKSEKUSI (Dengan Sistem Pengaman) ---
  // Hanya masukkan nilai ke dalam array JIKA ada tombol yang ditekan (i tidak -1)
  if (i != -1) {
    safe = !safe;
    // Jika index adalah 4, 5, 6, 7, atau 8 (Gunakan data PCA)
    if (i >= 4 && i <= 8) { 
      data_masuk[i] = kecepatan_pca;
    } 
    // Jika index lainnya (Gunakan data PWM standar)
    else { 
      data_masuk[i] = kecepatan_pwm;
    }
  }
}
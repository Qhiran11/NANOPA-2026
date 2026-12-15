void gerakanDsar(int pwm, int lx, int ly, int rx, int ry){
      // 1. Terapkan Deadzone (-10 sampai 10 dianggap diam)
    if (pwm <= 10 && abs(rx) <= 30) {
      data_masuk[0] = 0;
      data_masuk[1] = 0;
      data_masuk[2] = 0;
      data_masuk[3] = 0;
      
      integral = 0; prev_error = 0; kor = 0;
      target_angle = current_angle; // Kunci target sudut terakhir saat robot diam
    } 
    // 2. PUTAR KANAN / PUTAR KIRI MANUAL (Prioritas Utama)
    else if (abs(rx) > 30 && abs(rx) >= abs(ly) && abs(rx) >= abs(lx)) {
      int pwm_rotasi = map(abs(rx), 0, 128, 0, basicSpeed);
      
      if (rx < 0) { // PUTAR KANAN
        data_masuk[0] = -pwm_rotasi;
        data_masuk[1] = -pwm_rotasi;
        data_masuk[2] = -pwm_rotasi;
        data_masuk[3] = -pwm_rotasi;
      } else { // PUTAR KIRI
        data_masuk[0] = pwm_rotasi;
        data_masuk[1] = pwm_rotasi;
        data_masuk[2] = pwm_rotasi;
        data_masuk[3] = pwm_rotasi;
      }
      
      integral = 0; prev_error = 0; kor = 0;
      target_angle = current_angle; // Terus perbarui target mengikuti putaran manual
    }
    // 3. GERAKAN LINEAR TRANSLASI DENGAN PID KOMPAS
    else {
      gerak_linear_pid(lx, ly);
    }
}
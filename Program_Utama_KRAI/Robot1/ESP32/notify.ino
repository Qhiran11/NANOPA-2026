int rx;
unsigned long waktu_kedip = 0; 

// --- CALLBACK EVENT TOMBOL ---
void notify() {
  if (Ps3.event.button_down.start) {
    checking = !checking; 
    DEBUG_PRINT("Mode Checking: ");
    DEBUG_PRINTLN(checking ? "AKTIF" : "NONAKTIF"); 
  }
  int status_baterai = Ps3.data.status.battery;
  // DEBUG_PRINTLN(status_baterai);
  if (status_baterai < 3) {
    if (millis() - waktu_kedip >= 250) {
      waktu_kedip = millis();
      digitalWrite(pinLampu, !digitalRead(pinLampu)); 
    }
  } else {
    // Alih-alih dibiarkan kosong (pass), pastikan lampu dimatikan
    digitalWrite(pinLampu, LOW); 
  }
  
  // ---------------- ANALOG KIRI & KANAN ----------------
  int lx = Ps3.data.analog.stick.lx;   // -128 (Kiri) sampai 127 (Kanan)
  int ly = Ps3.data.analog.stick.ly;   // -128 (Maju) sampai 127 (Mundur)
  int ry = Ps3.data.analog.stick.ry;   // Kontrol komponen vertikal
  // DEBUG_PRINT("lx: "); DEBUG_PRINT(lx);
  // DEBUG_PRINT(" | ly: "); DEBUG_PRINTLN(ly);
  if (ry > 100 || ry < -100) {
    rx = 0;
  } else { 
    rx = Ps3.data.analog.stick.rx;
  }


  if (!checking) {
    pwm = map(max(abs(lx), abs(ly)), 0, 128, 0, basicSpeed);
    gerakanDsar(pwm, lx, ly, rx, ry);

    // ---------------- TOMBOL DIGITAL LAINNYA ----------------
    // Putar otomatis +90 derajat dari POSISI SEKARANG saat R3 ditekan
    if (Ps3.event.button_down.r3 && cmps_terdeteksi)putar_ke_sudut_blocking(current_angle + 90);
    // Putar otomatis -90 derajat dari POSISI SEKARANG saat L3 ditekan
    if (Ps3.event.button_down.l3 && cmps_terdeteksi)putar_ke_sudut_blocking(current_angle - 90);
    

    if (Ps3.event.button_down.cross) DEBUG_PRINTLN("Pressing the cross button");
    digitalWrite(pinLampu, Ps3.data.button.square);
    if (Ps3.event.button_down.circle) {  data_masuk[10] ^= 1;servo_ganti = !servo_ganti;}
    if (Ps3.event.button_down.triangle) {data_masuk[9]  ^= 1; DEBUG_PRINTLN(data_masuk[9]);}

    // Putaran capit tombak
    data_masuk[4] = (Ps3.data.button.left - Ps3.data.button.right) * 2005;

    if (Ps3.event.button_down.up){  servo_ganti = !servo_ganti;}
    data_masuk[11] = servo_ganti ? nilai_akhir : nilai_awal;


    // Pengatur Kecepatan Dasar (Speed Control)
    if (Ps3.data.button.l2) basicSpeed = 255;
    else { basicSpeed = 75; }
    
    
    if (Ps3.data.button.down) { 
      capit_naik_turun = 100;
      data_masuk[0] = data_masuk[1] = data_masuk[2] = data_masuk[3] = data_masuk[4] = data_masuk[5] = data_masuk[6] = data_masuk[7] = data_masuk[8] = 0;
    }

    else { 
      capit_naik_turun = 255;
      if (Ps3.data.button.r1) {
        if (Ps3.data.button.r2) {
          data_masuk[5] = 0; data_masuk[6] = 0;        
          data_masuk[7] = kecepatan_putar_capit; data_masuk[8] = kecepatan_putar_capit;      
        } else  {        
            // data_masuk[5] = -4095; data_masuk[6] = 405;    
            gerakLurusPID(true);    
            data_masuk[7] = 0; data_masuk[8] = 0;      
          }
      } 
      else if (Ps3.data.button.l1) {      
        if (Ps3.data.button.r2 ) {        
          data_masuk[5] = 0; data_masuk[6] = 0;        
          data_masuk[7] = -kecepatan_putar_capit; data_masuk[8] = -kecepatan_putar_capit;      
        } else {        
          // data_masuk[5] = 4095; data_masuk[6] = -4095;        
          gerakLurusPID(false);
          data_masuk[7] = 0; data_masuk[8] = 0;      
        }
        if (status_kn_terima == 0)data_masuk[6] = 0;
        if (status_kr_terima == 0)data_masuk[5] = 0;   
      }    
      else { data_masuk[5] = data_masuk[6] = data_masuk[7] = data_masuk[8] = 0; }
    }

    if (data_masuk[9] == 1 && Ps3.data.button.r1 && !proses_muat_berjalan && Ps3.data.button.down) {
        proses_muat_berjalan = true; // Tandai bahwa proses dimulai
        waktu_mulai1 = millis();      // Reset/catat waktu mulai detik ini juga
    }
    if (proses_muat_berjalan) {
        if (MuatKFS() == true) {
            proses_muat_berjalan = false;
        }
        
    }


    if (ry > 100) {
      data_masuk[13] = capit_naik_turun; data_masuk[12] = -capit_naik_turun;
      // data_masuk[0] = data_masuk[1] = data_masuk[2] = data_masuk[3] = data_masuk[4] = 0;
    } else if (ry < -100) {
      data_masuk[13] = -capit_naik_turun; data_masuk[12] = capit_naik_turun;
      // data_masuk[0] = data_masuk[1] = data_masuk[2] = data_masuk[3] = data_masuk[4] = 0;
    } else { 
      data_masuk[13] = 0; data_masuk[12] = 0;
    }
  }
  else { check_motor(ly); }
}
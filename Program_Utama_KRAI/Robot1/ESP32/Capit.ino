// Variabel tuning untuk koreksi (Sesuaikan nilai Kp di arena!)
float Kp_capit = 100.0; 
int base_speed = 4095; // Kecepatan dasar 

void gerakLurusPID(bool maju) {
 
    if (maju) {
      data_masuk[5] = -base_speed; 
      data_masuk[6] = base_speed;
    } else {
      data_masuk[5] = base_speed; 
      data_masuk[6] = -base_speed;
    }
  
}




// // nilai batas = 0 sampai 4095


// // nilai m,aju = data_masuk[5] = -4095; data_masuk[6] = 4095;   

// // nilai mundur = data_masuk[5] = 4095; data_masuk[6] = -4095; 

// datamasuk 6 = motor kiri
// datamasuk 5 = motor kanan


// // sensor patokan :
// const int pinT[2] = {33, 26}; 
// const int pinE[2] = {25, 27};
// const long timeout[2] = {10000, 10000}; 

// // Variabel untuk menyimpan hasil bacaan
// int jarakKanan = 0;
// int jarakKiri = 0;

// void setup() {
//   Serial.begin(115200);
//   for (int i = 0; i < 2; i++) {
//     pinMode(pinT[i], OUTPUT);
//     pinMode(pinE[i], INPUT);
//   }
// }
//   for (int i = 0; i < 2; i++) {
//     digitalWrite(pinT[i], LOW);
//     delayMicroseconds(2);
//     digitalWrite(pinT[i], HIGH);
//     delayMicroseconds(10);
//     digitalWrite(pinT[i], LOW);

//     long duration = pulseIn(pinE[i], HIGH, timeout[i]);

//     // Menghitung jarak (jika duration 0, berarti timeout/tidak ada objek)
//     int jarak = (duration == 0) ? -1 : (duration * 0.0343 / 2);

//     // Menyimpan ke variabel sesuai urutan (0=Kanan, 1=Kiri)
//     if (i == 0) {
//       jarakKanan = jarak;
//     } else {
//       jarakKiri = jarak;
//     }





// saya mau samakan kecepatan kedua motor tersebut ketika maju dan mundur dengan patokan sensor kiri dan kanan tersebut.

// buat jadi satu fungsi terpisah.std

// ini potongsn program sebelumnya


// if (Ps3.data.button.down) { 
//       capit_naik_turun = 100;
//       data_masuk[0] = data_masuk[1] = data_masuk[2] = data_masuk[3] = data_masuk[4] = data_masuk[5] = data_masuk[6] = data_masuk[7] = data_masuk[8] = 0;
//     }

//     else { 
//       capit_naik_turun = 255;
//       if (Ps3.data.button.r1) {
//         if (Ps3.data.button.r2) {
//           data_masuk[5] = 0; data_masuk[6] = 0;        
//           data_masuk[7] = kecepatan_putar_capit; data_masuk[8] = kecepatan_putar_capit;      
//         } else {        
//             data_masuk[5] = -4095; data_masuk[6] = 405;        
//             data_masuk[7] = 0; data_masuk[8] = 0;      
//           }
//       } 
//       else if (Ps3.data.button.l1) {      
//         if (Ps3.data.button.r2) {        
//           data_masuk[5] = 0; data_masuk[6] = 0;        
//           data_masuk[7] = -kecepatan_putar_capit; data_masuk[8] = -kecepatan_putar_capit;      
//         } else {        
//           data_masuk[5] = 4095; data_masuk[6] = -4095;        
//           data_masuk[7] = 0; data_masuk[8] = 0;      
//         }    
//       }    
//       else { data_masuk[5] = data_masuk[6] = data_masuk[7] = data_masuk[8] = 0; }
//     }
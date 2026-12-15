# serial_controller.py
import cv2
import numpy as np
import serial
import struct
import time

# ======= KONFIGURASI SERIAL =======
# Ganti 'COM1' sesuai dengan port Arduino di Windows/Device Manager Anda misal 'COM4'
SERIAL_PORT = 'COM35' 
BAUD_RATE = 115200

# Timeout tipis saja agar read tidak ngeblock frame rendering OpenCV
ser = None
try:
    ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=0.01) 
    print(f"Berhasil terhubung ke Serial Port {SERIAL_PORT}")
except Exception as e:
    print(f"\n==============================================")
    print(f"Peringatan: Tidak bisa terhubung ke {SERIAL_PORT}.")
    print(f"Menjalankan UI secara Simulasi / Offline Mode.")
    print(f"==============================================\n")

# ======= KONFIGURASI MOTOR =======
motor_names = [
    "M0 (PowerWindow L)", "M1 (PowerWindow R)", 
    "M2 (DC Kanan Depan)", "M3 (DC Kiri Depan)", "M4 (DC Kanan Bkng)", "M5 (DC Kiri Bkng)",
    "M6 (PCA DC Kiri)", "M7 (PCA DC Kanan)",
    "M8 (Stepper 1)", "M9 (Stepper 2)"
]

motor_speeds = [0] * 10 

# Max Limit tiap motor (-val sampai +val), cegah pengiriman daya jebol
motor_limits = [100, 100, 255, 255, 255, 255, 255, 255, 1000, 1000]

active_input_idx = -1
text_input_str = ""

def draw_ui():
    """Menggambar layout navigasi dengan style Box UI."""
    global active_input_idx, text_input_str
    
    # Kanvas Hitam
    img = np.zeros((550, 650, 3), dtype=np.uint8)
    img[:] = (20, 20, 20)
    
    cv2.putText(img, "Navigasi 10 Motor (Klik Nilai Untuk Ketik Manual)", (20, 30), cv2.FONT_HERSHEY_SIMPLEX, 0.7, (200, 255, 255), 2)
    cv2.putText(img, "Tekan 'SPASI' untuk RESET/STOP SEMUA", (20, 50), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (100, 100, 255), 1)

    y_offset = 80
    for i in range(10):
        # 1. Nama Motor (Kiri)
        cv2.putText(img, motor_names[i], (20, y_offset+20), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (200, 200, 200), 1)
        
        # Hitung langkah lompat data tiap kali klik < atau >
        step = 10 if motor_limits[i] <= 1000 else 100
        
        # 2. Kotak Tombol [<]
        cv2.rectangle(img, (260, y_offset), (290, y_offset+30), (70, 70, 70), -1)
        cv2.putText(img, "<", (265, y_offset+22), cv2.FONT_HERSHEY_SIMPLEX, 0.7, (255, 255, 255), 2)

        # 3. Kotak Teks Area Tengah (Angka)
        display_str = str(motor_speeds[i])
        val_color = (0, 255, 0)
        
        if active_input_idx == i:
            # Mode ketik manual (Ditandai warna cyan aktif dengan cursor '_')
            display_str = text_input_str + "_"
            val_color = (0, 255, 255)
            cv2.rectangle(img, (300, y_offset), (410, y_offset+30), (100, 100, 100), -1)
        else:
            # Mewarnai indikator: Orange (mundur/kiri), Putih (stop), Hijau (Maju/Kanan)
            if motor_speeds[i] == 0: val_color = (255, 255, 255)
            elif motor_speeds[i] < 0: val_color = (0, 150, 255)
            else: val_color = (0, 255, 0)

        # Tampilkan teks center align
        text_size = cv2.getTextSize(display_str, cv2.FONT_HERSHEY_SIMPLEX, 0.6, 2)[0]
        text_x = 355 - (text_size[0] // 2)
        cv2.putText(img, display_str, (text_x, y_offset+22), cv2.FONT_HERSHEY_SIMPLEX, 0.6, val_color, 2)

        # 4. Kotak Tombol [>]
        cv2.rectangle(img, (420, y_offset), (450, y_offset+30), (70, 70, 70), -1)
        cv2.putText(img, ">", (425, y_offset+22), cv2.FONT_HERSHEY_SIMPLEX, 0.7, (255, 255, 255), 2)
        
        # 5. Kotak Tombol [STOP] individual
        cv2.rectangle(img, (470, y_offset), (520, y_offset+30), (50, 50, 200), -1)
        cv2.putText(img, "STOP", (475, y_offset+20), cv2.FONT_HERSHEY_SIMPLEX, 0.4, (255, 255, 255), 1)
        
        # 6. Bar Visualisasi Progres Kecil Samping
        ratio = motor_speeds[i] / motor_limits[i]  # Bernilai -1.0 s/d 1.0
        bar_len = int(abs(ratio) * 50)
        center_x = 580
        if ratio > 0:
            cv2.rectangle(img, (center_x, y_offset+5), (center_x + bar_len, y_offset+25), (0, 255, 0), -1)
        elif ratio < 0:
            cv2.rectangle(img, (center_x - bar_len, y_offset+5), (center_x, y_offset+25), (0, 150, 255), -1)
            
        cv2.line(img, (center_x, y_offset), (center_x, y_offset+30), (150, 150, 150), 1)

        y_offset += 40

    return img

def mouse_callback(event, x, y, flags, param):
    """Menangkap klik untuk menambah, mengurangi, atau stop motor khusus."""
    global active_input_idx, text_input_str, motor_speeds
    if event == cv2.EVENT_LBUTTONDOWN:
        clicked_idx = -1
        y_offset = 80
        # Hitung row mana yang diklik
        for i in range(10):
            if y_offset <= y <= y_offset+30:
                clicked_idx = i
                break
            y_offset += 40
            
        if clicked_idx != -1:
            step = 10 if motor_limits[clicked_idx] <= 1000 else 100
            
            # Cek Area [<]
            if 260 <= x <= 290:
                motor_speeds[clicked_idx] = max(-motor_limits[clicked_idx], motor_speeds[clicked_idx] - step)
                active_input_idx = -1  
            # Cek Area [>]
            elif 420 <= x <= 450:
                 motor_speeds[clicked_idx] = min(motor_limits[clicked_idx], motor_speeds[clicked_idx] + step)
                 active_input_idx = -1
            # Cek Area [STOP]
            elif 470 <= x <= 520:
                 motor_speeds[clicked_idx] = 0
                 active_input_idx = -1
            # Cek Area Nilai (Tengah untuk Input Teks)
            elif 300 <= x <= 410:
                 active_input_idx = clicked_idx
                 text_input_str = ""  
            else:
                 active_input_idx = -1
        else:
            # Klik sembarang tempat lain matikan mode input
            active_input_idx = -1

cv2.namedWindow("Navigasi Serial Motor")
cv2.setMouseCallback("Navigasi Serial Motor", mouse_callback)

last_send_time = time.time()
print("Mulai loop navigasi OpenCV...")

try:
    while True:
        frame = draw_ui()
        cv2.imshow("Navigasi Serial Motor", frame)
        
        # Key capture & OpenCV polling (20ms wait = ~50fps maksimum GUI)
        key = cv2.waitKey(20) & 0xFF
        
        if key == 27: # Tekan ESC untuk keluar
            break
        elif key == 32: # Tekan SPASI (Reset semua)
            motor_speeds = [0] * 10
            active_input_idx = -1
            text_input_str = ""
            
        # Jika sedang mengetik nilai manual salah satu motor...
        if active_input_idx != -1:
            if key == 8: # Backspace
                text_input_str = text_input_str[:-1]
            elif key == 13: # Enter (Selesai mengetik)
                try:
                    val = int(text_input_str)
                    val = max(-motor_limits[active_input_idx], min(motor_limits[active_input_idx], val))
                    motor_speeds[active_input_idx] = val
                except ValueError:
                    pass # Abaikan kalau kosong/error
                active_input_idx = -1  
                text_input_str = ""
            elif key == 45: # Minus sign '-'
                if '-' not in text_input_str:
                    text_input_str = '-' + text_input_str
            elif 48 <= key <= 57: # Angka 0-9
                text_input_str += chr(key)
                
        # ---------------------------------------------
        # Spam Serial Data terus menerus (tiap 40ms = ~25 Packet/s)
        # ---------------------------------------------
        if time.time() - last_send_time >= 0.04:
            if ser:
                try:
                    # Mengirim 10 value. Header byte: 0xAA (170) dan 0x55 (85)
                    # '<10h' artinya little endian format int16 (2 byte data negatif / positif)
                    data_packet = struct.pack('<BB10h', 0xAA, 0x55, *motor_speeds)
                    ser.write(data_packet)
                except Exception as e:
                    print(f"Error Serial Write: {e}")
            last_send_time = time.time()

except KeyboardInterrupt:
    pass

# ---- Matikan Motor Saat Keluar ----
if ser:
    stop_packet = struct.pack('<BB10h', 0xAA, 0x55, *([0]*10))
    ser.write(stop_packet)
    ser.close()

cv2.destroyAllWindows()
print("Program Dihentikan.")

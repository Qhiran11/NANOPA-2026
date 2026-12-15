import customtkinter as ctk
import serial
import struct
import threading
import time

class TelemetryApp(ctk.CTk):
    def __init__(self):
        super().__init__()
        self.title("IRIS 2026 - Monitor 12 Motor")
        self.geometry("400x600")
        
        self.running = True
        self.ser = None
        self.labels = []
        
        # Build UI
        ctk.CTkLabel(self, text="TELEMETRI MOTOR (Live)", font=("Arial", 16, "bold")).pack(pady=10)
        
        self.container = ctk.CTkFrame(self)
        self.container.pack(fill="both", expand=True, padx=20, pady=10)
        
        for i in range(12):
            lbl = ctk.CTkLabel(self.container, text=f"Motor {i}: 0", font=("Consolas", 14))
            lbl.pack(anchor="w", pady=2)
            self.labels.append(lbl)

        # Serial Connection (Sesuaikan COM Port Anda)
        try:
            self.ser = serial.Serial('COM3', 115200, timeout=0.1)
            print("Connected to Arduino")
        except:
            print("Gagal buka port. Pastikan Arduino terhubung.")

        # Start RX Thread
        self.rx_thread = threading.Thread(target=self.serial_rx_loop, daemon=True)
        self.rx_thread.start()
        
        self.protocol("WM_DELETE_WINDOW", self.on_closing)

    def serial_rx_loop(self):
        """ Fungsi ini berjalan di background thread agar UI tidak lag """
        while self.running:
            if self.ser and self.ser.is_open:
                # Pastikan minimal ada 29 byte di buffer (2 Header + 24 Data + 1 CRC + 2 Footer)
                if self.ser.in_waiting >= 29:
                    try:
                        # Cari Header 0xBB 0x66
                        b1 = self.ser.read()
                        if b1 == b'\xBB':
                            b2 = self.ser.read()
                            if b2 == b'\x66':
                                # Baca Payload Data
                                raw_payload = self.ser.read(24)
                                # Baca Footer (Checksum + \r\n)
                                footer = self.ser.read(3)
                                
                                if len(footer) == 3 and footer[1] == 0x0D and footer[2] == 0x0A:
                                    # Validasi Checksum
                                    calc_crc = 0
                                    for b in raw_payload: calc_crc ^= b
                                    
                                    if calc_crc == footer[0]:
                                        # Unpack 12 signed short (int16)
                                        data = struct.unpack('<12h', raw_payload)
                                        # Kirim data ke Main GUI Thread
                                        self.after(0, self.update_ui, data)
                    except Exception as e:
                        print(f"Error: {e}")
            
            time.sleep(0.01) # Mencegah penggunaan CPU 100%

    def update_ui(self, data):
        """ Update text label di layar utama """
        for i in range(12):
            self.labels[i].configure(text=f"Motor {i}: {data[i]}")

    def on_closing(self):
        self.running = False
        if self.ser: self.ser.close()
        self.destroy()

if __name__ == "__main__":
    app = TelemetryApp()
    app.mainloop()
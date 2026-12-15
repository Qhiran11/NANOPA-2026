import pygame
import sys

# --- KONFIGURASI ---
GAMBAR_ROBOT = "Picture1.png"  # Pastikan nama file sesuai
WARNA_MATI = (255, 255, 0)         # Kuning (Sesuai desain asli)
WARNA_NYALA = (255, 0, 0)          # Merah (Saat mendeteksi benda)
WARNA_BG = (30, 30, 30)            # Background gelap

# Inisialisasi Pygame
pygame.init()
SCREEN_WIDTH, SCREEN_HEIGHT = 800, 600
screen = pygame.display.set_mode((SCREEN_WIDTH, SCREEN_HEIGHT))
pygame.display.set_caption("Simulasi Sensor R2 - Manual Input")

# Load Gambar Robot
try:
    robot_img = pygame.image.load(GAMBAR_ROBOT)
    # Resize sedikit agar pas di layar jika terlalu besar
    robot_img = pygame.transform.scale(robot_img, (400, 300))
except FileNotFoundError:
    print(f"Error: File {GAMBAR_ROBOT} tidak ditemukan!")
    sys.exit()

# Posisi Robot di tengah layar
robot_x = (SCREEN_WIDTH - robot_img.get_width()) // 2
robot_y = (SCREEN_HEIGHT - robot_img.get_height()) // 2

# --- DEFINISI POSISI SENSOR ---
# Kita petakan posisi sensor berdasarkan koordinat relatif terhadap gambar robot
# Format: "NAMA_TOMBOL": [x_offset, y_offset, width, height]
# Offset dihitung dari pojok kiri atas gambar robot
sensor_map = {
    # --- SENSOR DEPAN (Atas) ---
    pygame.K_w: {"pos": [190, -10, 20, 40], "active": False, "label": "DEPAN TENGAH"},
    pygame.K_q: {"pos": [-10, -10, 40, 20], "active": False, "label": "DEPAN KIRI"},
    pygame.K_e: {"pos": [380, -10, 40, 20], "active": False, "label": "DEPAN KANAN"},

    # --- SENSOR BELAKANG (Bawah) ---
    pygame.K_s: {"pos": [190, 290, 20, 40], "active": False, "label": "BELAKANG TENGAH"},
    pygame.K_z: {"pos": [-10, 280, 40, 20], "active": False, "label": "BELAKANG KIRI"},
    pygame.K_c: {"pos": [380, 280, 40, 20], "active": False, "label": "BELAKANG KANAN"},

    # --- SENSOR KIRI ---
    pygame.K_a: {"pos": [-10, 130, 20, 40], "active": False, "label": "KIRI TENGAH"},
    
    # --- SENSOR KANAN ---
    pygame.K_d: {"pos": [390, 130, 20, 40], "active": False, "label": "KANAN TENGAH"},
}

# Font untuk teks
font = pygame.font.Font(None, 24)

def draw_sensors():
    for key, data in sensor_map.items():
        # Hitung posisi absolut di layar
        # Posisi Sensor = Posisi Robot + Offset Sensor
        x = robot_x + data["pos"][0]
        y = robot_y + data["pos"][1]
        w = data["pos"][2]
        h = data["pos"][3]
        
        # Tentukan warna
        color = WARNA_NYALA if data["active"] else WARNA_MATI
        
        # Gambar kotak sensor
        pygame.draw.rect(screen, color, (x, y, w, h))
        
        # Gambar outline hitam biar jelas
        pygame.draw.rect(screen, (0,0,0), (x, y, w, h), 2)

        # Tampilkan label jika aktif
        if data["active"]:
            text_surf = font.render(data["label"], True, (255, 255, 255))
            screen.blit(text_surf, (10, 10)) # Tampilkan label di pojok kiri atas layar

# --- LOOP UTAMA ---
running = True
print("Simulasi Berjalan...")
print("Gunakan tombol: W, A, S, D, Q, E, Z, C untuk menyalakan sensor.")

while running:
    # 1. Event Handling (Input User)
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        
        # Jika tombol ditekan (Sensor Mendeteksi)
        elif event.type == pygame.KEYDOWN:
            if event.key in sensor_map:
                sensor_map[event.key]["active"] = True
        
        # Jika tombol dilepas (Sensor Clear)
        elif event.type == pygame.KEYUP:
            if event.key in sensor_map:
                sensor_map[event.key]["active"] = False

    # 2. Rendering (Gambar Ulang Layar)
    screen.fill(WARNA_BG)
    
    # Gambar Robot
    screen.blit(robot_img, (robot_x, robot_y))
    
    # Gambar Sensor visualisasi
    draw_sensors()

    # Update Layar
    pygame.display.flip()

pygame.quit()
sys.exit()
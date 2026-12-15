import cv2
import numpy as np
import os
import random

# --- KONFIGURASI ---
ROOT_DIR = "Data sheet"  # Nama folder dataset Anda
TARGET_JUMLAH = 50       # Total gambar yang diinginkan per folder

def augment_image(image):
    rows, cols, _ = image.shape
    
    # 1. ROTASI (Miringkan -20 sampai +20 derajat)
    angle = random.uniform(-20, 20)
    M_rot = cv2.getRotationMatrix2D((cols/2, rows/2), angle, 1)
    img_aug = cv2.warpAffine(image, M_rot, (cols, rows), borderValue=(255,255,255))
    
    # 2. ZOOM (Scale 0.8x sampai 1.2x)
    scale = random.uniform(0.8, 1.2)
    # Resize lalu crop tengah atau padding
    new_h, new_w = int(rows * scale), int(cols * scale)
    img_scaled = cv2.resize(img_aug, (new_w, new_h))
    
    if scale > 1: # Kalau di-zoom in, crop tengahnya
        start_h = (new_h - rows) // 2
        start_w = (new_w - cols) // 2
        img_aug = img_scaled[start_h:start_h+rows, start_w:start_w+cols]
    else: # Kalau di-zoom out, beri padding hitam/putih
        pad_h = (rows - new_h) // 2
        pad_w = (cols - new_w) // 2
        img_aug = cv2.copyMakeBorder(img_scaled, pad_h, rows-new_h-pad_h, 
                                     pad_w, cols-new_w-pad_w, 
                                     cv2.BORDER_CONSTANT, value=(255,255,255))

    # 3. BRIGHTNESS (Terang/Gelap)
    value = random.uniform(0.5, 1.5)
    hsv = cv2.cvtColor(img_aug, cv2.COLOR_BGR2HSV)
    hsv = np.array(hsv, dtype=np.float64)
    hsv[:,:,2] = hsv[:,:,2] * value
    hsv[:,:,2][hsv[:,:,2]>255] = 255
    hsv = np.array(hsv, dtype=np.uint8)
    img_aug = cv2.cvtColor(hsv, cv2.COLOR_HSV2BGR)

    # 4. NOISE (Bintik-bintik simulasi kamera jelek)
    if random.random() > 0.5:
        noise = np.random.normal(0, 15, img_aug.shape).astype(np.uint8)
        img_aug = cv2.add(img_aug, noise)

    return img_aug

# --- PROGRAM UTAMA ---
folders = [f for f in os.listdir(ROOT_DIR) if os.path.isdir(os.path.join(ROOT_DIR, f))]
print(f"Ditemukan {len(folders)} folder. Memulai augmentasi...")

for folder in folders:
    folder_path = os.path.join(ROOT_DIR, folder)
    files = [f for f in os.listdir(folder_path) if f.endswith(('.jpg', '.png', '.jpeg'))]
    
    if len(files) == 0:
        print(f"[SKIP] Folder {folder} kosong!")
        continue
    
    # Ambil gambar pertama sebagai master
    master_img_path = os.path.join(folder_path, files[0])
    master_img = cv2.imread(master_img_path)
    
    if master_img is None:
        print(f"[ERROR] Gagal baca gambar di {folder}")
        continue
        
    print(f"Processing {folder}...")
    
    # Generate variasi
    for i in range(TARGET_JUMLAH):
        try:
            # Buat variasi
            new_img = augment_image(master_img)
            
            # Resize ke ukuran standar (misal 128x128) agar ringan dilatih
            new_img = cv2.resize(new_img, (128, 128))
            
            # Simpan
            save_name = f"aug_{i}_{files[0]}"
            cv2.imwrite(os.path.join(folder_path, save_name), new_img)
        except Exception as e:
            print(f"Gagal augmentasi {folder}: {e}")

print("\n=== SELESAI! SEMUA DATASET SUDAH SIAP ===")
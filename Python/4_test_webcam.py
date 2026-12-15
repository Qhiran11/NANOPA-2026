import cv2
import numpy as np
import tensorflow as tf
import os

# --- KONFIGURASI ---
MODEL_PATH = "model_kfs_fixed.keras"
DATA_DIR = "Data sheet"
IMG_SIZE = (128, 128)
THRESHOLD_AREA = 2000  # Abaikan benda kecil (noise)

# Load Model
print("Loading Model...")
model = tf.keras.models.load_model(MODEL_PATH)
class_names = sorted(os.listdir(DATA_DIR))
print(f"Model Loaded! Classes: {class_names}")

def order_points(pts):
    # Fungsi untuk mengurutkan 4 titik kotak (Kiri-Atas, Kanan-Atas, Kanan-Bawah, Kiri-Bawah)
    # Agar saat di-warp, gambarnya tidak terbalik
    rect = np.zeros((4, 2), dtype="float32")
    s = pts.sum(axis=1)
    rect[0] = pts[np.argmin(s)] # Top-left
    rect[2] = pts[np.argmax(s)] # Bottom-right
    diff = np.diff(pts, axis=1)
    rect[1] = pts[np.argmin(diff)] # Top-right
    rect[3] = pts[np.argmax(diff)] # Bottom-left
    return rect

def four_point_transform(image, pts):
    # Fungsi "Magic" untuk meluruskan kotak yang miring
    rect = order_points(pts)
    (tl, tr, br, bl) = rect
    
    # Hitung lebar & tinggi baru
    widthA = np.sqrt(((br[0] - bl[0]) ** 2) + ((br[1] - bl[1]) ** 2))
    widthB = np.sqrt(((tr[0] - tl[0]) ** 2) + ((tr[1] - tl[1]) ** 2))
    maxWidth = max(int(widthA), int(widthB))

    heightA = np.sqrt(((tr[0] - br[0]) ** 2) + ((tr[1] - br[1]) ** 2))
    heightB = np.sqrt(((tl[0] - bl[0]) ** 2) + ((tl[1] - bl[1]) ** 2))
    maxHeight = max(int(heightA), int(heightB))

    dst = np.array([
        [0, 0],
        [maxWidth - 1, 0],
        [maxWidth - 1, maxHeight - 1],
        [0, maxHeight - 1]], dtype="float32")

    M = cv2.getPerspectiveTransform(rect, dst)
    warped = cv2.warpPerspective(image, M, (maxWidth, maxHeight))
    return warped

cap = cv2.VideoCapture(2)

print("Tekan 'q' untuk keluar.")

while True:
    ret, frame = cap.read()
    if not ret: break

    # 1. PREPROCESSING UNTUK DETEKSI KOTAK
    gray = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)
    blurred = cv2.GaussianBlur(gray, (5, 5), 0)
    # Adaptive threshold bagus untuk berbagai kondisi cahaya
    edged = cv2.adaptiveThreshold(blurred, 255, cv2.ADAPTIVE_THRESH_GAUSSIAN_C, 
                                  cv2.THRESH_BINARY_INV, 11, 2)

    # 2. CARI KONTUR (Garis pinggir objek)
    contours, _ = cv2.findContours(edged.copy(), cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)
    
    # Urutkan dari yang terbesar
    contours = sorted(contours, key=cv2.contourArea, reverse=True)[:5]

    for c in contours:
        # Aproksimasi bentuk (apakah ini segiempat?)
        peri = cv2.arcLength(c, True)
        approx = cv2.approxPolyDP(c, 0.02 * peri, True)

        # Kalau punya 4 sudut dan ukurannya cukup besar -> Ini mungkin KFS!
        if len(approx) == 4 and cv2.contourArea(c) > THRESHOLD_AREA:
            
            # Gambar kotak hijau di layar utama
            cv2.drawContours(frame, [approx], -1, (0, 255, 0), 2)
            
            # 3. PERSPECTIVE TRANSFORM (Luruskan Gambar)
            # Ambil titik sudut kotak
            pts = approx.reshape(4, 2)
            try:
                warped = four_point_transform(frame, pts)
                
                # 4. PREDIKSI DENGAN AI
                img_array = cv2.resize(warped, IMG_SIZE)
                img_batch = tf.expand_dims(img_array, 0)
                
                predictions = model.predict(img_batch, verbose=0)
                score = tf.nn.softmax(predictions[0])
                predicted_class = class_names[np.argmax(score)]
                confidence = 100 * np.max(score)
                
                # Tampilkan teks label di dekat kotak
                # Warna: Hijau (Real), Merah (Fake)
                label_color = (0, 255, 0) if "real" in predicted_class else (0, 0, 255)
                text = f"{predicted_class} ({confidence:.0f}%)"
                
                # Tentukan posisi teks (di atas kotak)
                x_text = approx[0][0][0]
                y_text = approx[0][0][1] - 10
                cv2.putText(frame, text, (x_text, y_text), 
                            cv2.FONT_HERSHEY_SIMPLEX, 0.7, label_color, 2)
                
                # Tampilkan hasil "Warped" (yang dilihat AI) di jendela kecil
                cv2.imshow("AI Input (Warped)", cv2.resize(warped, (200, 200)))
                
            except Exception as e:
                pass # Kadang transformasi gagal jika kotak terlalu aneh
            
            break # Hanya deteksi 1 kotak terbesar

    cv2.imshow("R2 Auto Detect", frame)
    # cv2.imshow("Threshold", edged) # Debugging: lihat apa yang dilihat komputer

    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

cap.release()
cv2.destroyAllWindows()
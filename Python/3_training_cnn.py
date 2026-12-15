import os
import tensorflow as tf
from tensorflow.keras import layers, models
from tensorflow.keras.applications import MobileNetV3Small
from tensorflow.keras.callbacks import ModelCheckpoint, EarlyStopping

# --- KONFIGURASI ---
DATA_DIR = "Data sheet"
IMG_SIZE = (128, 128)
BATCH_SIZE = 32
EPOCHS = 20
MODEL_NAME = "model_kfs_fixed.keras"

print(f"TensorFlow Version: {tf.__version__}")

# 1. Load Dataset
train_ds = tf.keras.utils.image_dataset_from_directory(
    DATA_DIR,
    validation_split=0.2,
    subset="training",
    seed=123,
    image_size=IMG_SIZE,
    batch_size=BATCH_SIZE,
    label_mode='categorical'
)

val_ds = tf.keras.utils.image_dataset_from_directory(
    DATA_DIR,
    validation_split=0.2,
    subset="validation",
    seed=123,
    image_size=IMG_SIZE,
    batch_size=BATCH_SIZE,
    label_mode='categorical'
)

class_names = train_ds.class_names
NUM_CLASSES = len(class_names)

# Optimasi
AUTOTUNE = tf.data.AUTOTUNE
train_ds = train_ds.cache().shuffle(1000).prefetch(buffer_size=AUTOTUNE)
val_ds = val_ds.cache().prefetch(buffer_size=AUTOTUNE)

# 2. Augmentasi Data (Langsung di dalam Model)
# Ini membuat AI lebih tangguh terhadap variasi
data_augmentation = tf.keras.Sequential([
  layers.RandomFlip("horizontal_and_vertical"),
  layers.RandomRotation(0.2),
  layers.RandomZoom(0.2),
  layers.RandomContrast(0.2),
])

# 3. Arsitektur Model (FIXED STRATEGY)
# Preprocessing khusus MobileNetV3 (penting!)
preprocess_input = tf.keras.applications.mobilenet_v3.preprocess_input

# Load MobileNet tapi BEKUKAN (Freeze)
base_model = MobileNetV3Small(input_shape=IMG_SIZE + (3,),
                              include_top=False,
                              weights='imagenet')
base_model.trainable = False  # <--- KUNCI: Jangan latih otak utamanya dulu!

inputs = tf.keras.Input(shape=IMG_SIZE + (3,))
x = data_augmentation(inputs)
x = preprocess_input(x) # Normalisasi otomatis -1 s/d 1
x = base_model(x, training=False)
x = layers.GlobalAveragePooling2D()(x)
x = layers.Dropout(0.2)(x)
outputs = layers.Dense(NUM_CLASSES, activation='softmax')(x)

model = models.Model(inputs, outputs)

# 4. Compile
model.compile(optimizer=tf.keras.optimizers.Adam(learning_rate=0.001), # Learning rate standar
              loss='categorical_crossentropy',
              metrics=['accuracy'])

model.summary()

# 5. Training
print("\n--- MULAI TRAINING (FROZEN BASE) ---")
history = model.fit(
    train_ds,
    validation_data=val_ds,
    epochs=EPOCHS,
    callbacks=[
        # Stop kalau tidak ada perkembangan biar tidak buang waktu
        EarlyStopping(monitor='val_loss', patience=5, restore_best_weights=True),
        ModelCheckpoint(MODEL_NAME, save_best_only=True, monitor='val_accuracy')
    ]
)

print(f"\nTraining Selesai! Model tersimpan: {MODEL_NAME}")
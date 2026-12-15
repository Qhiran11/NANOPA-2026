#include "zvl53l1x.h"

// --- Helper Functions (Private) ---
void VL_Write(ZVL53L1X_t *dev, uint16_t reg, uint8_t value) {
    HAL_I2C_Mem_Write(dev->hi2c, VL53L1X_ADDR, reg, I2C_MEMADD_SIZE_16BIT, &value, 1, 100);
}

uint8_t VL_Read(ZVL53L1X_t *dev, uint16_t reg) {
    uint8_t value = 0;
    HAL_I2C_Mem_Read(dev->hi2c, VL53L1X_ADDR, reg, I2C_MEMADD_SIZE_16BIT, &value, 1, 100);
    return value;
}

void VL_Write16(ZVL53L1X_t *dev, uint16_t reg, uint16_t value) {
    uint8_t data[2];
    data[0] = (value >> 8) & 0xFF;
    data[1] = value & 0xFF;
    HAL_I2C_Mem_Write(dev->hi2c, VL53L1X_ADDR, reg, I2C_MEMADD_SIZE_16BIT, data, 2, 100);
}

// --- TABEL KONFIGURASI LENGKAP (WAJIB) ---
// Ini adalah 91 byte "Default Configuration" resmi dari ST Microelectronics
// Tanpa ini, sensor tidak akan stabil.
static const uint8_t VL51L1X_DEFAULT_CONFIGURATION[] = {
0x00, /* 0x2d : set bit 2 and 5 to 1 for fast plus mode (1MHz I2C), else don't touch */
0x00, /* 0x2e : bit 0 if I2C pulled up at 1.8V, else set bit 0 to 1 (pull up at AVDD) */
0x00, /* 0x2f : bit 0 if GPIO pulled up at 1.8V, else set bit 0 to 1 (pull up at AVDD) */
0x01, /* 0x30 : set bit 4 to 0 for active high interrupt and 1 for active low (default 0x01) */
0x02, /* 0x31 : bit 1 = interrupt on new ready */
0x00, /* 0x32 : not documented */
0x02, /* 0x33 : not documented */
0x08, /* 0x34 : not documented */
0x00, /* 0x35 : not documented */
0x08, /* 0x36 : not documented */
0x10, /* 0x37 : not documented */
0x01, /* 0x38 : not documented */
0x01, /* 0x39 : not documented */
0x00, /* 0x3a : not documented */
0x00, /* 0x3b : not documented */
0x00, /* 0x3c : not documented */
0x00, /* 0x3d : not documented */
0xff, /* 0x3e : not documented */
0x00, /* 0x3f : not documented */
0x0f, /* 0x40 : not documented */
0x00, /* 0x41 : not documented */
0x00, /* 0x42 : not documented */
0x00, /* 0x43 : not documented */
0x00, /* 0x44 : not documented */
0x00, /* 0x45 : not documented */
0x20, /* 0x46 : interrupt configuration 0->level 1->pulse */
0x0b, /* 0x47 : not documented */
0x00, /* 0x48 : not documented */
0x00, /* 0x49 : not documented */
0x02, /* 0x4a : not documented */
0x0a, /* 0x4b : not documented */
0x21, /* 0x4c : not documented */
0x00, /* 0x4d : not documented */
0x00, /* 0x4e : not documented */
0x05, /* 0x4f : not documented */
0x00, /* 0x50 : not documented */
0x00, /* 0x51 : not documented */
0x00, /* 0x52 : not documented */
0x00, /* 0x53 : not documented */
0xc8, /* 0x54 : not documented */
0x00, /* 0x55 : not documented */
0x00, /* 0x56 : not documented */
0x38, /* 0x57 : not documented */
0xff, /* 0x58 : not documented */
0x01, /* 0x59 : not documented */
0x00, /* 0x5a : not documented */
0x08, /* 0x5b : not documented */
0x00, /* 0x5c : not documented */
0x00, /* 0x5d : not documented */
0x01, /* 0x5e : not documented */
0xdb, /* 0x5f : not documented */
0x0f, /* 0x60 : not documented */
0x01, /* 0x61 : not documented */
0xf1, /* 0x62 : not documented */
0x0d, /* 0x63 : not documented */
0x01, /* 0x64 : Sigma threshold MSB (mm in 14.2 format for MSB+LSB) */
0x68, /* 0x65 : Sigma threshold LSB */
0x00, /* 0x66 : Min count Rate MSB (MCPS in 9.7 format for MSB+LSB) */
0x80, /* 0x67 : Min count Rate LSB */
0x08, /* 0x68 : not documented */
0xb8, /* 0x69 : not documented */
0x00, /* 0x6a : not documented */
0x00, /* 0x6b : not documented */
0x00, /* 0x6c : Intermeasurement period MSB, 32 bits register */
0x00, /* 0x6d : Intermeasurement period */
0x0f, /* 0x6e : Intermeasurement period */
0x89, /* 0x6f : Intermeasurement period LSB */
0x00, /* 0x70 : not documented */
0x00, /* 0x71 : not documented */
0x00, /* 0x72 : distance quantification */
0x00, /* 0x73 : not documented */
0x00, /* 0x74 : not documented */
0x00, /* 0x75 : not documented */
0x00, /* 0x76 : not documented */
0x01, /* 0x77 : not documented */
0x0f, /* 0x78 : not documented */
0x0d, /* 0x79 : not documented */
0x0e, /* 0x7a : not documented */
0x01, /* 0x7b : not documented */
0x00, /* 0x7c : not documented */
0x02, /* 0x7d : not documented */
0xc7, /* 0x7e : not documented */
0xff, /* 0x7f : not documented */
0x9b, /* 0x80 : not documented */
0x00, /* 0x81 : not documented */
0x00, /* 0x82 : not documented */
0x00, /* 0x83 : not documented */
0x00, /* 0x84 : not documented */
0x00, /* 0x85 : not documented */
0x00, /* 0x86 : clear interrupt, 0x01=clear */
0x00  /* 0x87 : start ranging, 0x40=start */
};

// --- Public Functions ---

uint8_t VL53L1X_Init(ZVL53L1X_t *dev, I2C_HandleTypeDef *i2c_handle) {
    dev->hi2c = i2c_handle;
    dev->Distance = 0;

    // 1. Cek Koneksi & Boot State
    // Sensor butuh waktu booting setelah power on.
    // Kita tunggu sampai register 0x00E5 bernilai 0x03 (Booted)
    uint8_t boot_state = 0;
    for (int i=0; i<100; i++) {
        boot_state = VL_Read(dev, 0x00E5);
        if (boot_state == 0x03) break; // Sudah boot
        HAL_Delay(2);
    }

    // Cek ID (0xEACC)
    uint16_t id = (VL_Read(dev, 0x010F) << 8) | VL_Read(dev, 0x0110);
    if (id != 0xEACC) return 0; // Error: ID salah

    // 2. Soft Reset (Agar kondisi bersih)
    VL_Write(dev, 0x0000, 0x00);
    HAL_Delay(100); // Tahan reset lebih lama
    VL_Write(dev, 0x0000, 0x01);
    HAL_Delay(100); // Tunggu sensor bangun dari reset

    // Cek ID (0xEACC) LAGI setelah reset untuk memastikan komunikasi hidup
    // Kadang butuh waktu
    for(int i=0; i<100; i++){
        id = (VL_Read(dev, 0x010F) << 8) | VL_Read(dev, 0x0110);
        if(id == 0xEACC) break;
        HAL_Delay(5);
    }
    if (id != 0xEACC) return 0; // Gagal bangun setelah reset

    // 3. APPLY FULL DEFAULT CONFIGURATION
    // Kita tulis 91 register sekaligus mulai dari alamat 0x002D
    for (uint8_t i = 0; i < sizeof(VL51L1X_DEFAULT_CONFIGURATION); i++) {
        VL_Write(dev, 0x002D + i, VL51L1X_DEFAULT_CONFIGURATION[i]);
    }
    HAL_Delay(10); // Beri waktu register settle

    // 4. Setting Tambahan (Long Distance Mode)
    VL_Write(dev, 0x0087, 0x40); // Start ranging
    HAL_Delay(50);
    VL_Write(dev, 0x0087, 0x00); // Stop ranging (hanya pancingan)
    HAL_Delay(10);

    // Tulis ulang beberapa timing agar stabil
    VL_Write16(dev, 0x001E, 0x0014);
    VL_Write16(dev, 0x0016, 0x0014);
    VL_Write(dev, 0x0001, 0xFF);

    return 1; // Sukses
}

void VL53L1X_StartRanging(ZVL53L1X_t *dev) {
    VL_Write(dev, 0x0087, 0x40); // Start!
}

uint16_t VL53L1X_GetDistance(ZVL53L1X_t *dev) {
    // 1. Tunggu Data Ready (Cek Bit 0 di register 0x0031)
    uint8_t status = 0;
    uint16_t retry = 500; // Timeout diperpanjang hingga ~1 detik (500x2ms)

    while (retry > 0) {
        status = VL_Read(dev, 0x0031);
        if (status & 0x01) break; // Siap!
        HAL_Delay(2);
        retry--;
    }

    if (retry == 0) {
        // Jika timeout, paksa clear interrupt supaya tidak macet selamanya
        VL_Write(dev, 0x0086, 0x01);
        return 0xFFFF;
    }

    // 2. Baca Jarak (Register 0x0096)
    uint8_t temp[2];
    HAL_I2C_Mem_Read(dev->hi2c, VL53L1X_ADDR, 0x0096, I2C_MEMADD_SIZE_16BIT, temp, 2, 50);
    dev->Distance = (temp[0] << 8) | temp[1];

    // 3. Clear Interrupt (Wajib dilakukan setelah baca!)
    VL_Write(dev, 0x0086, 0x01);

    return dev->Distance;
}

// Fungsi Debugging Tambahan
uint8_t VL53L1X_GetRangeStatus(ZVL53L1X_t *dev) {
    // Baca register RESULT__RANGE_STATUS (0x0089)
    // Tapi di VL53L1X kadang beda map, cek datasheet "One time range status"
    // Untuk VL53L1X, status range ada di Stream Range Status (0x00E5) saat boot
    // atau RESULT__RANGE_STATUS (0x0089)
    return VL_Read(dev, 0x0089); 
}

uint8_t VL53L1X_GetSystemStatus(ZVL53L1X_t *dev) {
    return VL_Read(dev, 0x0031); // SYSTEM__INTERRUPT_STATUS
}

void VL53L1X_StopRanging(ZVL53L1X_t *dev) {
    VL_Write(dev, 0x0087, 0x00);
}

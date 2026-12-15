#ifndef ZVL53L1X_H
#define ZVL53L1X_H

#include "main.h"

// Alamat Default (0x52 untuk Write, 0x53 untuk Read)
#define VL53L1X_ADDR 0x52

// Struktur data untuk menampung hasil
typedef struct {
    I2C_HandleTypeDef *hi2c;
    uint16_t Distance;
} ZVL53L1X_t;

// Fungsi-fungsi yang bisa dipanggil
uint8_t VL53L1X_Init(ZVL53L1X_t *dev, I2C_HandleTypeDef *i2c_handle);
void VL53L1X_StartRanging(ZVL53L1X_t *dev);
uint16_t VL53L1X_GetDistance(ZVL53L1X_t *dev);
void VL53L1X_StopRanging(ZVL53L1X_t *dev);

// Debug Functions
uint8_t VL53L1X_GetRangeStatus(ZVL53L1X_t *dev);
uint8_t VL53L1X_GetSystemStatus(ZVL53L1X_t *dev);

#endif

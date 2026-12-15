/*

DEFINISI PIN DAN LIBRARY

*/


#include <Wire.h>

// Definisi Alamat I2C CMPS12
#define CMPS12_ADDRESS 0x60

// Definisi Pin I2C3 (Karena I2C1 terpakai Motor)
#define I2C3_SCL PA8
#define I2C3_SDA PC9

// Instance I2C Khusus untuk I2C3
TwoWire Wire3(I2C3_SDA, I2C3_SCL);

int bearing = 0;
int8_t pitch = 0;
int8_t roll = 0;

/***************************************************
 *  TEST 4 MOTOR BASIC (NO ENCODER, NO PID)
 *  GERAKAN BOLAK-BALIK HALUS
 *  Riset KRAI 2026
 ***************************************************/

// ===== MOTOR 1 =====
#define M1_R_PWM PB14   // TIM1
#define M1_L_PWM PB13
#define M1_R_EN  PB11
#define M1_L_EN  PB12

// ===== MOTOR 2 =====
#define M2_R_PWM PE13   // TIM1
#define M2_L_PWM PE14
#define M2_R_EN  PE11
#define M2_L_EN  PE12

// ===== MOTOR 3 =====
#define M3_R_PWM PB6    // TIM4_CH1
#define M3_L_PWM PB7    // TIM4_CH2
#define M3_R_EN  PD4
#define M3_L_EN  PD5

// ===== MOTOR 4 =====
#define M4_R_PWM PB8    // TIM4_CH3
#define M4_L_PWM PB9    // TIM4_CH4
#define M4_R_EN  PE7
#define M4_L_EN  PE8

// =============================
const int PWM_MAX = 200;     // jangan 255 dulu
const int STEP    = 1;
const int DELAY_RAMP = 50;
const int DELAY_HOLD = 2000;
// =============================





///VARIABEL KECEPATAN PID
int speedY = 0;
int speedX = 0;






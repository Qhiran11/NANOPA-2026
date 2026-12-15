char input = 'b';
char input2[3];




// ===== ENCODER PIN =====
// Motor 1
#define ENC1_A PA1
#define ENC1_B PA2

// Motor 2
#define ENC2_A PA3
#define ENC2_B PA4

// Motor 3
#define ENC3_A PA6
#define ENC3_B PA5

// Motor 4
#define ENC4_A PA7
#define ENC4_B PA0

// ======== encoder variabel =======
volatile long enc[4] = {0, 0, 0, 0};     // Menyimpan jumlah tick (posisi)
volatile int lastEnc[4] = {0, 0, 0, 0};  // Menyimpan status bit terakhir (A dan B)
volatile long tempenc[4] = {1, 1, 1, 1};     // Menyimpan jumlah tick (posisi)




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



// Parameter PID
float Kp = 1.5; 
float Ki = 0.5; 
float Kd = 0.1;

long lastDeltaEnc4 = 0;
float errorI[3] = {0, 0, 0};
float lastError[3] = {0, 0, 0};
int motorPWM[3] = {0, 0, 0};










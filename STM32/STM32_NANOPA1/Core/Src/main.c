/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "i2c.h"
#include "usb_device.h"
#include "gpio.h"

/* USER CODE BEGIN Includes */
#include "usbd_cdc_if.h"
#include "string.h"
#include "stdio.h"
#include "stdarg.h"
#include "zvl53l1x.h" // <-- Tambahkan ini!
/* USER CODE END Includes */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);

/* USER CODE BEGIN 4 */
// Fungsi Print Custom ala Arduino/Python
void My_Print(const char *format, ...) {
    char buffer[100];
    va_list args;

    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);

    CDC_Transmit_FS((uint8_t*)buffer, strlen(buffer));
    HAL_Delay(10); // Delay kecil untuk stabilitas USB
}
/* USER CODE END 4 */

/**
  * @brief  The application entry point.
  * @retval int
  */
/* USER CODE BEGIN PV */
ZVL53L1X_t sensor_tof; // Objek sensor
/* USER CODE END PV */


int main(void)
{
  /* MCU Configuration--------------------------------------------------------*/
  HAL_Init();

  /* Configure the system clock */
  SystemClock_Config();

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USB_DEVICE_Init();
  MX_I2C1_Init();

  /* USER CODE BEGIN 2 */
    My_Print("Menyiapkan Sensor VL53L1X...\r\n");
    HAL_Delay(1000); // Tunggu sensor bangun

    // 1. Inisialisasi Driver dengan Retry
    int retry_init = 0;
    while (VL53L1X_Init(&sensor_tof, &hi2c1) == 0) {
        My_Print("Gagal Init Sensor! Retrying... (%d)\r\n", ++retry_init);
        HAL_Delay(1000);
        if (retry_init > 5) {
             My_Print("System Halted. Cek Kabel I2C.\r\n");
             while(1);
        }
    }

    My_Print("Sensor Siap! Mulai Mengukur...\r\n");
    // 2. Mulai Ranging (Menembak Laser)
    VL53L1X_StartRanging(&sensor_tof);
    /* USER CODE END 2 */

    /* Infinite loop */
    /* USER CODE BEGIN WHILE */
    while (1)
    {
      /* USER CODE END WHILE */

      /* USER CODE BEGIN 3 */

      // 3. Ambil Data Jarak
      uint16_t jarak_mm = VL53L1X_GetDistance(&sensor_tof);

      if (jarak_mm == 0xFFFF) {
          uint8_t sys_status = VL53L1X_GetSystemStatus(&sensor_tof);
          uint8_t range_status = VL53L1X_GetRangeStatus(&sensor_tof);
          
          My_Print("Timeout! Sys:0x%02X RngStatus:0x%02X\r\n", sys_status, range_status);

          // Coba reset ranging
          VL53L1X_StopRanging(&sensor_tof);
          HAL_Delay(10);
          VL53L1X_StartRanging(&sensor_tof);
          HAL_Delay(10);
      } else {
          // Tampilkan hasil
          My_Print("Jarak: %d mm\r\n", jarak_mm);
      }

      HAL_Delay(500); // Perlambat loop biar kebaca
    }
    /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 168;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 7;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

void Error_Handler(void)
{
  __disable_irq();
  while (1)
  {
  }
}

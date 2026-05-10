/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */


#include "ssd1306.h"
#include "fonts.h"
#include <math.h>
#include <stdio.h>
#include <string.h>


extern I2C_HandleTypeDef hi2c1;


/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

#define MPU6050_ADDR (0x68 << 1)
#define BMP280_ADDR  (0x77 << 1)

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef hadc1;

I2C_HandleTypeDef hi2c1;

UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */

int16_t Accel_X_RAW, Accel_Y_RAW, Accel_Z_RAW;
float Ax, Ay, Az;
int32_t temp_raw, press_raw;
float temperature, pressure;
char buffer[50];
uint8_t chip_id;
char chip[20];


uint16_t dig_T1;
int16_t  dig_T2, dig_T3;

uint16_t dig_P1;
int16_t  dig_P2, dig_P3, dig_P4, dig_P5, dig_P6, dig_P7, dig_P8, dig_P9;

int32_t t_fine;

uint8_t modoPantalla = 0;
uint8_t cara = 0;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ADC1_Init(void);
static void MX_I2C1_Init(void);
static void MX_USART1_UART_Init(void);
/* USER CODE BEGIN PFP */

float BMP280_ReadTemperature(void);
float BMP280_ReadPressure(void);

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  HAL_Delay(5000);
  MX_GPIO_Init();
  MX_ADC1_Init();
  MX_I2C1_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */

   if (ssd1306_Init(&hi2c1) != 0) {
     Error_Handler();
   }
   HAL_Delay(50);

   ssd1306_Fill(Black);
   ssd1306_UpdateScreen(&hi2c1);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	    if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12) == GPIO_PIN_RESET)
	    {
	        HAL_Delay(200); // debounce

	        modoPantalla = !modoPantalla;

	        ssd1306_Fill(Black);
	        ssd1306_UpdateScreen(&hi2c1);
	    }

	    if(modoPantalla == 1)
	    {
	        DibujarCara();
	        HAL_Delay(1000);
	    }

	    else
	    {

	 	   BMP280_ReadRaw();
	 	   MPU6050_Read();
	 	   temperature = BMP280_ReadTemperature();
	 	   pressure = BMP280_ReadPressure();

	        ssd1306_Fill(Black);

	        sprintf(buffer, "Ax:%.1f\n", Ax);
	        ssd1306_SetCursor(0, 0);
	        ssd1306_WriteString(buffer, Font_7x10, White);
	        HAL_UART_Transmit(&huart1, (uint8_t*)buffer, strlen(buffer), HAL_MAX_DELAY);


	        sprintf(buffer, "Ay:%.1f\n", Ay);
	        ssd1306_SetCursor(0, 9);
	        ssd1306_WriteString(buffer, Font_7x10, White);
	        HAL_UART_Transmit(&huart1, (uint8_t*)buffer, strlen(buffer), HAL_MAX_DELAY);


	        sprintf(buffer, "Az:%.1f\n", Az);
	        ssd1306_SetCursor(0, 18);
	        ssd1306_WriteString(buffer, Font_7x10, White);
	        HAL_UART_Transmit(&huart1, (uint8_t*)buffer, strlen(buffer), HAL_MAX_DELAY);

	        sprintf(buffer, "T:%.1f C\n", temperature);
	        ssd1306_SetCursor(64, 0);
	        ssd1306_WriteString(buffer, Font_7x10, White);
	        HAL_UART_Transmit(&huart1, (uint8_t*)buffer, strlen(buffer), HAL_MAX_DELAY);

	        sprintf(buffer, "P:%.1f\n", pressure);
	        ssd1306_SetCursor(64, 9);
	        ssd1306_WriteString(buffer, Font_7x10, White);
	        HAL_UART_Transmit(&huart1, (uint8_t*)buffer, strlen(buffer), HAL_MAX_DELAY);


	        ssd1306_UpdateScreen(&hi2c1);
	        HAL_Delay(100);

	    }





       /*ssd1306_Fill(Black);
       ssd1306_SetCursor(15, 3);
       ssd1306_WriteString("(^_^)", Font_16x26, White);
       ssd1306_UpdateScreen(&hi2c1);
       HAL_Delay(1000);*/


    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_ADC;
  PeriphClkInit.AdcClockSelection = RCC_ADCPCLK2_DIV6;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief ADC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC1_Init(void)
{

  /* USER CODE BEGIN ADC1_Init 0 */

  /* USER CODE END ADC1_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */

  /** Common config
  */
  hadc1.Instance = ADC1;
  hadc1.Init.ScanConvMode = ADC_SCAN_DISABLE;
  hadc1.Init.ContinuousConvMode = DISABLE;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.NbrOfConversion = 1;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_0;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC1_Init 2 */

  /* USER CODE END ADC1_Init 2 */

}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 100000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void BMP280_WhoAmI(void)
{
    HAL_StatusTypeDef status;

    status = HAL_I2C_Mem_Read(&hi2c1, BMP280_ADDR, 0xD0, I2C_MEMADD_SIZE_8BIT, &chip_id, 1, HAL_MAX_DELAY);
    ssd1306_SetCursor(64, 18);

    if(status == HAL_OK)
    {
        sprintf(chip, "ID: 0x%02X", chip_id);
    }
    else
    {
        sprintf(chip, "I2C ERROR");
    }

    ssd1306_WriteString(chip, Font_7x10, White);
    ssd1306_UpdateScreen(&hi2c1);
    HAL_Delay(1000);
}


void BMP280_Init(void)
{
    uint8_t data;
    data = 0x27;

    HAL_I2C_Mem_Write(&hi2c1, BMP280_ADDR, 0xF4, I2C_MEMADD_SIZE_8BIT, &data, 1, HAL_MAX_DELAY);
    data = 0xA0;

    HAL_I2C_Mem_Write(&hi2c1, BMP280_ADDR, 0xF5, I2C_MEMADD_SIZE_8BIT, &data, 1, HAL_MAX_DELAY);
}


void BMP280_ReadCtrlMeas(void)
{
    uint8_t reg;
    char txt[20];

    HAL_I2C_Mem_Read(&hi2c1, BMP280_ADDR, 0xF4, I2C_MEMADD_SIZE_8BIT, &reg, 1, HAL_MAX_DELAY);

    sprintf(txt, "F4: 0x%02X", reg);

    ssd1306_SetCursor(64, 18);
    ssd1306_WriteString(txt, Font_7x10, White);

    ssd1306_UpdateScreen(&hi2c1);
}

void BMP280_ReadRaw(void)
{
    uint8_t rawData[6];

    int32_t adc_P;
    int32_t adc_T;

    char txt1[25];
    char txt2[25];

    HAL_I2C_Mem_Read(&hi2c1, BMP280_ADDR, 0xF7, I2C_MEMADD_SIZE_8BIT, rawData, 6, HAL_MAX_DELAY);

    adc_P = (rawData[0] << 12) |
            (rawData[1] << 4)  |
            (rawData[2] >> 4);

    adc_T = (rawData[3] << 12) |
            (rawData[4] << 4)  |
            (rawData[5] >> 4);

    /*sprintf(txt1, "P_RAW:%ld", adc_P);
    sprintf(txt2, "T_RAW:%ld", adc_T);
    ssd1306_SetCursor(0,0);
    ssd1306_WriteString(txt1, Font_7x10, White);

    ssd1306_SetCursor(0,16);
    ssd1306_WriteString(txt2, Font_7x10, White);

    ssd1306_UpdateScreen(&hi2c1);*/
}


void BMP280_ReadCalibration(void)
{
    uint8_t calib[24];

    HAL_I2C_Mem_Read( &hi2c1, BMP280_ADDR, 0x88, I2C_MEMADD_SIZE_8BIT, calib, 24, HAL_MAX_DELAY);

    dig_T1 = (calib[1] << 8) | calib[0];
    dig_T2 = (calib[3] << 8) | calib[2];
    dig_T3 = (calib[5] << 8) | calib[4];

    dig_P1 = (calib[7] << 8) | calib[6];
    dig_P2 = (calib[9] << 8) | calib[8];
    dig_P3 = (calib[11] << 8) | calib[10];
    dig_P4 = (calib[13] << 8) | calib[12];
    dig_P5 = (calib[15] << 8) | calib[14];
    dig_P6 = (calib[17] << 8) | calib[16];
    dig_P7 = (calib[19] << 8) | calib[18];
    dig_P8 = (calib[21] << 8) | calib[20];
    dig_P9 = (calib[23] << 8) | calib[22];
}


float BMP280_ReadTemperature(void)
{
    uint8_t rawData[3];
    int32_t adc_T;
    int32_t var1, var2;
    float temperature;

    HAL_I2C_Mem_Read(&hi2c1, BMP280_ADDR, 0xFA, I2C_MEMADD_SIZE_8BIT, rawData, 3, HAL_MAX_DELAY);

    adc_T = (rawData[0] << 12) |
            (rawData[1] << 4)  |
            (rawData[2] >> 4);

    var1 = ((((adc_T >> 3) -
             ((int32_t)dig_T1 << 1))) *
             ((int32_t)dig_T2)) >> 11;

    var2 = (((((adc_T >> 4) -
              ((int32_t)dig_T1)) *
             ((adc_T >> 4) -
              ((int32_t)dig_T1))) >> 12) *
             ((int32_t)dig_T3)) >> 14;

    t_fine = var1 + var2;
    temperature = (t_fine * 5 + 128) >> 8;
    return temperature / 100.0;
}


void BMP280_ShowTemperature(void)
{
    float temp;

    char txt[25];

    temp = BMP280_ReadTemperature();

    sprintf(txt, "Temp: %.2f C", temp);

    ssd1306_Fill(Black);

    ssd1306_SetCursor(0,0);
    ssd1306_WriteString(txt, Font_7x10, White);

    ssd1306_UpdateScreen(&hi2c1);
}


float BMP280_ReadPressure(void)
{
    uint8_t rawData[3];

    int32_t adc_P;

    int64_t var1, var2, p;

    float pressure;

    HAL_I2C_Mem_Read(&hi2c1, BMP280_ADDR, 0xF7, I2C_MEMADD_SIZE_8BIT, rawData, 3, HAL_MAX_DELAY);

    adc_P = (rawData[0] << 12) | (rawData[1] << 4) | (rawData[2] >> 4);

    var1 = ((int64_t)t_fine) - 128000;
    var2 = var1 * var1 * (int64_t)dig_P6;
    var2 = var2 + ((var1 * (int64_t)dig_P5) << 17);
    var2 = var2 + (((int64_t)dig_P4) << 35);
    var1 = ((var1 * var1 * (int64_t)dig_P3) >> 8) + ((var1 * (int64_t)dig_P2) << 12);

    var1 = (((((int64_t)1) << 47) + var1)) * ((int64_t)dig_P1) >> 33;

    if (var1 == 0)
    {
        return 0;
    }
    p = 1048576 - adc_P;
    p = (((p << 31) - var2) * 3125) / var1;
    var1 = (((int64_t)dig_P9) * (p >> 13) * (p >> 13)) >> 25;
    var2 = (((int64_t)dig_P8) * p) >> 19;
    p = ((p + var1 + var2) >> 8) + (((int64_t)dig_P7) << 4);
    pressure = (float)p / 256.0;

    return pressure / 100.0;
}


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


void MPU6050_Init(void)
{
    uint8_t data = 0;

    // Wake up
    HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, 0x6B, 1, &data, 1, 100);
}


void MPU6050_Read(void)
{
    uint8_t Rec_Data[6];

    HAL_I2C_Mem_Read(&hi2c1, MPU6050_ADDR, 0x3B, 1, Rec_Data, 6, 100);

    Accel_X_RAW = (int16_t)(Rec_Data[0] << 8 | Rec_Data[1]);
    Accel_Y_RAW = (int16_t)(Rec_Data[2] << 8 | Rec_Data[3]);
    Accel_Z_RAW = (int16_t)(Rec_Data[4] << 8 | Rec_Data[5]);

    Ax = Accel_X_RAW / 16384.0;
    Ay = Accel_Y_RAW / 16384.0;
    Az = Accel_Z_RAW / 16384.0;
}


void DibujarCara(void)
{
    ssd1306_Fill(Black);

    switch(cara)
    {
        case 0:
            ssd1306_SetCursor(8, 3);
            ssd1306_WriteString("^_^", Font_16x26, White);
            break;

        case 1:
            ssd1306_SetCursor(8, 3);
            ssd1306_WriteString(">_<", Font_16x26, White);
            break;

        case 2:
            ssd1306_SetCursor(12, 3);
            ssd1306_WriteString("T_T", Font_16x26, White);
            break;
    }

    ssd1306_UpdateScreen(&hi2c1);

    cara++;

    if(cara > 2)
        cara = 0;
}


/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

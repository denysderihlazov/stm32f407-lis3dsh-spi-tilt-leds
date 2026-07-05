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

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define LIS3DSH_WHO_AM_I     0x0F
#define LIS3DSH_CTRL_REG4    0x20

#define LIS3DSH_OUT_X_L      0x28
#define LIS3DSH_OUT_X_H      0x29
#define LIS3DSH_OUT_Y_L      0x2A
#define LIS3DSH_OUT_Y_H      0x2B

#define LIS3DSH_READ          0x80

#define TILT_THRESHOLD        4000
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
SPI_HandleTypeDef hspi1;

/* USER CODE BEGIN PV */
static uint8_t who_am_i;
static int16_t accel_x;
static int16_t accel_y;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_SPI1_Init(void);
/* USER CODE BEGIN PFP */
static void LIS3DSH_WriteRegister(uint8_t reg, uint8_t value);
static uint8_t LIS3DSH_ReadRegister(uint8_t reg);
static void LIS3DSH_Init(void);
static int16_t LIS3DSH_ReadAxis(uint8_t reg_l);
static void LEDs_Off(void);
static void LED_UpdateDirection(int16_t x, int16_t y);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
static void LIS3DSH_WriteRegister(uint8_t reg, uint8_t value)
{
    uint8_t data[2];

    data[0] = reg;
    data[1] = value;

    HAL_GPIO_WritePin(LIS3DSH_CS_GPIO_Port,
                      LIS3DSH_CS_Pin,
                      GPIO_PIN_RESET);

    HAL_SPI_Transmit(&hspi1, data, 2, HAL_MAX_DELAY);

    HAL_GPIO_WritePin(LIS3DSH_CS_GPIO_Port,
                      LIS3DSH_CS_Pin,
                      GPIO_PIN_SET);
}


static uint8_t LIS3DSH_ReadRegister(uint8_t reg)
{
    uint8_t tx[2];
    uint8_t rx[2];

    tx[0] = reg | LIS3DSH_READ;
    tx[1] = 0x00;

    HAL_GPIO_WritePin(LIS3DSH_CS_GPIO_Port,
                      LIS3DSH_CS_Pin,
                      GPIO_PIN_RESET);

    HAL_SPI_TransmitReceive(&hspi1,
                            tx,
                            rx,
                            2,
                            HAL_MAX_DELAY);

    HAL_GPIO_WritePin(LIS3DSH_CS_GPIO_Port,
                      LIS3DSH_CS_Pin,
                      GPIO_PIN_SET);

    return rx[1];
}


static void LIS3DSH_Init(void)
{
    /*
     * ODR = 100 Hz
     * BDU = 1
     * XYZ enabled
     */
    LIS3DSH_WriteRegister(LIS3DSH_CTRL_REG4, 0x6F);
}


static int16_t LIS3DSH_ReadAxis(uint8_t reg_l)
{
    uint8_t low;
    uint8_t high;

    low  = LIS3DSH_ReadRegister(reg_l);
    high = LIS3DSH_ReadRegister(reg_l + 1);

    return (int16_t)(((uint16_t)high << 8) | low);
}


static void LEDs_Off(void)
{
    HAL_GPIO_WritePin(GPIOD,
                      LD_GREEN_Pin |
                      LD_ORANGE_Pin |
                      LD_RED_Pin |
                      LD_BLUE_Pin,
                      GPIO_PIN_RESET);
}


static void LED_UpdateDirection(int16_t x, int16_t y)
{
    LEDs_Off();

    int32_t abs_x = (x >= 0) ? x : -(int32_t)x;
    int32_t abs_y = (y >= 0) ? y : -(int32_t)y;

    if ((abs_x <= TILT_THRESHOLD) &&
        (abs_y <= TILT_THRESHOLD))
    {
        return;
    }

    if (abs_y > abs_x)
    {
        if (y > 0)
        {
            HAL_GPIO_WritePin(GPIOD,
                              LD_ORANGE_Pin,
                              GPIO_PIN_SET);
        }
        else
        {
            HAL_GPIO_WritePin(GPIOD,
                              LD_BLUE_Pin,
                              GPIO_PIN_SET);
        }
    }
    else
    {
        if (x > 0)
        {
            HAL_GPIO_WritePin(GPIOD,
                              LD_RED_Pin,
                              GPIO_PIN_SET);
        }
        else
        {
            HAL_GPIO_WritePin(GPIOD,
                              LD_GREEN_Pin,
                              GPIO_PIN_SET);
        }
    }
}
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
  MX_GPIO_Init();
  MX_SPI1_Init();
  /* USER CODE BEGIN 2 */

  HAL_Delay(50);

  for (uint8_t attempt = 0; attempt < 10; attempt++)
  {
      who_am_i = LIS3DSH_ReadRegister(LIS3DSH_WHO_AM_I);

      if (who_am_i == 0x3F)
      {
          break;
      }

      HAL_Delay(10);
  }

  if (who_am_i != 0x3F)
  {
      while (1)
      {
          HAL_GPIO_TogglePin(GPIOD, LD_RED_Pin);
          HAL_Delay(200);
      }
  }

  LIS3DSH_Init();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
      accel_x = LIS3DSH_ReadAxis(LIS3DSH_OUT_X_L);
      accel_y = LIS3DSH_ReadAxis(LIS3DSH_OUT_Y_L);

      LED_UpdateDirection(accel_x, accel_y);

      HAL_Delay(20);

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

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief SPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI1_Init(void)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  /* SPI1 parameter configuration*/
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_HIGH;
  hspi1.Init.CLKPhase = SPI_PHASE_2EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_16;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LIS3DSH_CS_GPIO_Port, LIS3DSH_CS_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, LD_GREEN_Pin|LD_ORANGE_Pin|LD_RED_Pin|LD_BLUE_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : LIS3DSH_CS_Pin */
  GPIO_InitStruct.Pin = LIS3DSH_CS_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LIS3DSH_CS_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : LD_GREEN_Pin LD_ORANGE_Pin LD_RED_Pin LD_BLUE_Pin */
  GPIO_InitStruct.Pin = LD_GREEN_Pin|LD_ORANGE_Pin|LD_RED_Pin|LD_BLUE_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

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

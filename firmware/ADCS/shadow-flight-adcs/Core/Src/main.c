/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "config.h"
#include "temt6000.h"
#include "ads1015.h"
#include "adxl345.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

void initialise_sun_sensors(void);
void initialise_accelerometer(void);

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */


/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;

UART_HandleTypeDef huart1;
UART_HandleTypeDef huart6;

osThreadId defaultTaskHandle;
/* USER CODE BEGIN PV */

/* task handles */
osThreadId debug_task_handle;
osThreadId read_board_voltage_task_handle;
osThreadId read_inhibit_switch_task_handle;
osThreadId activate_board_task_handle;
osThreadId deactivate_board_task_handle;
osThreadId read_mpu6050_task_handle;
osThreadId read_magnetometer_task_handle;
osThreadId read_adxl_task_handle;
osThreadId read_GPS_task_handle;
osThreadId read_sun_sensors_task_handle;

/*monitor tasks*/
osThreadId monitor_tasks_task_handle;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_USART6_UART_Init(void);
void StartDefaultTask(void const * argument);

/* USER CODE BEGIN PFP */
void ADCS_debug_task(void const* argument);
void ADCS_read_board_voltage_task(void const* argument);
void ADCS_read_inhibit_switch_task(void const* argument);
void ADCS_activate_board_task(void const* argument);
void ADCS_deactivate_board_task(void const* argument);
void ADCS_read_mpu6050_task(void const* argument);
void ADCS_read_magnetometer_task(void const* argument);
void ADCS_read_adxl_task(void const* argument);
void ADCS_read_sun_sensors_task(void const* argument);
void ADCS_read_GPS(void const* argument);
void ADCS_monitor_tasks_task(void const* argument);

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/**
 * @brief initialise sun sensors
 */
void initialise_sun_sensors(void) {
	#if ADCS_CONVERTERS_ENABLE
		sun_sensors_adc_ic_arr[0] = (sun_sensor_t){p_sun1, ADS_CH0};
		sun_sensors_adc_ic_arr[1] = (sun_sensor_t){p_sun2, ADS_CH1};
		sun_sensors_adc_ic_arr[2] = (sun_sensor_t){p_sun3, ADS_CH2};
		sun_sensors_adc_ic_arr[3] = (sun_sensor_t){p_sun4, ADS_CH3};
		sun_sensors_adc_ic_arr[4] = (sun_sensor_t){p_sun5, ADS_CH0};
		sun_sensors_adc_ic_arr[5] = (sun_sensor_t){p_sun6, ADS_CH1};
	#else
		sun_sensors_raw_adc_arr[0] = (sun_sensor_t){p_sun1, 4};
		sun_sensors_raw_adc_arr[1] = (sun_sensor_t){p_sun2, 5};
		sun_sensors_raw_adc_arr[2] = (sun_sensor_t){p_sun3, 6};
		sun_sensors_raw_adc_arr[3] = (sun_sensor_t){p_sun4, 7};
		sun_sensors_raw_adc_arr[4] = (sun_sensor_t){p_sun5, 8};
		sun_sensors_raw_adc_arr[5] = (sun_sensor_t){p_sun6, 9};
	#endif

	/* initialise sun sensors */
	for (uint8_t i = 0; i < NUM_SUN_SENSORS; i++) {
		#if ADCS_CONVERTERS_ENABLE
			TEMT6000_init(sun_sensors_adc_ic_arr[i].sensor, &hi2c1, sun_sensors_adc_ic_arr[i].channel);
		#else
			// NOTE: MAKE SURE ADC PERIPHERAL CHANNELS ARE ENABLED
			TEMT6000_init(sun_sensors_raw_adc_arr[i].sensor, &hadc1, sun_sensors_raw_adc_arr[i]->adc_channel);
		#endif
	}
}

/**
 * @brief Initialise accelerometer
 */
void initiliase_accelerometer(void){
	uint8_t init_status = ADXL345_init(p_adxl345, &hi2c1);

	if(init_status) {
		// todo: append to systems init table
	} else {
		// append to systems init table
		// report to system init handler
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
  MX_I2C1_Init();
  MX_USART1_UART_Init();
  MX_USART6_UART_Init();
  /* USER CODE BEGIN 2 */

  initialise_sun_sensors();

  /* USER CODE END 2 */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* definition and creation of defaultTask */
  osThreadDef(defaultTask, StartDefaultTask, osPriorityNormal, 0, 128);
  defaultTaskHandle = osThreadCreate(osThread(defaultTask), NULL);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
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
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE2);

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
  * @brief USART6 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART6_UART_Init(void)
{

  /* USER CODE BEGIN USART6_Init 0 */

  /* USER CODE END USART6_Init 0 */

  /* USER CODE BEGIN USART6_Init 1 */

  /* USER CODE END USART6_Init 1 */
  huart6.Instance = USART6;
  huart6.Init.BaudRate = 115200;
  huart6.Init.WordLength = UART_WORDLENGTH_8B;
  huart6.Init.StopBits = UART_STOPBITS_1;
  huart6.Init.Parity = UART_PARITY_NONE;
  huart6.Init.Mode = UART_MODE_TX_RX;
  huart6.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart6.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart6) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART6_Init 2 */

  /* USER CODE END USART6_Init 2 */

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
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPS_ACTIVATE_GPIO_Port, GPS_ACTIVATE_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : GPS_ACTIVATE_Pin */
  GPIO_InitStruct.Pin = GPS_ACTIVATE_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPS_ACTIVATE_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : GPS_PPS_Pin MAG_INT_Pin DS18B20_Pin */
  GPIO_InitStruct.Pin = GPS_PPS_Pin|MAG_INT_Pin|DS18B20_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */


/*
 *
 * ============================== WORLD ENGINE TASKS CREATION ==============================
 *
 */

/**
 * @brief This task reads the data from sensors and sends via UART for debug
 * @param argument Parameter to the task
 * @return none
 */
void ADCS_debug_task(void const * argument)
{

  for(;;)
  {

    vTaskDelay(pdMS_TO_TICKS(1));
  }

}


/**
 * @brief This task reads the data from sensors and sends via UART for debug
 * @param argument Parameter to the task
 * @return none
 */
void ADCS_read_board_voltage(void const * argument)
{

  for(;;)
  {

    vTaskDelay(pdMS_TO_TICKS(1));
  }

}

/**
 * @brief This task reads the data from sensors and sends via UART for debug
 * @param argument Parameter to the task
 * @return none
 */
void ADCS_read_inhibit_switch(void const * argument)
{

  for(;;)
  {

    vTaskDelay(pdMS_TO_TICKS(1));
  }

}


/**
 * @brief This task activates the board via a MOSFET switch
 * @param argument Parameter to the task
 * @return none
 */
void ADCS_activate_board(void const * argument)
{

  for(;;)
  {

    vTaskDelay(pdMS_TO_TICKS(1));
  }

}

/**
 * @brief This task deactivates the board via a MOSFET switch
 * @param argument Parameter to the task
 * @return none
 */
void ADCS_deactivate_board(void const * argument)
{

  for(;;)
  {

    vTaskDelay(pdMS_TO_TICKS(1));
  }

}

/**
 * @brief This task reads MPU6050 IMU sensor
 * @param argument Parameter to the task
 * @return none
 */
void ADCS_read_mpu_6050(void const * argument)
{

  for(;;)
  {

    vTaskDelay(pdMS_TO_TICKS(1));
  }

}

/**
 * @brief This task reads the magnetometer
 * @param argument Parameter to the task
 * @return none
 */
void ADCS_read_magnetometer(void const * argument)
{

  for(;;)
  {

    vTaskDelay(pdMS_TO_TICKS(1));
  }

}


/**
 * @brief This tasks reads the ADXL accelerometer
 * @param argument Parameter to the task
 * @return none
 */
void ADCS_read_adxl(void const * argument)
{

  for(;;)
  {

    vTaskDelay(pdMS_TO_TICKS(1));
  }

}


/**
 * @brief This function reads sun sensors via ADC converter
 * @param argument Parameter to the task
 * @return none
 */
void ADCS_read_sun_sensors(void const * argument)
{

  for(;;)
  {

    vTaskDelay(pdMS_TO_TICKS(1));
  }

}



/* USER CODE END 4 */

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void const * argument)
{
  /* USER CODE BEGIN 5 */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END 5 */
}

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM1 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM1)
  {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}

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

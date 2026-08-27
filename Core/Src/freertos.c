/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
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
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "FreeRTOS.h"
#include "cmsis_os2.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "lvgl.h"
#include "ili9488.h"
#include "lvgl_port_display.h"
#include "lvgl_port_touch.h"
#include "UI/ui.h"
#include "navigation_manager.h"
#include "i2c_scanner.h"
#include "i2c.h"
#include "bme280.h"
#include "sensor_shared_data.h"
#include "i2c2_bus_mutex.h"
#include "bh1750.h"
#include "backlight.h"
#include "mpu6050.h"
#include "imu_task.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
static bme280_calib_data_t bme280_calib;
sensor_shared_data_t sensor_data = { .valid = false, .light_valid = false};
/* USER CODE END Variables */
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for ui_task */
osThreadId_t ui_taskHandle;
const osThreadAttr_t ui_task_attributes = {
  .name = "ui_task",
  .stack_size = 4096 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for sensor_task */
osThreadId_t sensor_taskHandle;
const osThreadAttr_t sensor_task_attributes = {
  .name = "sensor_task",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityAboveNormal,
};
/* Definitions for imu_task */
osThreadId_t imu_taskHandle;
const osThreadAttr_t imu_task_attributes = {
  .name = "imu_task",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityAboveNormal,
};
/* Definitions for sensor_data_mutex */
osMutexId_t sensor_data_mutexHandle;
const osMutexAttr_t sensor_data_mutex_attributes = {
  .name = "sensor_data_mutex"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);
void ui_task_func(void *argument);
void sensor_task_func(void *argument);
extern void imu_task_func(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */
  /* Create the mutex(es) */
  /* creation of sensor_data_mutex */
  sensor_data_mutexHandle = osMutexNew(&sensor_data_mutex_attributes);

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
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* creation of ui_task */
  ui_taskHandle = osThreadNew(ui_task_func, NULL, &ui_task_attributes);

  /* creation of sensor_task */
  sensor_taskHandle = osThreadNew(sensor_task_func, NULL, &sensor_task_attributes);

  /* creation of imu_task */
  imu_taskHandle = osThreadNew(imu_task_func, NULL, &imu_task_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN StartDefaultTask */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END StartDefaultTask */
}

/* USER CODE BEGIN Header_ui_task_func */
/**
* @brief Function implementing the ui_task thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_ui_task_func */
__weak void ui_task_func(void *argument)
{
  /* USER CODE BEGIN ui_task_func */
	(void)argument;

	printf("project ACSE - UART Debug\r\n");

	i2c2_bus_mutex_init();
	osMutexAcquire(i2c2_bus_mutex_handle, osWaitForever);
	i2c_scan(&hi2c2);
	osMutexRelease(i2c2_bus_mutex_handle);


	ILI9488_Init();

	Backlight_Init();

	lv_init();

	lv_tick_set_cb(HAL_GetTick);

	lvgl_display_init();
	lvgl_touchscreen_init();

	ui_init();

	navigation_manager_init();

  /* Infinite loop */
  for(;;)
  {
	  osMutexAcquire(sensor_data_mutexHandle, osWaitForever);
	  sensor_shared_data_t local_copy = sensor_data;
	  osMutexRelease(sensor_data_mutexHandle);

	  if(local_copy.valid)
	  {
		  if(ui_Tempvisual != NULL)
			  lv_label_set_text_fmt(ui_Tempvisual, "%.1f°C", local_copy.temperature_c);

		  if(ui_AltitudeVisual != NULL)
			  lv_label_set_text_fmt(ui_AltitudeVisual, "%.0f m", local_copy.altitude_m);
	  }


	lv_timer_handler();
    osDelay(2);
  }
  /* USER CODE END ui_task_func */
}

/* USER CODE BEGIN Header_sensor_task_func */
/**
* @brief Function implementing the sensor_task thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_sensor_task_func */
__weak void sensor_task_func(void *argument)
{
  /* USER CODE BEGIN sensor_task_func */
	(void)argument;

	osMutexAcquire(i2c2_bus_mutex_handle, osWaitForever);
	i2c_scan(&hi2c2);
	bme280_check_chip_id(&hi2c2);
	bool bme280_ok = bme280_init(&hi2c2, &bme280_calib);
	osMutexRelease(i2c2_bus_mutex_handle);

	if(!bme280_ok)
		printf("[sensor_task] ERREUR : BME280 init échouée, tâche en veille.\r\n");

	const uint32_t BME280_READ_PERIOD_MS = 2000;

	osMutexAcquire(i2c2_bus_mutex_handle, osWaitForever);
	HAL_StatusTypeDef bh1750_init_status = BH1750_Init(&hi2c2);
	osMutexRelease(i2c2_bus_mutex_handle);

	bool bh1750_ok = (bh1750_init_status == HAL_OK);

	if(bh1750_ok)
	{
		printf("[sensor_task] BH1750 : init OK\r\n");
	}
	else
	{
		printf("BH1750 : ERREUR init échouée (code HAL = %d)\r\n ", bh1750_init_status);
	}

	const uint32_t BH1750_READ_PERIOD_MS = 2000;

  /* Infinite loop */
  for(;;)
  {
	  if(bme280_ok)
	  {
		  bme280_data_t mesure;

		  osMutexAcquire(i2c2_bus_mutex_handle, osWaitForever);
		  bool read_ok = bme280_read_data(&hi2c2, &bme280_calib, &mesure);
		  osMutexRelease(i2c2_bus_mutex_handle);

		  if(read_ok)
		  {
			  osMutexAcquire(sensor_data_mutexHandle, osWaitForever);

			  sensor_data.temperature_c = mesure.temperature_c;
			  sensor_data.altitude_m 	= mesure.altitude_m;
			  sensor_data.valid			= true;

			  osMutexRelease(sensor_data_mutexHandle);

			  printf("[sensor_task] T=%.2f°C Alt=%.1fm\r\n", mesure.temperature_c, mesure.altitude_m);
		  }
	  }

	  if(bh1750_ok)
	  {
		  uint16_t raw_light = 0;

		  osMutexAcquire(sensor_data_mutexHandle, osWaitForever);
		  HAL_StatusTypeDef light_status = BH1750_ReadRaw(&hi2c2, &raw_light);
		  osMutexRelease(sensor_data_mutexHandle);

		  if(light_status == HAL_OK)
		  {
			  float lux = BH1750_RawToLux(raw_light);

			  Backlight_UpdateFromLux(lux);

			  osMutexAcquire(sensor_data_mutexHandle, osWaitForever);

			  sensor_data.light_raw 	= raw_light;
			  sensor_data.light_lux 	= lux;
			  sensor_data.light_valid 	= true;

			  osMutexRelease(sensor_data_mutexHandle);

			  printf("[sensor_task] Lux = %.2f (brut = %u)\r\n", lux, raw_light);
		  }
		  else
		  {
			  printf("[sensor_task] ERREUR lecture BH1750, code HAL = %d\r\n", light_status);
		  }

	  }
    osDelay(BME280_READ_PERIOD_MS);
  }
  /* USER CODE END sensor_task_func */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */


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
#include "gps_task.h"
#include "stats_task.h"
#include "session_stats.h"
#include "comm_uart.h"
#include "sys_connect_ui.h"

#include <stdarg.h>
#include <string.h>
#include <stdio.h>

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define UI_GPS_TIMEOUT_MS	2000U
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
static bme280_calib_data_t bme280_calib;
sensor_shared_data_t sensor_data = { .valid = false, .light_valid = false};
session_stats_t session_stats;
volatile uint32_t g_ui_alive = 0;
extern uint32_t g_boot_rsr;
/* USER CODE END Variables */
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 512 * 4,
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
/* Definitions for gps_task */
osThreadId_t gps_taskHandle;
const osThreadAttr_t gps_task_attributes = {
  .name = "gps_task",
  .stack_size = 1024 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for stats_task */
osThreadId_t stats_taskHandle;
const osThreadAttr_t stats_task_attributes = {
  .name = "stats_task",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for comm_task */
osThreadId_t comm_taskHandle;
const osThreadAttr_t comm_task_attributes = {
  .name = "comm_task",
  .stack_size = 1024 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for sensor_data_mutex */
osMutexId_t sensor_data_mutexHandle;
const osMutexAttr_t sensor_data_mutex_attributes = {
  .name = "sensor_data_mutex"
};
/* Definitions for gps_buffer_mutex */
osMutexId_t gps_buffer_mutexHandle;
const osMutexAttr_t gps_buffer_mutex_attributes = {
  .name = "gps_buffer_mutex"
};
/* Definitions for session_stats_mutex */
osMutexId_t session_stats_mutexHandle;
const osMutexAttr_t session_stats_mutex_attributes = {
  .name = "session_stats_mutex"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */
static void ui_set_text_if_changed(lv_obj_t *label, const char *fmt, ...);
static void ui_apply_gps_squares(lv_obj_t *bandeau, uint8_t quality_level);
static void ui_sync_bandeau(lv_obj_t *bandeau, uint8_t quality_level, bool clock_valid, unsigned hh, unsigned mm);
static void lvgl_log_to_uart(lv_log_level_t level, const char *buf);
static void ui_print_lvgl_mem(const char *tag);
/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);
void ui_task_func(void *argument);
void sensor_task_func(void *argument);
extern void imu_task_func(void *argument);
extern void gps_task_func(void *argument);
extern void stats_task_func(void *argument);
extern void comm_task_func(void *argument);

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

  /* creation of gps_buffer_mutex */
  gps_buffer_mutexHandle = osMutexNew(&gps_buffer_mutex_attributes);

  /* creation of session_stats_mutex */
  session_stats_mutexHandle = osMutexNew(&session_stats_mutex_attributes);

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  i2c2_bus_mutex_init();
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

  /* creation of gps_task */
  gps_taskHandle = osThreadNew(gps_task_func, NULL, &gps_task_attributes);

  /* creation of stats_task */
  stats_taskHandle = osThreadNew(stats_task_func, NULL, &stats_task_attributes);

  /* creation of comm_task */
  comm_taskHandle = osThreadNew(comm_task_func, NULL, &comm_task_attributes);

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
	uint32_t last_alive = 0;
  /* Infinite loop */
  for(;;)
  {
	osDelay(2000);
	BSP_LED_Toggle(LED_YELLOW);

	uint32_t alive = g_ui_alive;
	printf("[mon] t = %lus ui = %lu%s | pile libre (o) ui = %lu sensor = %lu imu = %lu gps = %lu stats = %lu "
			"| tas libre = %lu (min %lu) | g_boot_rsr = 0x%081lX\r\n",
			(unsigned long)(osKernelGetTickCount() / 1000U),
			(unsigned long)alive,
			(alive == last_alive) ? "!!! FIGE !!!" : "",
			(unsigned long)uxTaskGetStackHighWaterMark((TaskHandle_t)ui_taskHandle) * 4UL,
			(unsigned long)uxTaskGetStackHighWaterMark((TaskHandle_t)sensor_taskHandle) * 4UL,
			(unsigned long)uxTaskGetStackHighWaterMark((TaskHandle_t)imu_taskHandle) * 4UL,
			(unsigned long)uxTaskGetStackHighWaterMark((TaskHandle_t)gps_taskHandle) * 4UL,
			(unsigned long)uxTaskGetStackHighWaterMark((TaskHandle_t)stats_taskHandle) * 4UL,
			(unsigned long)xPortGetFreeHeapSize(),
			(unsigned long)xPortGetMinimumEverFreeHeapSize(),
			(unsigned long)g_boot_rsr);
	last_alive = alive;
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

	ILI9488_Init();

	Backlight_Init();

	lv_init();
	lv_log_register_print_cb(lvgl_log_to_uart);

	lv_tick_set_cb(HAL_GetTick);

	lvgl_display_init();
	lvgl_touchscreen_init();

	ui_init();

	navigation_manager_init();
	ui_print_lvgl_mem("init");
	uint32_t last_mem_print_ms = osKernelGetTickCount();

	uint32_t	last_bandeau_sync_ms	= 0;
	bool		clock_valid				= false;
	uint32_t	clock_base_s			= 0;
	uint32_t	clock_base_tick_ms		= 0;
	uint32_t	last_gps_time_s			= 0xFFFFFFFFU;

  /* Infinite loop */
  for(;;)
  {
	  g_ui_alive++;
	  if((g_ui_alive & 0xFFU) == 0U)
	  {
		  BSP_LED_Toggle(LED_RED);
	  }

	  osMutexAcquire(sensor_data_mutexHandle, osWaitForever);
	  sensor_shared_data_t local_copy = sensor_data;
	  osMutexRelease(sensor_data_mutexHandle);

	  osMutexAcquire(session_stats_mutexHandle, osWaitForever);
	  session_stats_t stats_copy = session_stats;
	  osMutexRelease(session_stats_mutexHandle);


	  comm_ble_data_t ble_copy;
	  (void)comm_get_ble_data(&ble_copy);
	  sys_connect_ui_update(&ble_copy);
	  if(ble_copy.valid && (ble_copy.hr_quality == 2U) && (ble_copy.hr_bpm > 0U))
	  {
		  ui_set_text_if_changed(ui_FCVisual, "%ubpm", (unsigned)ble_copy.hr_bpm);
	  }
	  else
	  {
		  ui_set_text_if_changed(ui_FCVisual, "--- bpm");
	  }
	  if(ble_copy.valid && (ble_copy.cadence_quality == 2U))
	  {
		  ui_set_text_if_changed(ui_RPMVisual, "%u rpm", (unsigned)ble_copy.cadence_rpm);
	  }
	  else
	  {
		  ui_set_text_if_changed(ui_RPMVisual, "--- rpm");
	  }

	  if(ble_copy.hr_avg_valid)
	  {
		  ui_set_text_if_changed(ui_FCMoyVisual, "%u bpm", (unsigned)ble_copy.hr_avg_bpm);
	  }
	  else
	  {
		  ui_set_text_if_changed(ui_FCMoyVisual, "---bpm");
	  }
	  if(ble_copy.cadence_avg_valid)
	  {
		  ui_set_text_if_changed(ui_RPMVisual4, "%u rpm", (unsigned)ble_copy.cadence_avg_rpm);
	  }
	  else
	  {
		  ui_set_text_if_changed(ui_RPMVisual4, "--- rpm");
	  }


	  uint32_t now_ms = osKernelGetTickCount();
	  bool gps_ok = local_copy.gps_fix_valid &&
				  	  ((now_ms - local_copy.gps_last_update_ms) < UI_GPS_TIMEOUT_MS);
	  uint32_t gps_time_s  = (uint32_t)local_copy.gps_hour * 3600U + (uint32_t)local_copy.gps_minute * 60U
			  	  	  	  	  + (uint32_t)local_copy.gps_second;
	  if(gps_ok && (gps_time_s != last_gps_time_s))
	  {
		  last_gps_time_s		= gps_time_s;
		  clock_base_s			= gps_time_s;
		  clock_base_tick_ms	= now_ms;
		  clock_valid			= true;
	  }
	  uint32_t clock_s = 0;
	  if(clock_valid)
	  {
		  clock_s = (clock_base_s + (now_ms - clock_base_tick_ms) / 1000U) % 86400U;
	  }
	  unsigned hh = clock_s / 3600U;
	  unsigned mm = (clock_s % 3600U) / 60U;
	  unsigned ss = clock_s % 60U;

	  if(local_copy.valid)
	  {
		  ui_set_text_if_changed(ui_Tempvisual, "%.1f°C", local_copy.temperature_c);
	  }

	  if(gps_ok)
	  {
		  ui_set_text_if_changed(ui_VitesseUI, "%.1f km/h", stats_copy.speed_smoothed_kmh);
		  ui_set_text_if_changed(ui_VitesseUI2, "%.1f km/h", stats_copy.speed_smoothed_kmh);
	  }
	  else
	  {
		  ui_set_text_if_changed(ui_VitesseUI, "--,-- km/h");
		  ui_set_text_if_changed(ui_VitesseUI2, "--,-- km/h");
	  }

	  ui_set_text_if_changed(ui_moyUI,			"Moy. : %.1f km/h", stats_copy.speed_avg_kmh);
	  ui_set_text_if_changed(ui_VitesseMoyUI, 	"Moy. : %.1f km/h", stats_copy.speed_avg_kmh);
	  ui_set_text_if_changed(ui_VmaxVisual, 	"%.1f km/h", 		stats_copy.speed_max_kmh);
	  ui_set_text_if_changed(ui_AltitudeVisual, "%.0f m", 			stats_copy.altitude_fused_m);
	  ui_set_text_if_changed(ui_VAMvisual, 		"%.0f m/h", 		stats_copy.vam_m_per_h);

	  if(stats_copy.slope_calibrated)
		  ui_set_text_if_changed(ui_PenteVisual, "%.1f%%", stats_copy.slope_percent);
	  else
		  ui_set_text_if_changed(ui_PenteVisual, "--,-%%");


	  if(clock_valid)
	  {
		  ui_set_text_if_changed(ui_HeureVisual, "%02u:%02u:%02u", hh, mm, ss);
	  }
	  else
	  {
		  ui_set_text_if_changed(ui_HeureVisual, "--:--:--");
	  }

	  if(gps_ok)
	  {
		  ui_set_text_if_changed(ui_SatelliteUI, "+/- %.0fm", stats_copy.gps_accuracy_m);
	  	  ui_set_text_if_changed(ui_GPSstatusVisual, "Fix 3D\n%d Sats", local_copy.gps_satellites);
	  }
	  else
	  {
		  ui_set_text_if_changed(ui_SatelliteUI, "+/- --m");
		  ui_set_text_if_changed(ui_GPSstatusVisual, "Pas de Fix\n%d Sats", local_copy.gps_satellites);
	  }


	  if((now_ms - last_bandeau_sync_ms) >= 100U)
	  {
		last_bandeau_sync_ms = now_ms;
		lv_obj_t *bandeaux[6] = {ui_BandeauUIACSE, ui_BandeauUIACSE2, ui_BandeauUIACSE3,
									ui_BandeauUIACSE4, ui_BandeauUIACSE5, ui_BandeauUIACSE6};
		for(uint8_t i = 0; i < 6U; i++)
		{
			ui_sync_bandeau(bandeaux[i], stats_copy.gps_quality_level, clock_valid, hh, mm);
		}
	  }

	  if((now_ms - last_mem_print_ms) >= 5000U)
	  {
		  last_mem_print_ms = now_ms;
		  ui_print_lvgl_mem("init");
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

	const uint32_t BME280_READ_PERIOD_MS = 1000;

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

		  osMutexAcquire(i2c2_bus_mutex_handle, osWaitForever);
		  HAL_StatusTypeDef light_status = BH1750_ReadRaw(&hi2c2, &raw_light);
		  osMutexRelease(i2c2_bus_mutex_handle);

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
static void ui_set_text_if_changed(lv_obj_t *label, const char *fmt, ...)
{
	if(label == NULL)
	{
		return;
	}
	char buf[64];
	va_list args;
	va_start(args, fmt);
	vsnprintf(buf, sizeof(buf), fmt, args);
	va_end(args);
	if(strcmp(lv_label_get_text(label), buf) != 0)
	{
		lv_label_set_text(label, buf);
	}
}

static void ui_apply_gps_squares(lv_obj_t *bandeau, uint8_t quality_level)
{
	if(bandeau == NULL)
	{
		return;
	}

	lv_obj_t *square[3];
	square[0] = ui_comp_get_child(bandeau, UI_COMP_BANDEAUUIACSE_GPSBANDEAUSTATE1);
	square[1] = ui_comp_get_child(bandeau, UI_COMP_BANDEAUUIACSE_GPSBANDEAUSTATE2);
	square[2] = ui_comp_get_child(bandeau, UI_COMP_BANDEAUUIACSE_GPSBANDEAUSTATE3);

	const lv_color_t color_shut = lv_color_hex(0x404040);
	const lv_color_t color_wake = lv_color_hex(0x36C64C);

	for(uint8_t i = 0; i < 3U; i++)
	{
		if(square[i] == NULL)
		{
			continue;
		}
		lv_color_t	wanted  = (quality_level >= (uint8_t)(i + 1U)) ? color_wake : color_shut;
		lv_color_t	current = lv_obj_get_style_bg_color(square[i], LV_PART_MAIN);
		lv_opa_t	opa		= lv_obj_get_style_bg_opa(square[i], LV_PART_MAIN);
		if(!lv_color_eq(current, wanted) || (opa != LV_OPA_COVER))
		{
			lv_obj_set_style_bg_color(square[i], wanted, LV_PART_MAIN | LV_STATE_DEFAULT);
			lv_obj_set_style_bg_opa(square[i], LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
		}
	}
}

static void ui_sync_bandeau(lv_obj_t *bandeau, uint8_t quality_level, bool clock_valid, unsigned hh, unsigned mm)
{
	if(bandeau == NULL)
	{
		return;
	}
	lv_obj_t *lbl = ui_comp_get_child(bandeau, UI_COMP_BANDEAUUIACSE_HEUREBANDEAUUI);
	if(clock_valid)
	{
		ui_set_text_if_changed(lbl, "%02u:%02u", hh, mm);
	}
	else
	{
		ui_set_text_if_changed(lbl, "--:--");
	}
	ui_apply_gps_squares(bandeau, quality_level);
}

static void lvgl_log_to_uart(lv_log_level_t level, const char *buf)
{
	(void)level;
	printf("[LVGL] %s", buf);
}

static void ui_print_lvgl_mem(const char *tag)
{
	lv_mem_monitor_t m;
	lv_mem_monitor(&m);
	printf("[lvmem %s] total = %lu | libre = %lu | plus_gros_bloc = %lu | pic = %lu | utilise = %u%% | frag = %u%%\r\n",
			tag,
			(unsigned long)m.total_size,
			(unsigned long)m.free_size,
			(unsigned long)m.free_biggest_size,
			(unsigned long)m.max_used,
			(unsigned)m.used_pct,
			(unsigned)m.frag_pct);
}
/* USER CODE END Application */


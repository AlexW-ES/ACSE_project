/*
 * imu_task.c
 *
 *  Created on: 27 Aug 2026
 *      Author: alexa
 */


#include "imu_task.h"
#include "mpu6050.h"
#include "sensor_shared_data.h"
#include "cmsis_os.h"
#include <stdio.h>

extern sensor_shared_data_t sensor_data;
extern osMutexId_t sensor_data_mutexHandle;

#define MPU6050_TASK_PERIOD_MS		100

void imu_task_func(void *argument)
{
	(void)argument;

	HAL_StatusTypeDef init_status = MPU6050_Init();

	if(init_status == HAL_OK)
	{
		printf("[imu_task] MPU6050 initialisé avce succès (WHO_AM_I = 0x68)\r\n");
	}
	else
	{
		printf("[imu_task] ERREUR initialisation MPU6050\r\n");
	}

	for(;;)
	{
		mpu6050_raw_data_t raw_data;
		mpu6050_data_t converted_data;

		HAL_StatusTypeDef read_status = MPU6050_ReadRaw(&raw_data);

		if(read_status == HAL_OK)
		{
			MPU6050_ConvertRawData(&raw_data, &converted_data);

			osMutexAcquire(sensor_data_mutexHandle, osWaitForever);

			sensor_data.accel_x_g	= converted_data.accel_x_g;
			sensor_data.accel_y_g	= converted_data.accel_y_g;
			sensor_data.accel_z_g	= converted_data.accel_z_g;
			sensor_data.gyro_x_dps	= converted_data.gyro_x_dps;
			sensor_data.gyro_y_dps	= converted_data.gyro_y_dps;
			sensor_data.gyro_z_dps	= converted_data.gyro_z_dps;
			sensor_data.imu_valid	= true;

			osMutexRelease(sensor_data_mutexHandle);
		}
		else
		{
			osMutexAcquire(sensor_data_mutexHandle, osWaitForever);

			sensor_data.imu_valid = false;

			osMutexRelease(sensor_data_mutexHandle);
		}

		osDelay(MPU6050_TASK_PERIOD_MS);
	}
}

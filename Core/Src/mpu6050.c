/*
 * mpu6050.c
 *
 *  Created on: 26 Aug 2026
 *      Author: alexa
 */


#include "mpu6050.h"
#include "i2c2_bus_mutex.h"
#include "cmsis_os.h"
#include <string.h>

extern I2C_HandleTypeDef hi2c2;

#define MPU6050_I2C_TIMEOUT_MS	50

static HAL_StatusTypeDef MPU6050_WriteReg(uint8_t reg_addr, uint8_t value)
{
	return HAL_I2C_Mem_Write(&hi2c2, (MPU6050_I2C_ADDR << 1),
							reg_addr, I2C_MEMADD_SIZE_8BIT,
							&value, 1, MPU6050_I2C_TIMEOUT_MS);
}

HAL_StatusTypeDef MPU6050_Init(void)
{
	HAL_StatusTypeDef status = HAL_OK;

	osMutexAcquire(i2c2_bus_mutex_handle, osWaitForever);

	uint8_t who_am_i = 0;
	status = HAL_I2C_Mem_Read(&hi2c2, (MPU6050_I2C_ADDR << 1),
								MPU6050_REG_WHO_AM_I,
								I2C_MEMADD_SIZE_8BIT,
								&who_am_i,
								1, MPU6050_I2C_TIMEOUT_MS);
	if(status != HAL_OK || who_am_i != MPU6050_WHOAMI_EXPECTED)
	{
		status = HAL_ERROR;
		goto cleanup;
	}

	status = MPU6050_WriteReg(MPU6050_REG_PWR_MGMT_1, MPU6050_REG_PWR_MGMT_1_WAKEUP);
	if(status != HAL_OK)
	{
		goto cleanup;
	}

	osDelay(10);

	status = MPU6050_WriteReg(MPU6050_REG_SMPLRT_DIV, MPU6050_SMPLRT_DIV_VALUE);
	if(status != HAL_OK)
	{
		goto cleanup;
	}

	status = MPU6050_WriteReg(MPU6050_REG_CONFIG, MPU6050_CONFIG_DLPF_VALUE);
	if(status != HAL_OK)
	{
		goto cleanup;
	}

	status = MPU6050_WriteReg(MPU6050_REG_GYRO_CONFIG, MPU6050_GYRO_CONFIG_FS500);
	if(status != HAL_OK)
	{
		goto cleanup;
	}

	status = MPU6050_WriteReg(MPU6050_REG_ACCEL_CONFIG, MPU6050_ACCEL_CONFIG_FS4G);
	if(status != HAL_OK)
	{
		goto cleanup;
	}

	cleanup:

	osMutexRelease(i2c2_bus_mutex_handle);

	return status;
}

HAL_StatusTypeDef MPU6050_ReadRaw(mpu6050_raw_data_t *raw_data)
{
	if(raw_data == NULL)
	{
		return HAL_ERROR;
	}

	uint8_t buffer[14] = {0};

	osMutexAcquire(i2c2_bus_mutex_handle, osWaitForever);

	HAL_StatusTypeDef status = HAL_I2C_Mem_Read(&hi2c2, (MPU6050_I2C_ADDR << 1),
												MPU6050_REG_ACCEL_XOUT_H,
												I2C_MEMADD_SIZE_8BIT, buffer,
												sizeof(buffer), MPU6050_I2C_TIMEOUT_MS);
	osMutexRelease(i2c2_bus_mutex_handle);

	if(status != HAL_OK)
	{
		return status;
	}

	raw_data->accel_x_raw 	= (int16_t)((buffer[0] 	<< 8) 	| 	buffer[1]);
	raw_data->accel_y_raw 	= (int16_t)((buffer[2] 	<< 8) 	| 	buffer[3]);
	raw_data->accel_z_raw 	= (int16_t)((buffer[4] 	<< 8)	| 	buffer[5]);
	raw_data->temp_raw		= (int16_t)((buffer[6] 	<< 8)	| 	buffer[7]);
	raw_data->gyro_x_raw	= (int16_t)((buffer[8] 	<< 8)	| 	buffer[9]);
	raw_data->gyro_y_raw	= (int16_t)((buffer[10] << 8) 	| 	buffer[11]);
	raw_data->gyro_z_raw	= (int16_t)((buffer[12] << 8) 	| 	buffer[13]);

	return HAL_OK;
}

void MPU6050_ConvertRawData(const mpu6050_raw_data_t *raw_data, mpu6050_data_t *data)
{
	if(raw_data == NULL || data == NULL)
	{
		return;
	}

	data->accel_x_g = (float)raw_data->accel_x_raw / MPU6050_ACCEL_SENSITIVITY_4G;
	data->accel_y_g = (float)raw_data->accel_y_raw / MPU6050_ACCEL_SENSITIVITY_4G;
	data->accel_z_g = (float)raw_data->accel_z_raw / MPU6050_ACCEL_SENSITIVITY_4G;

	data->temp_c = ((float)raw_data->temp_raw / 340.0f) + 36.53f;

	data->gyro_x_dps = (float)raw_data->gyro_x_raw / MPU6050_GYRO_SENSITIVITY_500DPS;
	data->gyro_y_dps = (float)raw_data->gyro_y_raw / MPU6050_GYRO_SENSITIVITY_500DPS;
	data->gyro_z_dps = (float)raw_data->gyro_z_raw / MPU6050_GYRO_SENSITIVITY_500DPS;
}

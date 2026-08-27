/*
 * mpu6050.h
 *
 *  Created on: 26 Aug 2026
 *      Author: alexa
 */

#ifndef INC_MPU6050_H_
#define INC_MPU6050_H_

#include "main.h"

#include <stdint.h>
#include <stdbool.h>

#define MPU6050_I2C_ADDR				0x68
#define MPU6050_WHOAMI_EXPECTED			0x68
#define MPU6050_REG_SMPLRT_DIV			0x19
#define MPU6050_REG_CONFIG				0x1A
#define MPU6050_REG_GYRO_CONFIG			0x1B
#define MPU6050_REG_ACCEL_CONFIG		0x1C
#define MPU6050_REG_ACCEL_XOUT_H		0x3B
#define MPU6050_REG_PWR_MGMT_1			0x6B
#define MPU6050_REG_WHO_AM_I			0x75
#define MPU6050_REG_PWR_MGMT_1_WAKEUP	0x00
#define MPU6050_SMPLRT_DIV_VALUE		9
#define MPU6050_CONFIG_DLPF_VALUE		0x03
#define MPU6050_GYRO_CONFIG_FS500		0x08
#define MPU6050_ACCEL_CONFIG_FS4G		0x08
#define MPU6050_ACCEL_SENSITIVITY_4G	8192.0f
#define MPU6050_GYRO_SENSITIVITY_500DPS	65.5f


typedef struct{
	int16_t accel_x_raw;
	int16_t accel_y_raw;
	int16_t accel_z_raw;

	int16_t temp_raw;

	int16_t gyro_x_raw;
	int16_t gyro_y_raw;
	int16_t gyro_z_raw;
}mpu6050_raw_data_t;

typedef struct{
	float accel_x_g;
	float accel_y_g;
	float accel_z_g;

	float temp_c;

	float gyro_x_dps;
	float gyro_y_dps;
	float gyro_z_dps;
}mpu6050_data_t;


HAL_StatusTypeDef MPU6050_Init(void);
HAL_StatusTypeDef MPU6050_ReadRaw(mpu6050_raw_data_t *raw_data);

void MPU6050_ConvertRawData(const mpu6050_raw_data_t *raw_dat, mpu6050_data_t *data);

#endif /* INC_MPU6050_H_ */

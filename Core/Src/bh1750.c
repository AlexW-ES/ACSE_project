/*
 * bh1750.c
 *
 *  Created on: 26 Aug 2026
 *      Author: alexa
 */

#include "bh1750.h"
#include "cmsis_os2.h"

HAL_StatusTypeDef BH1750_Init(I2C_HandleTypeDef *hi2c)
{
	uint8_t cmd = BH1750_CMD_CONT_HIGH_RES_MODE;
	HAL_StatusTypeDef status = HAL_I2C_Master_Transmit(hi2c, BH1750_I2C_ADDR, &cmd, 1, 100);

	osDelay(BH1750_MEASUREMENT_DELAY_MS);
	return status;
}

HAL_StatusTypeDef BH1750_ReadRaw(I2C_HandleTypeDef *hi2c, uint16_t *raw_value)
{
	uint8_t raw_bytes[2] = {0};
	HAL_StatusTypeDef status = HAL_I2C_Master_Receive(hi2c, BH1750_I2C_ADDR, raw_bytes, 2, 100);

	if(status != HAL_OK)
	{
		*raw_value = 0;
		return status;
	}

	*raw_value = ((uint16_t)raw_bytes[0] << 8) | (uint16_t)raw_bytes[1];

	return HAL_OK;
}

float BH1750_RawToLux(uint16_t raw_value)
{
	return (float)raw_value / BH1750_LUX_CONVERSION_FACTOR;
}

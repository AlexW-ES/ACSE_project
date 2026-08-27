/*
 * bh1750.h
 *
 *  Created on: 26 Aug 2026
 *      Author: alexa
 */

#ifndef INC_BH1750_H_
#define INC_BH1750_H_

#include "main.h"

#define BH1750_I2C_ADDR					(0x23 << 1)
#define BH1750_CMD_CONT_HIGH_RES_MODE	0x10
#define BH1750_MEASUREMENT_DELAY_MS		180
#define BH1750_LUX_CONVERSION_FACTOR	1.2f

HAL_StatusTypeDef BH1750_Init(I2C_HandleTypeDef *hi2c);
HAL_StatusTypeDef BH1750_ReadRaw(I2C_HandleTypeDef *hi2c, uint16_t *raw_value);

float BH1750_RawToLux(uint16_t raw_value);

#endif /* INC_BH1750_H_ */

/*
 * bme280.h
 *
 *  Created on: 24 Aug 2026
 *      Author: alexa
 */

#ifndef INC_BME280_H_
#define INC_BME280_H_

#include "main.h"

#include <stdint.h>
#include <stdbool.h>

#define BME280_I2C_ADDR		(0X76 << 1)

#define BME280_REG_CHIP_ID		0xD0
#define BME280_REG_RESET		0xE0
#define BME280_REG_CTRL_HUM		0xF2
#define BME280_REG_STATUS		0xF3
#define BME280_REG_CTRL_MEAS	0xF4
#define BME280_REG_CONFIG		0xF5
#define BME280_REG_PRESS_MSB	0xF7

#define BME280_REG_CALIB_T_P_START		0x88
#define BME280_REG_CALIB_H1				0xA1
#define BME280_REG_CALIB_H2_H6_START	0xE1

#define BME280_CHIP_ID_EXPECTED		0x60


typedef struct{
	uint16_t 	dig_T1;
	int16_t 	dig_T2;
	int16_t 	dig_T3;
	uint16_t 	dig_P1;
	int16_t 	dig_P2;
	int16_t 	dig_P3;
	int16_t 	dig_P4;
	int16_t 	dig_P5;
	int16_t 	dig_P6;
	int16_t 	dig_P7;
	int16_t 	dig_P8;
	int16_t 	dig_P9;
	uint8_t 	dig_H1;
	int16_t 	dig_H2;
	uint8_t 	dig_H3;
	int16_t 	dig_H4;
	int16_t 	dig_H5;
	int8_t		dig_H6;
}bme280_calib_data_t;

typedef struct{
	float temperature_c;
	float pressure_hpa;
	float humidity_pct;
	float altitude_m;
}bme280_data_t;

bool bme280_check_chip_id(I2C_HandleTypeDef *hi2c);
bool bme280_init(I2C_HandleTypeDef *hi2c, bme280_calib_data_t *calib);
bool bme280_read_data(I2C_HandleTypeDef *hi2c, const bme280_calib_data_t *calib, bme280_data_t *out);

#endif /* INC_BME280_H_ */

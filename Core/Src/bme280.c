/*
 * bme280.c
 *
 *  Created on: 24 Aug 2026
 *      Author: alexa
 */


#include "bme280.h"
#include <stdio.h>
#include <math.h>

bool bme280_check_chip_id(I2C_HandleTypeDef *hi2c)
{
	uint8_t chip_id = 0x00;

	HAL_StatusTypeDef result = HAL_I2C_Mem_Read(hi2c, BME280_I2C_ADDR,
												BME280_REG_CHIP_ID,
												I2C_MEMADD_SIZE_8BIT,
												&chip_id, 1, 100);
	printf("\r\n--- Lecture chip_id BME280 (registre 0xD0) ---\r\n");

	if(result != HAL_OK)
	{
		printf("ERREUR : échec communication I2C (code HAL = %d)\r\n", result);
		return false;
	}
	printf("chip_id lu = 0x%02X (attendu = 0x%02X)\r\n", chip_id, BME280_CHIP_ID_EXPECTED);

	if(chip_id == BME280_CHIP_ID_EXPECTED)
	{
		printf("OK : BME280 authentique confirmé.\r\n");
		return true;
	}

	if(chip_id == 0x58)
	{
		printf("ATTENTION : 0x58 = BMP280, pas de capteur d'humidité !\r\n");
	}
	else
	{
		printf("ATTENTION : chip_id inattendu, capteur non reconnu.\r\n");
	}
	return false;
}

bool bme280_init(I2C_HandleTypeDef *hi2c, bme280_calib_data_t *calib)
{
	uint8_t reset_cmd =0xB6;
	HAL_I2C_Mem_Write(hi2c, BME280_I2C_ADDR,
					0xE0, I2C_MEMADD_SIZE_8BIT,
					&reset_cmd, 1, 100);
	HAL_Delay(100);
	uint8_t buf_tp[26] = {0};
	HAL_StatusTypeDef res = HAL_I2C_Mem_Read(hi2c, BME280_I2C_ADDR,
											BME280_REG_CALIB_T_P_START,
											I2C_MEMADD_SIZE_8BIT, buf_tp,
											sizeof(buf_tp), 100);
	if(res != HAL_OK)
	{
		printf("ERREUR bme280_init : échec lecture calibration T/P (code HAL = %d)\r\n", res);
		return false;
	}

	calib->dig_T1 = (uint16_t)(buf_tp[0] 	| 	(buf_tp[1] << 8));
	calib->dig_T2 = (int16_t)(buf_tp[2] 	| 	(buf_tp[3] << 8));
	calib->dig_T3 = (int16_t)(buf_tp[4] 	| 	(buf_tp[5] << 8));

	calib->dig_P1 = (uint16_t)(buf_tp[6] 	| 	(buf_tp[7] << 8));
	calib->dig_P2 = (int16_t)(buf_tp[8] 	| 	(buf_tp[9] << 8));
	calib->dig_P3 = (int16_t)(buf_tp[10] 	| 	(buf_tp[11] << 8));
	calib->dig_P4 = (int16_t)(buf_tp[12] 	| 	(buf_tp[13] << 8));
	calib->dig_P5 = (int16_t)(buf_tp[14] 	| 	(buf_tp[15] << 8));
	calib->dig_P6 = (int16_t)(buf_tp[16] 	| 	(buf_tp[17] << 8));
	calib->dig_P7 = (int16_t)(buf_tp[18] 	| 	(buf_tp[19] << 8));
	calib->dig_P8 = (int16_t)(buf_tp[20] 	| 	(buf_tp[21] << 8));
	calib->dig_P9 = (int16_t)(buf_tp[22] 	| 	(buf_tp[23] << 8));

	uint8_t h1_raw = 0;
	res = HAL_I2C_Mem_Read(hi2c, BME280_I2C_ADDR,
							BME280_REG_CALIB_H1,
							I2C_MEMADD_SIZE_8BIT,
							&h1_raw, 1, 100);
	if(res != HAL_OK)
	{
		printf("ERREUR bme280_init : échec lecture dig_h1 (code HAL = %d)\r\n", res);
		return false;
	}

	calib->dig_H1 = h1_raw;

	uint8_t buf_h[7] = {0};
	res = HAL_I2C_Mem_Read(hi2c, BME280_I2C_ADDR,
							BME280_REG_CALIB_H2_H6_START,
							I2C_MEMADD_SIZE_8BIT, buf_h,
							sizeof(buf_h), 100);
	if(res != HAL_OK)
	{
		printf("ERREUR bme280_init : échec lecture calibration H2-H6 (code HAL = %d)\r\n", res);
		return false;
	}

	calib->dig_H2 = (int16_t)(buf_h[0] | (buf_h[1] << 8));
	calib->dig_H3 = buf_h[2];
	calib->dig_H4 = (int16_t)(buf_h[3] << 4) | (buf_h[4] & 0x0F);
	calib->dig_H5 = (int16_t)(buf_h[5] << 4) | (buf_h[4] >> 4);
	calib->dig_H6 = (int8_t)buf_h[6];

	printf("\r\n--------------- Calibration BME280 lue avec succès ---------------\r\n");
	printf("dig_T1 = %u, dig_T2 = %d, dig_T3 = %d\r\n", calib->dig_T1, calib->dig_T2, calib->dig_T3);
	printf("dig_P1 = %u, dig_P2 = %d,  dig_P3 = %d, dig_P4 = %d, dig_P5 = %d\r\n",
			calib->dig_P1, calib->dig_P2, calib->dig_P3, calib->dig_P4, calib->dig_P5);
	printf("dig_P6 = %d, dig_P7 = %d, dig_P8 = %d, dig_P9 = %d\r\n",
			calib->dig_P6, calib->dig_P7, calib->dig_P8, calib->dig_P9);
	printf("dig_H1 = %u, dig_H2 = %d, dig_H3 = %u, dig_H4 = %d, dig_H5 = %d, dig_H6 = %d\r\n",
			calib->dig_H1, calib->dig_H2, calib->dig_H3, calib->dig_H4, calib->dig_H5, calib->dig_H6);

	uint8_t ctrl_hum_val 	= 0x01;
	uint8_t ctrl_meas_val 	= 0x57;
	uint8_t config_val		= 0x10;

	res = HAL_I2C_Mem_Write(hi2c, BME280_I2C_ADDR,
							BME280_REG_CTRL_HUM,
							I2C_MEMADD_SIZE_8BIT,
							&ctrl_hum_val, 1, 100);
	if(res != HAL_OK)
	{
		printf("ERREUR bme280_init : échec écriture ctrl_hum (code HAL = %d)\r\n", res);
		return false;
	}

	res = HAL_I2C_Mem_Write(hi2c, BME280_I2C_ADDR,
							BME280_REG_CONFIG,
							I2C_MEMADD_SIZE_8BIT,
							&config_val, 1, 100);
	if(res != HAL_OK)
	{
		printf("ERREUR bme 280 init : échec écriture config (code HAL = %d)\r\n", res);
		return false;
	}

	res = HAL_I2C_Mem_Write(hi2c, BME280_I2C_ADDR,
							BME280_REG_CTRL_MEAS,
							I2C_MEMADD_SIZE_8BIT,
							&ctrl_meas_val, 1, 100);
	if(res != HAL_OK)
	{
		printf("ERREUR bme280_init : échec écriture ctrl_meas (code HAL = %d)\r\n", res);
		return false;
	}


	printf("Configuration BME280 appliquée (oversampling x1, mode normal).\r\n");

	uint8_t readback = 0;
	HAL_I2C_Mem_Read(hi2c, BME280_I2C_ADDR, BME280_REG_CTRL_MEAS,
					I2C_MEMADD_SIZE_8BIT, &readback, 1, 100);
	if(readback != ctrl_meas_val)
	{
		printf("ERREUR bme280_init : ctrl_meas relu = 0x%02X, attendu = 0x%02X\r\n", readback, ctrl_meas_val);
		return false;
	}

	return true;
}

bool bme280_read_data(I2C_HandleTypeDef *hi2c, const bme280_calib_data_t *calib, bme280_data_t *out)
{
	uint8_t raw[8] = {0};
	HAL_StatusTypeDef res = HAL_I2C_Mem_Read(hi2c, BME280_I2C_ADDR,
											BME280_REG_PRESS_MSB,
											I2C_MEMADD_SIZE_8BIT,
											raw, sizeof(raw), 100);
	if(res != HAL_OK)
	{
		printf("ERREUR bme280_read_data : échec lecture brute (code HAL = %d)\r\n", res);
		return false;
	}

	int32_t adc_P = ((int32_t)raw[0] << 12) | ((int32_t)raw[1] << 4) | (raw[2] >> 4);
	int32_t adc_T = ((int32_t)raw[3] << 12) | ((int32_t)raw[4] << 4) | (raw[5] >> 4);
	int32_t adc_H = ((int32_t)raw[6] << 8)	| raw[7];

	if(adc_P == 0x80000 || adc_T == 0x80000)
	{
		printf("[bme280] mesure ignorée (valeur de reset 0x80000)\r\n");
		return false;
	}

	int32_t var1, var2, t_fine;

	var1 = ((((adc_T >> 3) - ((int32_t)calib->dig_T1 << 1))) * ((int32_t)calib->dig_T2)) >> 11;
	var2 = ((((adc_T >> 4) - ((int32_t)calib->dig_T1)) * ((adc_T >> 4) - ((int32_t)calib->dig_T1))) >> 12) * ((int32_t)calib->dig_T3) >> 14;
	t_fine = var1 + var2;

	int32_t T = (t_fine * 5 + 128) >> 8;
	out->temperature_c = (float)T/100.0f;

	int64_t p_var1, p_var2, p;

	p_var1 = (int64_t)t_fine - 128000;
	p_var2 = p_var1*p_var1 * (int64_t)calib->dig_P6;
	p_var2 = p_var2 + ((p_var1 * (int64_t)calib->dig_P5) << 17);
	p_var2 = p_var2 +(((int64_t)calib->dig_P4) << 35);
	p_var1 = ((p_var1*p_var1 * (int64_t)calib->dig_P3) >> 8) + ((p_var1 * (int64_t)calib->dig_P2) << 12);
	p_var1 = (((((int64_t)1) << 47) + p_var1)) * ((int64_t)calib->dig_P1) >> 33;

	if(p_var1 == 0)
	{
		printf("ERREUR bme280_read_data : p_var1 = 0, division par 0 évitée.\r\n");
		out->pressure_hpa = 0.0f;
	}
	else
	{
		p = 1048576 - adc_P;
		p =(((p << 31) - p_var2) * 3125) / p_var1;
		p_var1 = (((int64_t)calib->dig_P9) * (p >> 13) * (p>> 13)) >> 25;
		p_var2 = (((int64_t)calib->dig_P8) * p) >> 19;
		p = ((p + p_var1 + p_var2) >> 8) + (((int64_t)calib->dig_P7) << 4);
		out->pressure_hpa = ((float)p / 256.0f) / 100.0f;
	}

	int32_t h_v_x1;

	h_v_x1 = t_fine - ((int32_t)76800);
	h_v_x1 = (((((adc_H << 14) - (((int32_t)calib->dig_H4) << 20) - (((int32_t)calib->dig_H5) * h_v_x1))+((int32_t)16384)) >> 15) *
			(((((((h_v_x1 * ((int32_t)calib->dig_H6)) >> 10) * (((h_v_x1 * ((int32_t)calib->dig_H3)) >> 11) + ((int32_t)32768))) >> 10) +
					((int32_t)2097152)) * ((int32_t)calib->dig_H2) + 8192) >> 14));
	h_v_x1 = h_v_x1 - (((((h_v_x1 >> 15) * (h_v_x1 >> 15)) >> 7) * ((int32_t)calib->dig_H1)) >> 4);
	h_v_x1 = (h_v_x1 < 0) ? 0 : h_v_x1;
	h_v_x1 = (h_v_x1 > 419430400) ? 419430400 : h_v_x1;

	out->humidity_pct = (float)(h_v_x1 >> 12) / 1024.0f;

	const float sea_level_hpa = 1013.25f;
	out->altitude_m = 44330.0f * (1.0f - powf(out-> pressure_hpa / sea_level_hpa, 0.1903f));

	return true;
}

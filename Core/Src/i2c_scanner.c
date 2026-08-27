/*
 * i2c_scanner.c
 *
 *  Created on: 24 Aug 2026
 *      Author: alexa
 */


#include "i2c_scanner.h"
#include <stdio.h>

void i2c_scan(I2C_HandleTypeDef *hi2c)
{
	uint8_t devices_found = 0;

	printf("\r\n===========================================================================\r\n");
	printf("          SCAN I2C2 (PF0 = SDA / PF1 = SCL) EN COURS\r\n");
	printf("===========================================================================\r\n");

	for(uint8_t addr = 0x08; addr <= 0x77; addr++)
	{
		HAL_StatusTypeDef result = HAL_I2C_IsDeviceReady(hi2c, (uint16_t)(addr << 1), 3, 10);

		if (result == HAL_OK)
		{
			printf("   -> Device trouvé à l'adresse 0x%02X\r\n", addr);
			devices_found++;

			if (addr == 0x41)
				printf("   (correspond à ILI2130 - tactile écran)\r\n");
			if (addr == 0x76)
				printf("   (correspond à BME280 - SDO = GND)\r\n");
			if (addr == 0x77)
				printf("   (correspond à BME280 - SDO = VDD)\r\n");
			if (addr == 0x68)
				printf("   (correspond à MPU6050 - AD0 = GND)\r\n");
			if (addr == 0x23)
				printf("   (correspond à BH1750 - ADDR = GND)\r\n");
		}
	}

	printf("\r\n===========================================================================\r\n");
	printf("   SCAN TERMINE : %d device(s) trouvé(s)\r\n", devices_found);
	printf("===========================================================================\r\n");
}

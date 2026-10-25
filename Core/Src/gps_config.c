/*
 * gps_config.c
 *
 *  Created on: 24 Sept 2026
 *      Author: alexa
 */


#include "gps_config.h"
#include "usart.h"
#include "cmsis_os2.h"
#include <string.h>
#include <stdio.h>

#define GPS_BAUD_INITIAL	9600U
#define GPS_BAUD_TARGET		115200U
#define GPS_RATE_HZ			5U
#define UBX_MAX_PAYLOAD		20U

static void ubx_checksum(const uint8_t *data, uint16_t len, uint8_t *ck_a, uint8_t *ck_b)
{
	*ck_a = 0;
	*ck_b = 0;
	for(uint16_t i = 0; i < len; i++)
	{
		*ck_a = (uint8_t)(*ck_a + data[i]);
		*ck_b = (uint8_t)(*ck_b + *ck_a);
	}
}

static void ubx_send(uint8_t cls, uint8_t id, const uint8_t *payload, uint16_t len)
{
	uint8_t frame [8U + UBX_MAX_PAYLOAD];

	frame[0] = 0xB5;
	frame[1] = 0x62;
	frame[2] = cls;
	frame[3] = id;
	frame[4] = (uint8_t)(len & 0xFFU);
	frame[5] = (uint8_t)(len >> 8);

	memcpy(&frame[6], payload, len);
	ubx_checksum(&frame[2], (uint16_t)(len + 4U), &frame[6U + len], &frame[7U + len]);

	HAL_UART_Transmit(&huart1, frame, (uint16_t)(len + 8U), 200);

}

static void ubx_set_nmea_rate(uint8_t nmea_id, uint8_t rate)
{
	uint8_t payload[3] = { 0xF0U, nmea_id, rate};
	ubx_send(0x06, 0x01, payload, sizeof(payload));
	osDelay(30);
}

static void ubx_set_rate_hz(uint16_t hz)
{
	uint16_t meas_ms = (uint16_t)(1000U / hz);
	uint8_t payload[6] = {
			(uint8_t)(meas_ms & 0xFFU),
			(uint8_t)(meas_ms >> 8),
			0x01, 0x00,
			0x01, 0x00
	};
	ubx_send(0x06, 0x08, payload, sizeof(payload));
	osDelay(30);
}

static void ubx_set_port_baud(uint32_t baud)
{
	uint8_t payload[20] = {0};
	payload[0]	= 0x01;
	payload[4] 	= 0xD0;
	payload[5] 	= 0x08;
	payload[8] 	= (uint8_t)(baud & 0xFFU);
	payload[9] 	= (uint8_t)((baud >> 8) & 0xFFU);
	payload[10] = (uint8_t)((baud >> 16) & 0xFFU);
	payload[11] = (uint8_t)((baud >> 24) & 0xFFU);
	payload[12] = 0x03;
	payload[14] = 0x03;

	ubx_send(0x06, 0x00, payload, sizeof(payload));
}

static void stm32_uart_set_baud(uint32_t baud)
{
	huart1.Init.BaudRate = baud;
	if(HAL_UART_Init(&huart1) != HAL_OK)
	{
		printf("[gps_config] ERREUR HAL_UART_Init (baud %lu)\r\n", (unsigned long)baud);
	}
}

static void gps_apply_nmea_and_rate(void)
{
	ubx_set_nmea_rate(0x00, 1);
	ubx_set_nmea_rate(0x04, 1);
	ubx_set_nmea_rate(0x01, 0);
	ubx_set_nmea_rate(0x02, 0);
	ubx_set_nmea_rate(0x03, 0);
	ubx_set_nmea_rate(0x05, 0);

	ubx_set_rate_hz(GPS_RATE_HZ);
}

void gps_config_init(void)
{
	gps_apply_nmea_and_rate();
}

/*
 * uart_protocol.h
 *
 *  Created on: 15 Sept 2026
 *      Author: alexa
 */

#ifndef INC_UART_PROTOCOL_H_
#define INC_UART_PROTOCOL_H_

#include <stdint.h>

#define UART_FRAME_HEADER_0			0xAA
#define UART_FRAME_HEADER_1			0x55
#define MSG_TYPE_REALTIME_DATA		0x01
#define MSG_TYPE_BLE_SENSOR_DATA	0xA1
#define MSG_TYPE_SCAN_CMD			0x02
#define MSG_TYPE_SCAN_RESULT		0xA2
#define MSG_TYPE_LAP_MARKER			0x03
#define UART_MAX_PAYLOAD_SIZE		64
#define UART_FRAME_OVERHEAD			7

typedef struct __attribute__((packed)){
	uint32_t 	timestamp_ms;

	float 		speed_kmh;

	uint32_t 	heart_rate_bpm;

	float 		altitude_m;
	float		pente_pct;
	float		temperature_c;

	double		latitude;
	double		longitude;

	uint8_t		cadence_rpm;
	uint8_t		ai_effort_score;
	uint8_t		ai_fatigue_score;
	uint8_t		ai_anomaly_flag;

	uint16_t	ai_power_watts;
	uint16_t	calories_kcal;
	uint16_t	tss;

	uint8_t		battery_pct;
	uint8_t		gps_fix_quality;
	uint8_t		gps_satellites;

	uint16_t	vam_mh;
}realtime_data_t;

typedef struct __attribute__((packed)){
	uint8_t 	hr_bpm;
	uint8_t		hr_quality;

	uint16_t	rr_interval_ms;

	uint8_t		cadence_rpm;
	uint8_t		cadence_quality;

	uint16_t	reserved;
}ble_sensor_data_t;


static inline uint16_t crc16_modbus(const uint8_t *data, uint16_t length)
{
	uint16_t crc = 0xFFFF;

	for(uint16_t pos = 0; pos < length; pos++)
	{
		crc ^= (uint16_t)data[pos];

		for(uint8_t bit = 0; bit < 8; bit++)
		{
			if(crc & 0x0001)
			{
				crc = (crc >> 1) ^ 0xA001;
			}
			else
			{
				crc = crc >> 1;
			}
		}
	}

	return crc;
}

#endif /* INC_UART_PROTOCOL_H_ */

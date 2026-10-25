/*
 * gps_task.c
 *
 *  Created on: 30 Aug 2026
 *      Author: alexa
 */


#include "gps_config.h"
#include "gps_task.h"
#include "gps_uart.h"
#include "gps_parser.h"
#include "sensor_shared_data.h"
#include "cmsis_os2.h"
#include <string.h>
#include <stdio.h>

extern sensor_shared_data_t sensor_data;
extern osMutexId_t sensor_data_mutexHandle;
extern osThreadId_t stats_taskHandle;

#define NMEA_LINE_MAX		128U
#define GPS_LOG_PERIOD_MS	1000U
#define	GPS_LOG_ENABLE		1

static char		s_line_buf[NMEA_LINE_MAX];
static uint16_t	s_line_len = 0;
static bool		s_line_overflow = false;

static uint16_t	s_gga_count = 0;
static uint16_t	s_rmc_count	= 0;
static uint32_t	s_last_log_ms = 0;
static bool		s_last_fix = false;
static uint8_t	s_last_sats = 0;
static float	s_last_hdop = 0.0f;
static float	s_last_speed_kmh = 0.0f;

static void gps_handle_line(const char *line, uint16_t len)
{
	gps_parsed_data_t parsed;
	memset(&parsed, 0, sizeof(parsed));

	if(len < 6U)
	{
		return;
	}

	if(strncmp(&line[3], "GGA", 3) == 0)
	{
		if(!gps_parser_parse_gga(line, &parsed))
		{
			return;
		}

		osMutexAcquire(sensor_data_mutexHandle, osWaitForever);
		sensor_data.gps_fix_valid 	= parsed.fix_valid;
		sensor_data.gps_hdop		= parsed.hdop;
		sensor_data.gps_satellites	= parsed.satellites_used;
		if(parsed.fix_valid)
		{
			sensor_data.gps_latitude_deg	= parsed.latitude_deg;
			sensor_data.gps_longitude_deg	= parsed.longitude_deg;
			sensor_data.gps_altitude_m		= parsed.altitude_m;
			sensor_data.gps_hour			= parsed.hour;
			sensor_data.gps_minute			= parsed.minute;
			sensor_data.gps_second			= parsed.second;
		}
		sensor_data.gps_last_update_ms = osKernelGetTickCount();
		osMutexRelease(sensor_data_mutexHandle);

		s_gga_count++;
		s_last_fix	= parsed.fix_valid;
		s_last_sats	= parsed.satellites_used;
		s_last_hdop	= parsed.hdop;
	}
	else if(strncmp(&line[3], "RMC", 3) == 0)
	{
		if(!gps_parser_parse_rmc(line, &parsed))
		{
			return;
		}

		float speed = parsed.fix_valid ? parsed.speed_kmh : 0.0f;

		osMutexAcquire(sensor_data_mutexHandle, osWaitForever);
		sensor_data.gps_speed_kmh		= speed;
		sensor_data.gps_last_update_ms	= osKernelGetTickCount();
		osMutexRelease(sensor_data_mutexHandle);

		s_rmc_count++;
		s_last_speed_kmh = speed;

		if(stats_taskHandle != NULL)
		{
			osThreadFlagsSet(stats_taskHandle, 0x01);
		}
	}
	else
	{

	}
}

static void gps_feed_byte(uint8_t c)
{
	if(c == '$')
	{
		s_line_len = 0;
		s_line_overflow = false;
	}

	if(s_line_len == 0U && c != '$')
	{
		return;
	}

	if(c == '\n')
	{
		if(!s_line_overflow && s_line_len > 0U)
		{
			if(s_line_buf[s_line_len - 1U] == '\r')
			{
				s_line_len--;
			}
			s_line_buf[s_line_len] = '\0';
			gps_handle_line(s_line_buf, s_line_len);
		}
		s_line_len = 0;
		s_line_overflow = false;
		return;
	}

	if(s_line_len < (NMEA_LINE_MAX - 1U))
	{
		s_line_buf[s_line_len++] = (char)c;
	}
	else
	{
		s_line_overflow = true;
	}
}

void gps_task_func(void *argument)
{
	(void)argument;

	osThreadId_t self_handle = osThreadGetId();

	gps_config_init();
	gps_uart_init(self_handle);


	printf("[gps_task] Démarrage - En attente de la trame NMEA...\r\n");
	s_last_log_ms = osKernelGetTickCount();

	for(;;)
	{
		uint32_t res = osThreadFlagsWait(0x01, osFlagsWaitAny, GPS_LOG_PERIOD_MS);

		if((res & 0x80000000U) == 0U)
		{
			uint8_t c;
			while(gps_uart_pop_byte(&c))
			{
				gps_feed_byte(c);
			}
		}

#if GPS_LOG_ENABLE
		uint32_t now = osKernelGetTickCount();
		if((now - s_last_log_ms) >= GPS_LOG_PERIOD_MS)
		{
			s_last_log_ms = now;
			printf("[gps] %u GGA/s, %u RMC/s | fix = %d sats = %u hdop = %.1f speed = %.2f km/h\r\n",
					(unsigned)s_gga_count, (unsigned)s_rmc_count, s_last_fix, (unsigned)s_last_sats,
					s_last_hdop, s_last_speed_kmh);
			s_gga_count = 0;
			s_rmc_count = 0;
		}
#endif
	}
}

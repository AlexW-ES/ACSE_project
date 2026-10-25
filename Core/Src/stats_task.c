/*
 * stats_task.c
 *
 *  Created on: 31 Aug 2026
 *      Author: alexa
 */


#include "stats_task.h"
#include "session_stats.h"
#include "sensor_shared_data.h"
#include "cmsis_os2.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>

extern sensor_shared_data_t sensor_data;
extern osMutexId_t sensor_data_mutexHandle;

extern session_stats_t session_stats;
extern osMutexId_t session_stats_mutexHandle;

#define STATS_MAX_WAIT_MS				1000U
#define GPS_TIMEOUT_MS					2000U
#define SPEED_SMOOTHING_ALPHA			0.5f
#define SPEED_ZERO_DEADBAND_KMH			1.0f
#define GPS_UERE_METERS					4.0f
#define GPS_QUALITY_THRESHOLD_GOOD		5.0f
#define GPS_QUALITY_THRESHOLD_MEDIUM	15.0f

#define ALTITUDE_CYCLE_MS				1000U
#define BARO_EMA_ALPHA					0.3f
#define GPS_ALT_MAX_HDOP				4.0f
#define GPS_ALT_MIN_SATS				6U
#define CALIB_SAMPLES					5U
#define OFFSET_UPDATE_PERIOD_MS			10000U
#define OFFSET_EMA_ALPHA				0.05f
#define VAM_WINDOW_SIZE					30U
#define VAM_DEADBAND_M_PER_H			30.0f
#define VAM_REST_CYCLES					10U

static float vam_regression_m_per_h(const float *t_s, const float *y_m)
{
	const float n = (float)VAM_WINDOW_SIZE;
	float mean_t = 0.0f;
	float mean_y = 0.0f;
	for(uint8_t i = 0; i < VAM_WINDOW_SIZE; i++)
	{
		mean_t += t_s[i];
		mean_y += y_m[i];
	}
	mean_t /= n;
	mean_y /= n;
	float num = 0.0f;
	float den = 0.0f;
	for(uint8_t i = 0; i < VAM_WINDOW_SIZE; i++)
	{
		float dt = t_s[i] - mean_t;
		num += dt * (y_m[i] - mean_y);
		den += dt * dt;
	}
	if(den < 1.0f)
	{
		return 0.0f;
	}
	return (num / den) * 3600.0f;
}

void stats_task_func(void *argument)
{
	(void)argument;

	float		speed_smoothed_kmh 		= 0.0f;
	bool		speed_initialized  		= false;
	float		baro_smoothed_m			= 0.0f;
	bool		baro_initialized		= false;
	float		altitude_offset_m		= 0.0f;
	uint8_t		calib_count				= 0;
	uint32_t	last_offset_update_ms	= 0;
	uint32_t	last_altitude_cycle_ms	= 0;

	static float altitude_history[VAM_WINDOW_SIZE];
	static float altitude_time_s[VAM_WINDOW_SIZE];
	uint32_t 	t0_ms			= 0;
	uint8_t		history_index 	= 0;
	uint8_t		rest_cycles		= 0;
	bool		history_full	= false;

	printf("[stats_task] Démarrage (piloté par les données GPS)\r\n");

	for(;;)
	{
		uint32_t flags = osThreadFlagsWait(0x01, osFlagsWaitAny, STATS_MAX_WAIT_MS);
		bool new_gps_data = ((int32_t)flags >= 0);
		uint32_t now_ms = osKernelGetTickCount();

		osMutexAcquire(sensor_data_mutexHandle, osWaitForever);
		sensor_shared_data_t snap = sensor_data;
		osMutexRelease(sensor_data_mutexHandle);

		bool gps_ok = snap.gps_fix_valid && ((now_ms - snap.gps_last_update_ms) < GPS_TIMEOUT_MS);

		if(!gps_ok)
		{
			speed_smoothed_kmh = 0.0f;
			speed_initialized = false;
		}
		else if(new_gps_data)
		{
			if(!speed_initialized)
			{
				speed_smoothed_kmh = snap.gps_speed_kmh;
				speed_initialized = true;
			}
			else
			{
				speed_smoothed_kmh += SPEED_SMOOTHING_ALPHA * (snap.gps_speed_kmh - speed_smoothed_kmh);
			}
		}
		else
		{

		}

		float speed_out_kmh = (speed_smoothed_kmh < SPEED_ZERO_DEADBAND_KMH) ? 0.0f : speed_smoothed_kmh;

		float accuracy_m = 0.0f;
		uint8_t quality = 0;

		if(gps_ok)
		{
			accuracy_m = snap.gps_hdop * GPS_UERE_METERS;
			if(accuracy_m < GPS_QUALITY_THRESHOLD_GOOD)			{ quality = 3; }
			else if(accuracy_m < GPS_QUALITY_THRESHOLD_MEDIUM)	{ quality = 2; }
			else												{ quality = 1; }
		}

		osMutexAcquire(session_stats_mutexHandle, osWaitForever);
		session_stats.speed_smoothed_kmh	= speed_out_kmh;
		session_stats.gps_accuracy_m		= accuracy_m;
		session_stats.gps_quality_level		= quality;
		if(gps_ok && new_gps_data)
		{
			if(speed_out_kmh > session_stats.speed_max_kmh)
			{
				session_stats.speed_max_kmh = speed_out_kmh;
			}
			session_stats.speed_sample_count++;
			session_stats.speed_avg_kmh += (speed_out_kmh - session_stats.speed_avg_kmh) / (float)session_stats.speed_sample_count;
		}
		osMutexRelease(session_stats_mutexHandle);

		if(snap.valid && ((now_ms - last_altitude_cycle_ms) >= ALTITUDE_CYCLE_MS))
		{
			last_altitude_cycle_ms = now_ms;

			if(!baro_initialized)
			{
				baro_smoothed_m = snap.altitude_m;
				baro_initialized = true;
				t0_ms = now_ms;
			}
			else
			{
				baro_smoothed_m += BARO_EMA_ALPHA * (snap.altitude_m - baro_smoothed_m);
			}

			bool gps_alt_ok = gps_ok && (snap.gps_hdop > 0.0f) && (snap.gps_hdop <= GPS_ALT_MAX_HDOP)
							&& (snap.gps_satellites >= GPS_ALT_MIN_SATS);

			if(gps_alt_ok)
			{
				float error_m = snap.gps_altitude_m - baro_smoothed_m;
				if(calib_count < CALIB_SAMPLES)
				{
					altitude_offset_m += (error_m - altitude_offset_m);
					calib_count++;
					last_offset_update_ms = now_ms;
				}
				else if((now_ms - last_offset_update_ms) >= OFFSET_UPDATE_PERIOD_MS)
				{
					last_offset_update_ms = now_ms;
					altitude_offset_m += OFFSET_EMA_ALPHA * (error_m - altitude_offset_m);
				}
			}

			float altitude_fused_m = baro_smoothed_m + altitude_offset_m;
			altitude_history[history_index] = baro_smoothed_m;
			altitude_time_s[history_index] = (float)(now_ms - t0_ms) / 1000.0f;
			history_index = (uint8_t)((history_index + 1U) % VAM_WINDOW_SIZE);

			if(history_index == 0U)
			{
				history_full = true;
			}

			if(gps_ok && (speed_out_kmh <= 0.0f))
			{
				if(rest_cycles < 255U)
				{
					rest_cycles++;
				}
			}
			else
			{
				rest_cycles = 0U;
			}

			float vam = 0.0f;
			if(history_full)
			{
				vam = vam_regression_m_per_h(altitude_time_s, altitude_history);
			}
			if(vam > -VAM_DEADBAND_M_PER_H && vam < VAM_DEADBAND_M_PER_H)
			{
				vam = 0.0f;
			}

			if(rest_cycles >= VAM_REST_CYCLES)
			{
				vam = 0.0f;
			}

			osMutexAcquire(session_stats_mutexHandle, osWaitForever);
			session_stats.altitude_fused_m		= altitude_fused_m;
			session_stats.vam_m_per_h			= vam;
			session_stats.altitude_calibrated	= (calib_count > 0U);
			osMutexRelease(session_stats_mutexHandle);

			printf("[stats] v = %.1f km/h | alt = %.1f m (baro %.1f, off %.1f, cal %u/%u) | VAM = %.0f m/h | gps = %d  hdop = %.1f\r\n",
					speed_out_kmh, altitude_fused_m, baro_smoothed_m, altitude_offset_m,
					(unsigned)calib_count, (unsigned)CALIB_SAMPLES, vam, gps_ok, snap.gps_hdop);
		}
	}
}

/*
 * session_stats.h
 *
 *  Created on: 31 Aug 2026
 *      Author: alexa
 */

#ifndef INC_SESSION_STATS_H_
#define INC_SESSION_STATS_H_

#include <stdint.h>
#include <stdbool.h>

typedef struct{
	float speed_max_kmh;
	float speed_avg_kmh;
	float speed_smoothed_kmh;

	uint32_t speed_sample_count;

	float altitude_fused_m;

	bool altitude_calibrated;

	float vam_m_per_h;

	float gps_accuracy_m;

	uint8_t gps_quality_level;

	float slope_percent;

	bool slope_calibrated;
}session_stats_t;

#endif /* INC_SESSION_STATS_H_ */

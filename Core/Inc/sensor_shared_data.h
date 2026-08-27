/*
 * sensor_shared_data.h
 *
 *  Created on: 25 Aug 2026
 *      Author: alexa
 */

#ifndef INC_SENSOR_SHARED_DATA_H_
#define INC_SENSOR_SHARED_DATA_H_

#include <stdint.h>
#include <stdbool.h>

typedef struct{
	float temperature_c;
	float altitude_m;

	float light_lux;
	uint16_t light_raw;

	float accel_x_g;
	float accel_y_g;
	float accel_z_g;

	float gyro_x_dps;
	float gyro_y_dps;
	float gyro_z_dps;

	bool valid;
	bool light_valid;
	bool imu_valid;
}sensor_shared_data_t;


#endif /* INC_SENSOR_SHARED_DATA_H_ */

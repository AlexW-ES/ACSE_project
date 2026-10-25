/*
 * gps_parser.h
 *
 *  Created on: 30 Aug 2026
 *      Author: alexa
 */

#ifndef INC_GPS_PARSER_H_
#define INC_GPS_PARSER_H_

#include <stdint.h>
#include <stdbool.h>

typedef struct{
	bool	fix_valid;

	double	latitude_deg;
	double	longitude_deg;

	float	altitude_m;
	float	speed_kmh;

	uint8_t	satellites_used;

	float hdop;

	uint8_t hour;
	uint8_t minute;
	uint8_t second;
	uint8_t day;
	uint8_t month;
	uint8_t year;

}gps_parsed_data_t;

bool gps_parser_parse_gga(const char *line, gps_parsed_data_t *out_data);
bool gps_parser_parse_rmc(const char *line, gps_parsed_data_t *out_data);
bool gps_parser_verify_checksum(const char *line);


#endif /* INC_GPS_PARSER_H_ */

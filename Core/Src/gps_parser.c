/*
 * gps_parser.c
 *
 *  Created on: 30 Aug 2026
 *      Author: alexa
 */


#include "gps_parser.h"
#include <string.h>
#include <stdlib.h>

static int nmea_split_fields(char *line, char *fields[], int max_fields)
{
	int count = 0;
	char *p = line;
	fields[count++] = p;

	while(*p != '\0' && count < max_fields)
	{
		if(*p == ',')
		{
			*p = '\0';
			fields[count++] = p + 1;
		}

		if(*p == '*')
		{
			*p = '\0';
			break;
		}

		p++;
	}

	return count;
}

bool gps_parser_verify_checksum(const char *line)
{
	if(line[0] != '$')
	{
		return false;
	}

	const char *star = strchr(line, '*');
	if(star == NULL)
	{
		return false;
	}

	uint8_t computed_checksum = 0;

	for(const char *p = line + 1; p < star; p++)
	{
		computed_checksum ^= (uint8_t)(*p);
	}

	uint8_t received_checksum = (uint8_t)strtol(star + 1, NULL, 16);

	return(computed_checksum == received_checksum);
}

bool gps_parser_parse_gga (const char *line, gps_parsed_data_t *out_data)
{
	if(!gps_parser_verify_checksum(line))
	{
		return false;
	}

	char working_copy[128];
	strncpy(working_copy, line, sizeof(working_copy) - 1);
	working_copy[sizeof(working_copy) -1] = '\0';
	char *fields[16];
	int field_count = nmea_split_fields(working_copy, fields, 16);

	if(field_count < 14)
	{
		return false;
	}

	int fix_quality = atoi(fields[6]);
	out_data->fix_valid = (fix_quality > 0);

	if(!out_data->fix_valid)
	{
		return true;
	}

	if(strlen(fields[1]) >= 6)
	{
		char hh[3] = {fields[1][0], fields[1][1], '\0'};
		char mm[3] = {fields[1][2], fields[1][3], '\0'};
		char ss[3] = {fields[1][4], fields[1][5], '\0'};
		out_data->hour		= (uint8_t)atoi(hh);
		out_data->minute 	= (uint8_t)atoi(mm);
		out_data->second	= (uint8_t)atoi(ss);
	}

	if(strlen(fields[2]) > 0)
	{
		double 	raw_lat 	= atof(fields[2]);
		int		deg_lat 	= (int)(raw_lat / 100);
		double	min_lat 	= raw_lat - (deg_lat * 100);
		double	lat_decimal	= deg_lat + (min_lat / 60.0);

		out_data->latitude_deg = (fields[3][0] == 'S') ? -lat_decimal : lat_decimal;
	}

	if(strlen(fields[4]) > 0)
	{
		double 	raw_lon 	= atof(fields[4]);
		int 	deg_lon 	= (int)(raw_lon / 100);
		double	min_lon 	= raw_lon - (deg_lon * 100);
		double	lon_decimal = deg_lon + (min_lon / 60.0);

		out_data->longitude_deg = (fields[5][0] == 'W') ? -lon_decimal : lon_decimal;
	}

	out_data->satellites_used = (uint8_t)atoi(fields[7]);
	out_data->hdop = (float)atof(fields[8]);
	out_data->altitude_m = (float)atof(fields[9]);

	return true;
}

bool gps_parser_parse_rmc(const char *line, gps_parsed_data_t *out_data)
{
	if(!gps_parser_verify_checksum(line))
	{
		return false;
	}

	char working_copy[128];
	strncpy(working_copy, line, sizeof(working_copy) - 1);
	working_copy[sizeof(working_copy) - 1] = '\0';

	char *fields[16];
	int field_count = nmea_split_fields(working_copy, fields, 16);

	if(field_count < 12)
	{
		return false;
	}

	out_data->fix_valid = (fields[2][0] == 'A');

	if(!out_data->fix_valid)
	{
		return true;
	}

	float speed_knots = (float)atof(fields[7]);
	out_data->speed_kmh = speed_knots * 1.852f;

	if(strlen(fields[9]) >= 6)
	{
		char dd[3] = {fields[9][0], fields[9][1], '\0'};
		char mo[3] = {fields[9][2], fields[9][3], '\0'};
		char yy[3] = {fields[9][4], fields[9][5], '\0'};
		out_data->day 	= (uint8_t)atoi(dd);
		out_data->month = (uint8_t)atoi(mo);
		out_data->year	= (uint8_t)atoi(yy);
	}

	return true;
}

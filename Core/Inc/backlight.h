/*
 * backlight.h
 *
 *  Created on: 26 Aug 2026
 *      Author: alexa
 */

#ifndef INC_BACKLIGHT_H_
#define INC_BACKLIGHT_H_

#include "main.h"

#define BACKLIGHT_PWM_MAX_VALUE			999U
#define BACKLIGHT_BOOT_PERCENT			60U
#define BACKLIGHT_EMA_ALPHA				0.1f
#define BACKLIGHT_MIN_CHANGE_PERCENT	3U

typedef struct{
	float 	lux;
	uint8_t	percent;
}backlight_lut_entry_t;

void Backlight_Init(void);
void Backlight_SetPercent(uint8_t percent);
void Backlight_UpdateFromLux(float lux);

uint8_t Backlight_LuxToPercent(float lux);

#endif /* INC_BACKLIGHT_H_ */

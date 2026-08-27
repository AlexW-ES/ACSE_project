/*
 * backlight.c
 *
 *  Created on: 26 Aug 2026
 *      Author: alexa
 */


#include "backlight.h"
#include "tim.h"

static const backlight_lut_entry_t backlight_lut[] = {
		{    0.0f, 15},
		{   10.0f, 25},
		{  100.0f, 35},
		{ 1000.0f, 70},
		{10000.0f, 90},
		{30000.0f,100}
};

#define BACKLIGHT_LUT_SIZE	(sizeof(backlight_lut) / sizeof(backlight_lut[0]))

static float 	ema_lux_filtered 		= -1.0f;
static uint8_t	last_applied_percent 	= BACKLIGHT_BOOT_PERCENT;

void Backlight_Init(void)
{
	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_3);
	Backlight_SetPercent(BACKLIGHT_BOOT_PERCENT);

	ema_lux_filtered = -1.0f;
	last_applied_percent = BACKLIGHT_BOOT_PERCENT;
}

void Backlight_SetPercent(uint8_t percent)
{
	if(percent > 100U)
	{
		percent = 100U;
	}

	uint32_t ccr_value = ((uint32_t)percent * BACKLIGHT_PWM_MAX_VALUE)/100U;
	__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_3, ccr_value);
}

uint8_t Backlight_LuxToPercent(float lux)
{
	if(lux <= backlight_lut[0].lux)
	{
		return backlight_lut[0].percent;
	}
	if(lux >= backlight_lut[BACKLIGHT_LUT_SIZE - 1].lux)
	{
		return backlight_lut[BACKLIGHT_LUT_SIZE - 1].percent;
	}

	for(uint32_t i = 1; i < BACKLIGHT_LUT_SIZE; i++)
	{
		if(lux <= backlight_lut[i].lux)
		{
			float	lux_low			= backlight_lut[i-1].lux;
			float	lux_high		= backlight_lut[i].lux;
			uint8_t	percent_low		= backlight_lut[i-1].percent;
			uint8_t percent_high	= backlight_lut[i].percent;

			float ratio 				= (lux - lux_low) / (lux_high - lux_low);
			float percent_interpolated 	= (float)percent_low + ratio * (float)(percent_high - percent_low);

			return (uint8_t)percent_interpolated;
		}
	}

	return BACKLIGHT_BOOT_PERCENT;
}

void Backlight_UpdateFromLux(float lux)
{
	if(ema_lux_filtered < 0.0f)
	{
		ema_lux_filtered = lux;
	}
	else
	{
		ema_lux_filtered = (BACKLIGHT_EMA_ALPHA * lux) + ((1.0f - BACKLIGHT_EMA_ALPHA) * ema_lux_filtered);
	}

	uint8_t target_percent = Backlight_LuxToPercent(ema_lux_filtered);

	int diff = (int)target_percent - (int)last_applied_percent;
	if(diff < 0)
	{
		diff = -diff;
	}

	if((uint32_t)diff >= BACKLIGHT_MIN_CHANGE_PERCENT)
	{
		Backlight_SetPercent(target_percent);
		last_applied_percent = target_percent;
	}
}

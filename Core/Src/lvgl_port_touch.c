/*
 * lvgl_port_touch.c
 *
 *  Created on: 19 Jul 2026
 *      Author: alexa
 */
#include "lvgl_port_touch.h"
#include "lvgl.h"
#include "i2c.h"
#include "stm32h7xx_hal.h"
#include "stdio.h"
#include "i2c2_bus_mutex.h"

#define ILI2130_I2C_ADDR	(0x41 << 1)

#define ILI2130_REG_TOUCH_STATUS	0x00
#define ILI2130_REG_TOUCH_DATA		0x01

static volatile uint8_t touch_irq_flag = 0;

static int16_t last_x = 0;
static int16_t last_y = 0;
static bool touch_active = false;

void lvgl_touch_irq_handler(void)
{
	touch_irq_flag = 1;
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	if(GPIO_Pin == GPIO_PIN_5)
	{
		printf("Touch : CTP_INT declencher\r\n");
		lvgl_touch_irq_handler();
	}
}

static void lvgl_touch_read_cb(lv_indev_t *indev, lv_indev_data_t *data)
{
	if(!touch_irq_flag)
	{
		data->point.x = last_x;
		data->point.y = last_y;
		data->state = touch_active ? LV_INDEV_STATE_PRESSED
									: LV_INDEV_STATE_RELEASED;
		return;
	}

	touch_irq_flag = 0;
	uint8_t raw[6] = {0};

	osStatus_t mutex_status = osMutexAcquire(i2c2_bus_mutex_handle, 100);

	if(mutex_status != osOK)
	{
		data->point.x = last_x;
		data->point.y = last_y;
		data->state = touch_active ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
	}

	HAL_StatusTypeDef status = HAL_I2C_Master_Receive(
			&hi2c2,
			ILI2130_I2C_ADDR,
			raw,
			sizeof(raw),
			50
			);

	/*printf("TOUCH: I2C status=%d raw=[%02X %02X %02X %02X %02X %02X]\r\n",
	           status, raw[0], raw[1], raw[2], raw[3], raw[4], raw[5]);*/
	osMutexRelease(i2c2_bus_mutex_handle);

	if(status != HAL_OK)
	{
		data->point.x = last_x;
		data->point.y = last_y;
		data->state = touch_active ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
		return;
	}

	touch_active = (raw[1] & 0x40) != 0;

	if (touch_active)
	{
		int16_t raw_x = (int16_t)(raw[2] | (raw[3] << 8));
		int16_t raw_y = (int16_t)(raw[4] | (raw[5] << 8));

		last_x = raw_y;
		last_y = raw_x;

		if (last_x < 0) last_x = 0;
		if (last_x > 319) last_x = 319;
		if (last_y < 0) last_y = 0;
		if (last_y > 479) last_y = 479;

#if TOUCH_MIRROR_X
		last_x = 319 - last_x;
#endif

		printf("TOUCH: X=%d Y=%d\r\n", last_x, last_y);
	}


	data->point.x = last_x;
	data->point.y = last_y;
	data->state = touch_active ? LV_INDEV_STATE_PRESSED
								: LV_INDEV_STATE_RELEASED;
}

void lvgl_touchscreen_init(void)
{
	lv_indev_t *indev = lv_indev_create();
	lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
	lv_indev_set_read_cb(indev, lvgl_touch_read_cb);
}

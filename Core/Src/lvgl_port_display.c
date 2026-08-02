/*
 * lvgl_port_display.c
 *
 *  Created on: 16 Jul 2026
 *      Author: alexa
 */
#include "lvgl_port_display.h"
#include "ili9488.h"
#include "lvgl.h"
#include "stdio.h"
#include "string.h"
#include "cmsis_os.h"

static lv_color_t lvgl_buf[320*40] __attribute__((section(".sram1_data")));

static lv_display_t *disp;

static uint32_t flush_counter = 0;

static void disp_flush(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map)
{
	uint32_t w = (area->x2 - area->x1 + 1);
	uint32_t h = (area->y2 - area->y1 + 1);
	uint32_t pixel_count = w * h;

	uint16_t first_pixel = ((uint16_t*)px_map)[0];
	printf("[FLUSH #%lu @%lums] y1=%d y2=%d firstpx=0x%02X%02X\r\n",
	           (unsigned long)flush_counter++, (unsigned long)HAL_GetTick(),
	           area->y1, area->y2, px_map[0], px_map[1]);

	ILI9488_SetWindow(area->x1, area->y1, area->x2, area->y2);

	ILI9488_WritePixels((const uint16_t *)px_map, pixel_count);

	lv_display_flush_ready(disp);
}

void lvgl_display_init(void)
{
	memset(lvgl_buf, 0x00, sizeof(lvgl_buf));
	disp = lv_display_create(320, 480);

	lv_display_set_buffers(disp, lvgl_buf, NULL,
							sizeof(lvgl_buf),
							LV_DISPLAY_RENDER_MODE_PARTIAL);

	lv_display_set_flush_cb(disp, disp_flush);
}

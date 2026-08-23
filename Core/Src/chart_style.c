/*
 * chart_style.c
 *
 *  Created on: 23 Aug 2026
 *      Author: alexa
 */

#include "UI/ui.h"
#include "chart_style.h"

static lv_obj_t *chart_by_ai_index(uint8_t ai_screen_index)
{
	switch(ai_screen_index){
	case 0 :
		return ui_FCeffortAI;
	case 1 :
		return ui_SpeedPenteAI;
	case 2 :
		return ui_AltitudeDenivAI;
	case 3 :
		return ui_PowerChartAI;
	default :
		return NULL;
	}
}

void chart_style_hide_points(uint8_t ai_screen_index)
{
	lv_obj_t *chart = chart_by_ai_index(ai_screen_index);
	if(chart == NULL)
	{
		return;
	}
	lv_obj_set_style_size(chart, 0, 0, LV_PART_INDICATOR);
}

#define CHART_AREA_FILL_OPA		LV_OPA_20

static void chart_draw_post_area_fill_cb(lv_event_t *e)
{
	lv_obj_t 			*chart 	= lv_event_get_target_obj(e);
	lv_layer_t 			*layer 	= lv_event_get_layer(e);
	lv_chart_series_t 	*ser 	= lv_chart_get_series_next(chart, NULL);

	uint32_t point_cnt = lv_chart_get_point_count(chart);

	lv_area_t chart_coords;
	lv_obj_get_coords(chart, &chart_coords);
	int32_t base_y = chart_coords.y2 - lv_obj_get_style_pad_bottom(chart, LV_PART_MAIN);

	while(ser != NULL)
	{
		for(uint32_t i = 0; i < point_cnt - 1; i++)
		{
			lv_point_t p1, p2;
			lv_chart_get_point_pos_by_id(chart, ser, i, &p1);
			lv_chart_get_point_pos_by_id(chart, ser, i+1, &p2);

			int32_t x1 = chart_coords.x1 + p1.x;
			int32_t y1 = chart_coords.y1 + p1.y;
			int32_t x2 = chart_coords.x1 + p2.x;
			int32_t y2 = chart_coords.y1 + p2.y;

			if(p1.y == LV_COORD_MIN || p2.y == LV_COORD_MIN)
			{
				continue;
			}

			lv_draw_triangle_dsc_t tri_a;
			lv_draw_triangle_dsc_init(&tri_a);
			tri_a.p[0].x = x1; tri_a.p[0].y = y1;
			tri_a.p[1].x = x2; tri_a.p[1].y = y2;
			tri_a.p[2].x = x1; tri_a.p[2].y = base_y;

			tri_a.color = lv_chart_get_series_color(chart, ser);
			tri_a.opa = CHART_AREA_FILL_OPA;
			lv_draw_triangle(layer, &tri_a);

			lv_draw_triangle_dsc_t tri_b;
			lv_draw_triangle_dsc_init(&tri_b);
			tri_b.p[0].x = x2; tri_b.p[0].y = y2;
			tri_b.p[1].x = x2; tri_b.p[1].y = base_y;
			tri_b.p[2].x = x1; tri_b.p[2].y = base_y;
			tri_b.color = lv_chart_get_series_color(chart, ser);
			tri_b.opa = CHART_AREA_FILL_OPA;
			lv_draw_triangle(layer, &tri_b);
		}

		ser = lv_chart_get_series_next(chart, ser);
	}
}

void chart_style_enable_area_fill(uint8_t ai_screen_index)
{
	lv_obj_t *chart = chart_by_ai_index(ai_screen_index);
	if(chart == NULL)
	{
		return;
	}

	lv_obj_add_event_cb(chart, chart_draw_post_area_fill_cb, LV_EVENT_DRAW_POST, NULL);
}

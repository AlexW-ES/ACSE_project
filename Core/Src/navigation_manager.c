/*
 * navigation_manager.c
 *
 *  Created on: 28 Jul 2026
 *      Author: alexa
 */


#include "UI/ui.h"

#include "navigation_manager.h"
#include "lvgl_port_touch.h"
#include "sys_connect_ui.h"
#include "chart_style.h"
#include "stdio.h"

typedef void (*screen_init_fn_t)(void);

typedef enum {
	NAV_CONTEXT_MAIN,
	NAV_CONTEXT_OVERLAY_AI,
	NAV_CONTEXT_OVERLAY_SYSTEM
}nav_context_t;

static screen_init_fn_t screen_inits_main[6] = {
	    ui_UIScreen1_screen_init,
	    ui_UIScreen2_screen_init,
	    ui_UIScreen3_screen_init,
	    ui_UIScreen4_screen_init,
	    ui_UIScreen5_screen_init,
	    ui_UIScreen6_screen_init
};
static screen_init_fn_t screen_inits_ai[4] = {
	    ui_ScreenAI1_screen_init,
	    ui_ScreenAI2_screen_init,
	    ui_ScreenAI3_screen_init,
	    ui_ScreenAI4_screen_init
};
static screen_init_fn_t screen_inits_sys[2] = {
	    ui_ScreenSYS1_screen_init,
	    ui_ScreenSYS2_screen_init
};

static lv_obj_t **screen_objects[6] = {
		&ui_UIScreen1,
		&ui_UIScreen2,
		&ui_UIScreen3,
		&ui_UIScreen4,
		&ui_UIScreen5,
		&ui_UIScreen6
};
static lv_obj_t **screen_objects_ai[4] = {
	&ui_ScreenAI1,
	&ui_ScreenAI2,
	&ui_ScreenAI3,
	&ui_ScreenAI4
};
static lv_obj_t **screen_objects_sys[2] = {
	&ui_ScreenSYS1,
	&ui_ScreenSYS2
};

static bool screen_created_main[6] 	= {true, false, false, false, false, false};
static bool screen_created_ai[4] 	= {false, false, false, false};
static bool screen_created_sys[2]	= {false, false};

static nav_context_t current_context = NAV_CONTEXT_MAIN;
static uint8_t current_page_index = 0;
static uint8_t current_ai_index = 0;
static uint8_t current_sys_index = 0;

static uint8_t saved_main_page_index = 0;

static void navigation_gesture_cb(lv_event_t *e);
static void navigate_to_page(int8_t requested_index, lv_screen_load_anim_t anim);
static void enter_overlay_ai(void);
static void enter_overlay_system(void);
static void exit_overlay_to_main(void);
static void attach_gesture(lv_obj_t *screen);
static void detach_gesture(lv_obj_t *screen);
static void ensure_screen_created_main(uint8_t index);
static void ensure_screen_created_ai(uint8_t index);
static void ensure_screen_created_sys(uint8_t index);
static void disable_scroll_on_ai_screen(uint8_t index);

static void ensure_screen_created_main(uint8_t index)
{
	if(screen_created_main[index])
	{
		return;
	}

	screen_inits_main[index]();
	screen_created_main[index] = true;
}
static void ensure_screen_created_ai(uint8_t index)
{
	if(screen_created_ai[index])
	{
		return;
	}

	screen_inits_ai[index]();
	screen_created_ai[index] = true;

	disable_scroll_on_ai_screen(index);

	chart_style_hide_points(index);
	chart_style_enable_area_fill(index);
}
static void ensure_screen_created_sys(uint8_t index)
{
	if(screen_created_sys[index])
	{
		return;
	}
	screen_inits_sys[index]();
	screen_created_sys[index] = true;
	sys_connect_ui_on_created(index);
}

static void disable_scroll_on_ai_screen(uint8_t index)
{
	lv_obj_remove_flag(*screen_objects_ai[index], LV_OBJ_FLAG_SCROLLABLE);
}

void navigation_manager_init(void)
{
	current_page_index = 0;
	current_context = NAV_CONTEXT_MAIN;

	ensure_screen_created_main(current_page_index);

	lv_screen_load(*screen_objects[current_page_index]);
	attach_gesture(*screen_objects[current_page_index]);
}

static void attach_gesture(lv_obj_t *screen)
{
	lv_obj_add_event_cb(screen, navigation_gesture_cb, LV_EVENT_GESTURE, NULL);
}
static void detach_gesture(lv_obj_t *screen)
{
	lv_obj_remove_event_cb(screen, navigation_gesture_cb);
}

static lv_dir_t nav_normalize_dir(lv_dir_t d)
{
#if TOUCH_MIRROR_X
	if(d == LV_DIR_LEFT)
		return LV_DIR_RIGHT;
	if(d == LV_DIR_RIGHT)
		return LV_DIR_LEFT;
#endif
}

static void navigation_gesture_cb(lv_event_t *e)
{
	lv_dir_t dir = nav_normalize_dir(lv_indev_get_gesture_dir(lv_indev_active()));

	if(current_context == NAV_CONTEXT_MAIN)
	{
		if(dir == LV_DIR_LEFT)
		{
			navigate_to_page(current_page_index - 1, LV_SCREEN_LOAD_ANIM_MOVE_LEFT);
		}
		else if(dir == LV_DIR_RIGHT)
		{
			navigate_to_page(current_page_index + 1, LV_SCREEN_LOAD_ANIM_MOVE_RIGHT);
		}
		else if (dir == LV_DIR_TOP)
		{
			enter_overlay_ai();
		}
		else if (dir == LV_DIR_BOTTOM)
		{
			enter_overlay_system();
		}
	}

	else if(current_context == NAV_CONTEXT_OVERLAY_AI)
	{
		if(dir == LV_DIR_RIGHT && current_ai_index < 3)
		{
			detach_gesture(*screen_objects_ai[current_ai_index]);
			current_ai_index++;

			ensure_screen_created_ai(current_ai_index);

			lv_screen_load_anim(*screen_objects_ai[current_ai_index],
								LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 200, 0, false);
			attach_gesture(*screen_objects_ai[current_ai_index]);
		}
		else if(dir == LV_DIR_LEFT && current_ai_index > 0)
		{
			detach_gesture(*screen_objects_ai[current_ai_index]);
			current_ai_index--;

			ensure_screen_created_ai(current_ai_index);
			lv_screen_load_anim(*screen_objects_ai[current_ai_index],
								LV_SCREEN_LOAD_ANIM_MOVE_RIGHT, 200, 0, false);
			attach_gesture(*screen_objects_ai[current_ai_index]);
		}
		else if(dir == LV_DIR_BOTTOM)
		{
			exit_overlay_to_main();
		}
	}

	else if(current_context == NAV_CONTEXT_OVERLAY_SYSTEM)
	{
		if(dir == LV_DIR_TOP)
		{
			exit_overlay_to_main();
		}
		else if(dir == LV_DIR_RIGHT && current_sys_index == 1)
		{
			navigation_manager_goto_sys1();
		}
	}
}

static void navigate_to_page(int8_t requested_index, lv_screen_load_anim_t anim)
{
	if(requested_index < 0)
	{
		requested_index = 5;
	}
	else if(requested_index > 5)
	{
		requested_index = 0;
	}

	ensure_screen_created_main((uint8_t)requested_index);

	detach_gesture(*screen_objects[current_page_index]);
	current_page_index = (uint8_t)requested_index;

	lv_screen_load_anim(*screen_objects[current_page_index],
						anim,
						200,
						0,
						false);
	attach_gesture(*screen_objects[current_page_index]);
}

static void enter_overlay_ai(void)
{
	saved_main_page_index = current_page_index;

	detach_gesture(*screen_objects[current_page_index]);

	current_ai_index = 0;
	current_context = NAV_CONTEXT_OVERLAY_AI;

	ensure_screen_created_ai(current_ai_index);

	lv_screen_load_anim(*screen_objects_ai[current_ai_index],
						LV_SCREEN_LOAD_ANIM_MOVE_TOP, 200, 0, false);
	//lv_obj_remove_flag(*screen_objects_ai[current_ai_index], LV_OBJ_FLAG_SCROLLABLE);
	attach_gesture(*screen_objects_ai[current_ai_index]);
}
static void enter_overlay_system(void)
{
	saved_main_page_index = current_page_index;
	detach_gesture(*screen_objects[current_page_index]);

	current_sys_index = 0;
	current_context = NAV_CONTEXT_OVERLAY_SYSTEM;

	ensure_screen_created_sys(current_sys_index);

	lv_screen_load_anim(*screen_objects_sys[current_sys_index],
						LV_SCREEN_LOAD_ANIM_MOVE_BOTTOM,200, 0, false);
	attach_gesture(*screen_objects_sys[current_sys_index]);
}
static void exit_overlay_to_main(void)
{
	lv_screen_load_anim_t anim;

	if(current_context == NAV_CONTEXT_OVERLAY_AI)
	{
		detach_gesture(*screen_objects_ai[current_ai_index]);
		anim = LV_SCREEN_LOAD_ANIM_MOVE_BOTTOM;
	}
	else if(current_context == NAV_CONTEXT_OVERLAY_SYSTEM)
	{
		detach_gesture(*screen_objects_sys[current_sys_index]);
		anim = LV_SCREEN_LOAD_ANIM_MOVE_TOP;
	}

	current_context = NAV_CONTEXT_MAIN;
	current_page_index = saved_main_page_index;

	lv_screen_load_anim(*screen_objects[current_page_index], anim, 200, 0, false);
	attach_gesture(*screen_objects[current_page_index]);
}

void navigation_manager_goto_sys2(void)
{
	if(current_context != NAV_CONTEXT_OVERLAY_SYSTEM || current_sys_index != 0)
	{
		return;
	}
	detach_gesture(*screen_objects_sys[0]);
	current_sys_index = 1;
	ensure_screen_created_sys(current_sys_index);
	lv_screen_load_anim(*screen_objects_sys[current_sys_index], LV_SCREEN_LOAD_ANIM_FADE_IN, 200, 0, false);
	attach_gesture(*screen_objects_sys[current_sys_index]);
}

void navigation_manager_goto_sys1(void)
{
	if(current_context != NAV_CONTEXT_OVERLAY_SYSTEM || current_sys_index != 1)
	{
		return;
	}
	detach_gesture(*screen_objects_sys[1]);
	current_sys_index = 0;
	ensure_screen_created_sys(current_sys_index);
	lv_screen_load_anim(*screen_objects_sys[current_sys_index], LV_SCREEN_LOAD_ANIM_MOVE_RIGHT, 200, 0, false);
	attach_gesture(*screen_objects_sys[current_sys_index]);
}

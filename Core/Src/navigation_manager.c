/*
 * navigation_manager.c
 *
 *  Created on: 28 Jul 2026
 *      Author: alexa
 */


#include "MainScreen/ui.h"
#include "OverlayAIScreen/ui.h"
#include "OverlaySYSScreen/ui.h"

#include "navigation_manager.h"
#include "stdio.h"

typedef void (*screen_init_fn_t)(void);

typedef enum {
	NAV_CONTEXT_MAIN,
	NAV_CONTEXT_OVERLAY_AI,
	NAV_CONTEXT_OVERLAY_SYSTEM
}nav_context_t;

static screen_init_fn_t screen_inits[6] = {
		ui_UIScreen1_screen_init,
		ui_UIScreen2_screen_init,
		ui_UIScreen3_screen_init,
		ui_UIScreen4_screen_init,
		ui_UIScreen5_screen_init,
		ui_UIScreen6_screen_init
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
static lv_obj_t **screen_objects_sys[4] = {
	&ui_ScreenSYS1,
	&ui_ScreenSYS2
};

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

void navigation_manager_init(void)
{
	current_page_index = 0;
	current_context = NAV_CONTEXT_MAIN;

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

static void navigation_gesture_cb(lv_event_t *e)
{
	lv_dir_t dir = lv_indev_get_gesture_dir(lv_indev_active());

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
		if(dir == LV_DIR_LEFT && current_ai_index < 3)
		{
			detach_gesture(*screen_objects_ai[current_ai_index]);
			current_ai_index++;
			lv_screen_load_anim(*screen_objects_ai[current_ai_index],
								LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 200, 0, false);
			attach_gesture(*screen_objects_ai[current_ai_index]);
		}
		else if(dir == LV_DIR_RIGHT && current_ai_index > 0)
		{
			detach_gesture(*screen_objects_ai[current_ai_index]);
			current_ai_index--;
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

	detach_gesture(*screen_objects[current_page_index]);
	current_page_index = (uint8_t)requested_index;

	lv_screen_load_anim(*screen_objects[current_page_index],
						LV_SCREEN_LOAD_ANIM_MOVE_LEFT,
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

	lv_screen_load_anim(*screen_objects_ai[current_ai_index],
						LV_SCREEN_LOAD_ANIM_MOVE_TOP, 200, 0, false);
	attach_gesture(*screen_objects_ai[current_ai_index]);
}
static void enter_overlay_system(void)
{
	saved_main_page_index = current_page_index;
	detach_gesture(*screen_objects[current_page_index]);

	current_sys_index = 0;
	current_context = NAV_CONTEXT_OVERLAY_SYSTEM;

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

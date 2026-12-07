/*
 * sys_connect_ui.c
 *
 *  Created on: 26 Nov 2026
 *      Author: alexa
 */


#include "sys_connect_ui.h"
#include "UI/ui.h"
#include "navigation_manager.h"
#include "uart_protocol.h"
#include <stdio.h>

typedef enum{
	ROW_PHONE 	= 0,
	ROW_HR		= 1,
	ROW_CAD		= 2,
	ROW_COUNT	= 3
}sys_row_t;

typedef enum{
	TXT_NONE = 0,
	TXT_CONNECTED,
	TXT_CONNECTING,
	TXT_SEARCHING,
	TXT_DISCONNECTED,
	TXT_NOT_PAIRED,
	TXT_NO_LINK
}state_txt_t;

#define COLOR_CONNECTED	 	0x32F80B
#define COLOR_BUSY			0xF5A623
#define COLOR_IDLE			0x4A4B4A

#define TAP_GUARD_MS	500U

static state_txt_t	s_last_state[ROW_COUNT];
static uint8_t		s_last_name[ROW_COUNT];
static uint32_t		s_last_tap_ms = 0;

static lv_obj_t *row_card(sys_row_t r)
{
	lv_obj_t *t[ROW_COUNT] = { ui_BluetoothConnect1, ui_BluetoothConnect2, ui_BluetoothConnect3 };

	return t[r];
}
static lv_obj_t *row_name(sys_row_t r)
{
	lv_obj_t *t[ROW_COUNT] = { ui_ConnectedDevice3, ui_ConnectedDevice2, ui_ConnectedDevice1 };

	return t[r];
}
static lv_obj_t *row_state(sys_row_t r)
{
	lv_obj_t *t[ROW_COUNT] = { ui_ConnectionState1, ui_ConnectionState2, ui_ConnectionState3 };
	return t[r];
}

static bool tap_allowed(void)
{
	uint32_t now = osKernelGetTickCount();
	if((uint32_t)(now - s_last_tap_ms) < TAP_GUARD_MS)
	{
		return false;
	}
	s_last_tap_ms = now;

	return true;
}

static void on_card_clicked(lv_event_t *e)
{
	sys_row_t row = (sys_row_t)(uintptr_t)lv_event_get_user_data(e);
	printf("[ui] CLICKED carte SYS1 sur ligne = %d\r\n", (int)row);

	if(row == ROW_PHONE || !tap_allowed())
	{
		return;
	}

	comm_ble_data_t d;
	if(!comm_get_ble_data(&d))
	{
		printf("[ui] ESP32 injoignable : commande ignorée\r\n");
		return;
	}

	uint8_t type	= (row == ROW_HR) ? BLE_SCAN_TYPE_HR : BLE_SCAN_TYPE_CADENCE;
	uint8_t state	= (row == ROW_HR) ? d.hr_state : d.cadence_state;
	bool	bonded 	= (row == ROW_HR) ? d.hr_bonded : d.cadence_bonded;

	if(state == LINK_STATE_CONNECTED)
	{
		return;
	}
	if(state == LINK_STATE_SCANNING || state == LINK_STATE_CONNECTING)
	{
		(void)comm_request_ble_cmd(type, BLE_CMD_CANCEL);
		return;
	}

	(void)comm_request_ble_cmd(type, bonded ? BLE_CMD_RECONNECT : BLE_CMD_PAIR);
}

static void on_plus_pressed_dgb(lv_event_t *e)
{
	(void)e;
	printf("[ui] PRESSED sur +\r\n");
}

static void on_plus_clicked(lv_event_t *e)
{
	(void)e;
	printf("[ui] CLICKED sur + \r\n");
	if(tap_allowed())
	{
		navigation_manager_goto_sys2();
	}
}

static void on_pair_clicked(lv_event_t *e)
{
	uint8_t type = (uint8_t)(uintptr_t)lv_event_get_user_data(e);
	printf("[ui] CLICKED carte SYS2 type = %u\r\n", (unsigned)type);
	if(!tap_allowed())
	{
		return;
	}
	comm_ble_data_t d;
	if(!comm_get_ble_data(&d))
	{
		printf("[ui] ESP32 injoignable : couplage impossible\r\n");
		return;
	}
	(void)comm_request_ble_cmd(type, BLE_CMD_PAIR);
	navigation_manager_goto_sys1();
}

static void make_card_clickable(lv_obj_t *card, lv_obj_t *over_label)
{
	lv_obj_add_flag(card, LV_OBJ_FLAG_CLICKABLE);
	lv_obj_set_style_bg_color(card, lv_color_hex(0x3E3F52), LV_PART_MAIN | LV_STATE_PRESSED);

	if(over_label != NULL)
	{
		lv_obj_remove_flag(over_label, LV_OBJ_FLAG_CLICKABLE);
	}
}

static void attach_sys1(void)
{
	for(int r = 0; r < ROW_COUNT; r++)
	{
		make_card_clickable(row_card((sys_row_t)r), row_name((sys_row_t)r));
		lv_obj_remove_flag(row_state((sys_row_t)r), LV_OBJ_FLAG_CLICKABLE);
		lv_obj_add_event_cb(row_card((sys_row_t)r), on_card_clicked, LV_EVENT_CLICKED, (void *)(uintptr_t)r);
		s_last_state[r] = TXT_NONE;
		s_last_name[r] = 0;
	}

	lv_obj_remove_flag(ui_ConnectionType1, LV_OBJ_FLAG_CLICKABLE);
	lv_obj_remove_flag(ui_ConnectionType2, LV_OBJ_FLAG_CLICKABLE);
	lv_obj_remove_flag(ui_ConnectionType3, LV_OBJ_FLAG_CLICKABLE);

	lv_obj_add_flag(ui_caseplusSYSConnection, LV_OBJ_FLAG_CLICKABLE);
	lv_obj_set_style_bg_color(ui_caseplusSYSConnection, lv_color_hex(0x3E3F52), LV_PART_MAIN | LV_STATE_PRESSED);
	lv_obj_remove_flag(ui_LabelajoutconnectionSys, LV_OBJ_FLAG_CLICKABLE);
	lv_obj_add_event_cb(ui_caseplusSYSConnection, on_plus_clicked, LV_EVENT_CLICKED, NULL);
	lv_obj_add_event_cb(ui_caseplusSYSConnection, on_plus_pressed_dgb, LV_EVENT_PRESSED, NULL);
}

static void attach_sys2(void)
{
	make_card_clickable(ui_BluetoothConnectCadence, ui_Cadencerecherche);
	make_card_clickable(ui_BluetoothConnectFC, ui_FCrecherche);
	lv_obj_add_event_cb(ui_BluetoothConnectCadence, on_pair_clicked, LV_EVENT_CLICKED, (void *)(uintptr_t)BLE_SCAN_TYPE_CADENCE);
	lv_obj_add_event_cb(ui_BluetoothConnectFC, on_pair_clicked, LV_EVENT_CLICKED, (void *)(uintptr_t)BLE_SCAN_TYPE_HR);
}

void sys_connect_ui_on_created(uint8_t sys_index)
{
	printf("[ui] sys_connect_ui_on_created(%u)\r\n", (unsigned)sys_index);
	if(sys_index == 0)
	{
		attach_sys1();
	}
	else
	{
		attach_sys2();
	}
}

static void apply_state(sys_row_t r, state_txt_t txt)
{
	if(s_last_state[r] == txt)
	{
		return;
	}
	s_last_state[r] = txt;

	const char *text;
	uint32_t color;
	switch(txt)
	{
		case TXT_CONNECTED:
			text = "Connected";
			color = COLOR_CONNECTED;
			break;
		case TXT_CONNECTING:
			text = "Connecting...";
			color = COLOR_BUSY;
			break;
		case TXT_SEARCHING:
			text = "Searching...";
			color = COLOR_BUSY;
			break;
		case TXT_NOT_PAIRED:
			text = "Not paired";
			color = COLOR_IDLE;
			break;
		case TXT_NO_LINK:
			text = "No link";
			color = COLOR_IDLE;
			break;
		default:
			text = "Disconnected";
			color = COLOR_IDLE;
			break;
	}
	lv_label_set_text(row_state(r), text);
	lv_obj_set_style_text_color(row_state(r), lv_color_hex(color), LV_PART_MAIN | LV_STATE_DEFAULT);
}

static void apply_name(sys_row_t r, uint8_t id)
{
	if(s_last_name[r] == id)
	{
		return;
	}
	s_last_name[r] = id;

	const char *text;
	if(r == ROW_PHONE)
	{
		text = "Telephone";
	}
	else if(r == ROW_HR)
	{
		text = (id == 1) ? "Ceinture FC" : "Aucune ceinture";
	}
	else
	{
		text = (id == 1) ? "Capteur RPM" : "Aucun capteur";
	}
	lv_label_set_text(row_name(r), text);
}

static state_txt_t sensor_text(uint8_t state, bool bonded)
{
	switch(state)
	{
		case LINK_STATE_CONNECTED:
			return TXT_CONNECTED;
		case LINK_STATE_CONNECTING:
			return TXT_CONNECTING;
		case LINK_STATE_SCANNING:
			return TXT_SEARCHING;
		default:
			return bonded ? TXT_DISCONNECTED : TXT_NOT_PAIRED;
	}
}

void sys_connect_ui_update(const comm_ble_data_t *d)
{
	if(ui_ScreenSYS1 == NULL || ui_ConnectionState3 == NULL || ui_ConnectedDevice1 == NULL)
	{
		return;
	}
	if(lv_screen_active() != ui_ScreenSYS1)
	{
		return;
	}

	if(!d->valid)
	{
		for(int r = 0; r < ROW_COUNT; r++)
		{
			apply_state((sys_row_t)r, TXT_NO_LINK);
		}
		return;
	}

	apply_state(ROW_PHONE, d->phone_connected ? TXT_CONNECTED : TXT_DISCONNECTED);
	apply_state(ROW_HR, sensor_text(d->hr_state, d->hr_bonded));
	apply_state(ROW_CAD, sensor_text(d->cadence_state, d->cadence_bonded));

	apply_name(ROW_PHONE, 1);
	apply_name(ROW_HR, d->hr_bonded ? 1 : 2);
	apply_name(ROW_CAD, d->cadence_bonded ? 1 : 2);
}

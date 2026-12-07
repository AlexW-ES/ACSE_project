/*
 * sys_connect_ui.h
 *
 *  Created on: 26 Nov 2026
 *      Author: alexa
 */

#ifndef INC_SYS_CONNECT_UI_H_
#define INC_SYS_CONNECT_UI_H_

#include <stdint.h>

#include "comm_uart.h"

void sys_connect_ui_on_created(uint8_t sys_index);
void sys_connect_ui_update(const comm_ble_data_t *d);

#endif /* INC_SYS_CONNECT_UI_H_ */

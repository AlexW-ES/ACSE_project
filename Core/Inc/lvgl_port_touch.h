/*
 * lvgl_port_touch.h
 *
 *  Created on: 16 Jul 2026
 *      Author: alexa
 */

#ifndef INC_LVGL_PORT_TOUCH_H_
#define INC_LVGL_PORT_TOUCH_H_

#define TOUCH_MIRROR_X 1

void	lvgl_touchscreen_init(void);

void	lvgl_touch_irq_handler(void);

#endif /* INC_LVGL_PORT_TOUCH_H_ */

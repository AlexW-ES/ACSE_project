/*
 * gps_uart.h
 *
 *  Created on: 30 Aug 2026
 *      Author: alexa
 */

#ifndef INC_GPS_UART_H_
#define INC_GPS_UART_H_

#include "main.h"
#include "cmsis_os2.h"

#include <stdint.h>
#include <stdbool.h>

#define GPS_UART_BUFFER_SIZE	1024U

const uint8_t* gps_uart_get_ready_buffer(uint16_t *out_length);

void gps_uart_init(osThreadId_t gps_task_handle);
bool gps_uart_pop_byte(uint8_t *out);

void gps_uart_rx_event(UART_HandleTypeDef *huart, uint16_t size);
void gps_uart_error(UART_HandleTypeDef *huart);


#endif /* INC_GPS_UART_H_ */

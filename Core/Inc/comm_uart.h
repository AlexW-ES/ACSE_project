/*
 * comm_uart.h
 *
 *  Created on: 19 Nov 2026
 *      Author: alexa
 */

#ifndef INC_COMM_UART_H_
#define INC_COMM_UART_H_

#include <stdint.h>
#include <stdbool.h>
#include "main.h"
#include "cmsis_os2.h"

#define COMM_DMA_BUF_SIZE	256U
#define COMM_BLE_STALE_MS	3000U
#define COMM_TX_PERIOD_MS	1000U
#define COMM_LOG_PERIOD_MS	1000U
#define COMM_AVG_PERIOD_MS	1000U

#define COMM_CADENCE_AVG_INCLUDE_ZEROS	0
#define COMM_CMD_QUEUE_LEN				4U

typedef struct{
	uint8_t		hr_bpm;
	uint8_t		hr_quality;
	uint16_t	rr_interval_ms;
	uint8_t		cadence_rpm;
	uint8_t		cadence_quality;
	bool		valid;
	uint8_t		hr_avg_bpm;
	bool		hr_avg_valid;
	uint8_t		cadence_avg_rpm;
	bool		cadence_avg_valid;
	uint8_t		hr_state;
	uint8_t		cadence_state;
	bool		hr_bonded;
	bool		cadence_bonded;
	bool		phone_connected;
}comm_ble_data_t;

void comm_task_func(void *argument);

bool comm_get_ble_data(comm_ble_data_t *out);

void comm_stats_reset(void);

bool comm_request_ble_cmd(uint8_t scan_type, uint8_t action);

void comm_uart_rx_event(UART_HandleTypeDef *huart, uint16_t size);
void comm_uart_error(UART_HandleTypeDef *huart);

#endif /* INC_COMM_UART_H_ */

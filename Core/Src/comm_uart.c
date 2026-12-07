/*
 * comm_uart.c
 *
 *  Created on: 19 Nov 2026
 *      Author: alexa
 */


#include "comm_uart.h"
#include "comm_avg.h"
#include "gps_uart.h"
#include "usart.h"
#include "uart_protocol.h"
#include "uart_frame_codec.h"
#include "sensor_shared_data.h"
#include "session_stats.h"
#include <string.h>
#include <stdio.h>

extern sensor_shared_data_t	sensor_data;
extern osMutexId_t			sensor_data_mutexHandle;
extern session_stats_t 		session_stats;
extern osMutexId_t			session_stats_mutexHandle;

static uint8_t 				s_dma_buf[COMM_DMA_BUF_SIZE] __attribute__((aligned(32)));
static volatile uint16_t 	s_head;
static uint16_t				s_tail;
static osThreadId_t			s_task = NULL;

static void comm_start_rx(void)
{
	__HAL_UART_CLEAR_OREFLAG(&huart2);
	__HAL_UART_CLEAR_FEFLAG(&huart2);
	__HAL_UART_CLEAR_NEFLAG(&huart2);
	__HAL_UART_FLUSH_DRREGISTER(&huart2);

	HAL_UARTEx_ReceiveToIdle_DMA(&huart2, s_dma_buf, COMM_DMA_BUF_SIZE);
}

static bool comm_pop_byte(uint8_t *out)
{
	uint16_t head = s_head;
	if(s_tail == head)
	{
		return false;
	}
	*out = s_dma_buf[s_tail];
	s_tail++;
	if(s_tail >= COMM_DMA_BUF_SIZE)
	{
		s_tail = 0;
	}
	return true;
}

void comm_uart_rx_event(UART_HandleTypeDef *huart, uint16_t size)
{
	if(huart->Instance != USART2)
	{
		return;
	}
	if((SCB->CCR & SCB_CCR_DC_Msk) != 0U)
	{
		SCB_InvalidateDCache_by_Addr((uint32_t *)s_dma_buf, COMM_DMA_BUF_SIZE);
	}
	s_head = (size >= COMM_DMA_BUF_SIZE) ? 0U : size;

	if(s_task != NULL)
	{
		osThreadFlagsSet(s_task, 0x01);
	}
}

void comm_uart_error(UART_HandleTypeDef *huart)
{
	if(huart->Instance != USART2)
	{
		return;
	}
	s_head = 0;
	s_tail = 0;
	comm_start_rx();
}

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t size)
{
	gps_uart_rx_event(huart, size);
	comm_uart_rx_event(huart, size);
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
	gps_uart_error(huart);
	comm_uart_error(huart);
}

static osMutexId_t			s_ble_mutex = NULL;
static ble_sensor_data_t	s_ble;
static uint32_t				s_ble_rx_ms	= 0;
static bool					s_ble_have	= false;
static comm_avg_t			s_hr_avg;
static comm_avg_t			s_cad_avg;
static osMessageQueueId_t	s_cmd_queue	= NULL;

bool comm_get_ble_data(comm_ble_data_t *out)
{
	memset(out, 0, sizeof(*out));
	if(s_ble_mutex == NULL)
	{
		return false;
	}
	if(osMutexAcquire(s_ble_mutex, 10U) != osOK)
	{
		return false;
	}
	ble_sensor_data_t copy = s_ble;
	uint32_t rx_ms = s_ble_rx_ms;
	bool have = s_ble_have;

	out->hr_avg_valid = comm_avg_get(&s_hr_avg, &out->hr_avg_bpm);
	out->cadence_avg_valid = comm_avg_get(&s_cad_avg, &out->cadence_avg_rpm);
	osMutexRelease(s_ble_mutex);

	uint32_t now = osKernelGetTickCount();
	if(have && (uint32_t)(now - rx_ms) <= COMM_BLE_STALE_MS)
	{
		out->hr_bpm				= copy.hr_bpm;
		out->hr_quality			= copy.hr_quality;
		out->rr_interval_ms		= copy.rr_interval_ms;
		out->cadence_rpm		= copy.cadence_rpm;
		out->cadence_quality	= copy.cadence_quality;
		out->hr_state			= link_status_hr_state(copy.link_status);
		out->cadence_state		= link_status_cad_state(copy.link_status);
		out->hr_bonded			= link_status_hr_bonded(copy.link_status);
		out->cadence_bonded		= link_status_cad_bonded(copy.link_status);
		out->phone_connected	= link_status_phone(copy.link_status);
		out->valid				= true;
	}
	return out->valid;
}

static void comm_sample_averages(uint32_t now)
{
	osMutexAcquire(s_ble_mutex, osWaitForever);

	bool fresh = s_ble_have && ((uint32_t)(now - s_ble_rx_ms) <= COMM_BLE_STALE_MS);
	if(fresh)
	{
		if(s_ble.hr_quality == 2U && s_ble.hr_bpm > 0U)
		{
			comm_avg_add(&s_hr_avg, s_ble.hr_bpm);
		}
		if(s_ble.cadence_quality == 2U && (COMM_CADENCE_AVG_INCLUDE_ZEROS || s_ble.cadence_rpm > 0U))
		{
			comm_avg_add(&s_cad_avg, s_ble.cadence_rpm);
		}
	}

	osMutexRelease(s_ble_mutex);
}

void comm_stats_reset(void)
{
	if(s_ble_mutex == NULL)
	{
		return;
	}
	osMutexAcquire(s_ble_mutex, osWaitForever);

	comm_avg_reset(&s_hr_avg);
	comm_avg_reset(&s_cad_avg);

	osMutexRelease(s_ble_mutex);
}

static uint32_t s_tx_count 	= 0;
static uint32_t s_tx_err	= 0;

static void comm_send_realtime(void)
{
	sensor_shared_data_t	sd;
	session_stats_t		ss;
	osMutexAcquire(sensor_data_mutexHandle, osWaitForever);
	sd = sensor_data;
	osMutexRelease(sensor_data_mutexHandle);
	osMutexAcquire(session_stats_mutexHandle, osWaitForever);
	ss = session_stats;
	osMutexRelease(session_stats_mutexHandle);

	comm_ble_data_t ble;
	(void)comm_get_ble_data(&ble);

	realtime_data_t rt;
	memset(&rt, 0, sizeof(rt));

	rt.timestamp_ms		= osKernelGetTickCount();
	rt.speed_kmh		= sd.gps_fix_valid ? ss.speed_smoothed_kmh : 0.0f;
	rt.heart_rate_bpm	= ble.hr_bpm;
	rt.altitude_m		= ss.altitude_fused_m;
	rt.pente_pct		= ss.slope_calibrated ? ss.slope_percent : 0.0f;
	rt.temperature_c	= sd.temperature_c;
	rt.latitude			= sd.gps_latitude_deg;
	rt.longitude		= sd.gps_longitude_deg;
	rt.cadence_rpm		= ble.cadence_rpm;
	rt.gps_fix_quality	= sd.gps_fix_valid ? 1U : 0U;
	rt.gps_satellites	= sd.gps_satellites;
	float vam = ss.vam_m_per_h;
	rt.vam_mh = (vam <= 0.0f) ? 0U : ((vam >= 65535.0f) ? 65535U : (uint16_t)vam);

	uint8_t frame[UART_FRAME_OVERHEAD + sizeof(realtime_data_t)];
	uint16_t n = uart_encode_frame(MSG_TYPE_REALTIME_DATA, &rt, sizeof(rt), frame, sizeof(frame));
	if(n == 0)
	{
		s_tx_err++;
		return;
	}

	if(HAL_UART_Transmit(&huart2, frame, n, 50U) == HAL_OK)
	{
		s_tx_count++;
	}
	else
	{
		s_tx_err++;
	}
}

bool comm_request_ble_cmd(uint8_t scan_type, uint8_t action)
{
	if(s_cmd_queue == NULL || s_task == NULL)
	{
		printf("[comm] commande REFUSEE (file ou tache NULL)\r\n");
		return false;
	}
	ble_scan_cmd_t cmd;
	cmd.scan_type		= scan_type;
	cmd.action			= action;
	cmd.target_index	= 0;

	if(osMessageQueuePut(s_cmd_queue, &cmd, 0U, 0U) != osOK)
	{
		return false;
	}
	osThreadFlagsSet(s_task, 0x02);

	return true;
}

static void comm_send_cmd(const ble_scan_cmd_t *cmd)
{
	uint8_t frame[UART_FRAME_OVERHEAD + sizeof(ble_scan_cmd_t)];
	uint16_t n = uart_encode_frame(MSG_TYPE_SCAN_CMD, cmd, sizeof(*cmd), frame, sizeof(frame));

	if(n == 0U)
	{
		s_tx_err++;
		return;
	}

	if(HAL_UART_Transmit(&huart2, frame, n, 50U) == HAL_OK)
	{
		printf("[comm] commande BLE -> ESP32 : type = %u action = %u\r\n", (unsigned)cmd->scan_type, (unsigned)cmd->action);
	}
	else
	{
		s_tx_err++;
	}
}

void comm_task_func(void *argument)
{
	(void)argument;

	s_ble_mutex = osMutexNew(NULL);
	s_task 		= osThreadGetId();
	s_cmd_queue = osMessageQueueNew(COMM_CMD_QUEUE_LEN, sizeof(ble_scan_cmd_t), NULL);
	printf("[comm] file de commandes : %s \r\n", (s_cmd_queue != NULL) ? "ok = 1" : "ECHEC");

	uart_decode_ctx_t dec;
	uart_decode_init(&dec);

	comm_avg_reset(&s_hr_avg);
	comm_avg_reset(&s_cad_avg);

	comm_start_rx();

	uint32_t last_tx_ms 	= osKernelGetTickCount();
	uint32_t last_log_ms 	= last_tx_ms;
	uint32_t last_avg_ms	= last_tx_ms;
	uint32_t other_frames	= 0;

	printf("[comm] démarre : USART2 115200 baud 8N1, DMA RX circulaire\r\n");

	for(;;)
	{
		(void)osThreadFlagsWait(0x03, osFlagsWaitAny, 100U);

		uint8_t b;
		while(comm_pop_byte(&b))
		{
			uint32_t now = osKernelGetTickCount();
			uart_decode_status_t st = uart_decode_byte(&dec, b, now);

			if(st != UART_DECODE_FRAME_READY)
			{
				continue;
			}

			if(uart_decode_get_type(&dec) == MSG_TYPE_BLE_SENSOR_DATA && uart_decode_get_length(&dec) == sizeof(ble_sensor_data_t))
			{
				ble_sensor_data_t tmp;
				memcpy(&tmp, uart_decode_get_payload(&dec), sizeof(tmp));

				osMutexAcquire(s_ble_mutex, osWaitForever);
				s_ble		= tmp;
				s_ble_rx_ms	= now;
				s_ble_have	= true;
				osMutexRelease(s_ble_mutex);
			}
			else
			{
				other_frames++;
			}
		}
		ble_scan_cmd_t pending;
		while(s_cmd_queue != NULL && osMessageQueueGet(s_cmd_queue, &pending, NULL, 0U) == osOK)
		{
			comm_send_cmd(&pending);
		}

		uint32_t now = osKernelGetTickCount();
		if((uint32_t)(now - last_avg_ms) >= COMM_AVG_PERIOD_MS)
		{
			last_avg_ms = now;
			comm_sample_averages(now);
		}
		if((uint32_t)(now - last_tx_ms) >= COMM_TX_PERIOD_MS)
		{
			last_tx_ms = now;
			comm_send_realtime();
		}

		if((uint32_t)(now - last_log_ms) >= COMM_LOG_PERIOD_MS)
		{
			last_log_ms = now;
			comm_ble_data_t d;
			(void)comm_get_ble_data(&d);
			printf("[comm] RX ok = %lu, ko = %lu, type = %lu, len = %lu, to = %lu, autre = %lu"
					" | HR = %u (q%u) CAD = %u (q%u) lien = %s | TX = %lu, err = %lu \r\n",
					(unsigned long)dec.crc_ok, (unsigned long)dec.crc_ko, (unsigned long)dec.bad_type,
					(unsigned long)dec.bad_length, (unsigned long)dec.timeouts, (unsigned long)other_frames,
					(unsigned)d.hr_bpm, (unsigned)d.hr_quality, (unsigned)d.cadence_rpm, (unsigned)d.cadence_quality,
					d.valid ? "OK" : "PERDU", (unsigned long)s_tx_count, (unsigned long)s_tx_err);
		}
	}
}

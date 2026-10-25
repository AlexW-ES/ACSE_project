/*
 * gps_uart.c
 *
 *  Created on: 30 Aug 2026
 *      Author: alexa
 */


#include "gps_uart.h"
#include "usart.h"
#include "main.h"
#include <stdio.h>


static uint8_t gps_dma_buf[GPS_UART_BUFFER_SIZE] __attribute__((aligned(32)));
static volatile uint16_t gps_head = 0;
static volatile uint16_t gps_tail = 0;
static osThreadId_t gps_notify_target = NULL;

static void gps_start_rx(void)
{
	__HAL_UART_CLEAR_OREFLAG(&huart1);
	__HAL_UART_CLEAR_FEFLAG(&huart1);
	__HAL_UART_CLEAR_NEFLAG(&huart1);
	__HAL_UART_FLUSH_DRREGISTER(&huart1);

	HAL_UARTEx_ReceiveToIdle_DMA(&huart1, gps_dma_buf, GPS_UART_BUFFER_SIZE);
}

void gps_uart_init(osThreadId_t gps_task_handle)
{
	gps_notify_target = gps_task_handle;
	gps_head = 0;
	gps_tail = 0;

	if(huart1.hdmarx == NULL || huart1.hdmarx->Init.Mode != DMA_CIRCULAR)
	{
		printf("[gps_uart] ERREUR : DMA RX USART1 doit être en mode CIRCULAR (CubeMX)\r\n");
	}

	gps_start_rx();
}

bool gps_uart_pop_byte(uint8_t *out)
{
	uint16_t head = gps_head;
	if(gps_tail == head)
	{
		return false;
	}
	*out = gps_dma_buf[gps_tail];
	gps_tail++;
	if(gps_tail >= GPS_UART_BUFFER_SIZE)
	{
		gps_tail = 0;
	}
	return true;
}

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t size)
{
	if(huart->Instance != USART1)
	{
		return;
	}

	if((SCB->CCR & SCB_CCR_DC_Msk) != 0U)
	{
		SCB_InvalidateDCache_by_Addr((uint32_t *)gps_dma_buf, GPS_UART_BUFFER_SIZE);
	}

	gps_head = (size >= GPS_UART_BUFFER_SIZE) ? 0U : size;

	if(gps_notify_target != NULL)
	{
		osThreadFlagsSet(gps_notify_target, 0x01);
	}
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
	if(huart->Instance != USART1)
	{
		return;
	}
	gps_head = 0;
	gps_tail = 0;
	gps_start_rx();
}

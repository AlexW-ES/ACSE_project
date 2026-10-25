/*
 * uart_frame_codec.h
 *
 *  Created on: 15 Sept 2026
 *      Author: alexa
 */

#ifndef INC_UART_FRAME_CODEC_H_
#define INC_UART_FRAME_CODEC_H_

#include <stdint.h>
#include <string.h>

#include "uart_protocol.h"

typedef enum{
	UART_DECODE_IDLE,
	UART_DECODE_IN_PROGRESS,
	UART_DECODE_FRAME_READY,
	UART_DECODE_CRC_ERROR
}uart_decode_status_t;

typedef struct{
	uint8_t 	buffer[UART_FRAME_OVERHEAD + UART_MAX_PAYLOAD_SIZE];
	uint16_t	buffer_pos;
	uint16_t	expected_length;
	uint8_t		msg_type;
}uart_decode_ctx_t;

static inline void uart_decode_reset(uart_decode_ctx_t *ctx)
{
	ctx->buffer_pos = 0;
	ctx->expected_length = 0;
	ctx->msg_type = 0;
}

static inline uint16_t uart_encode_frame(uint8_t msg_type, const void *payload, uint16_t payload_len, uint8_t *out_buffer)
{
	if(payload_len > UART_MAX_PAYLOAD_SIZE)
	{
		return 0;
	}

	uint16_t pos = 0;

	out_buffer[pos++] = UART_FRAME_HEADER_0;
	out_buffer[pos++] = UART_FRAME_HEADER_1;

	out_buffer[pos++] = msg_type;

	out_buffer[pos++] = (uint8_t)(payload_len & 0xFF);
	out_buffer[pos++] = (uint8_t)((payload >> 8) & 0xFF);

	memcpy(&out_buffer[pos], payload, payload_len);
	pos += payload_len;

	uint16_t crc = crc16_modbus(&out_buffer[2], pos - 2);

	out_buffer[pos++] = (uint8_t)(crc & 0xFF);
	out_buffer[pos++] = (uint8_t)((crc >> 8) & 0xFF);

	return pos;
}

static inline uart_decode_status_t uart_decode_byte(uart_decode_ctx_t *ctx, uint8_t byte_in)
{
	if(ctx->buffer_pos == 0)
	{
		if(byte_in == UART_FRAME_HEADER_0)
		{
			ctx->buffer[ctx->buffer_pos++] = byte_in;
		}

		return UART_DECODE_IDLE;
	}
	if(ctx->buffer_pos == 1)
	{
		if(byte_in == UART_FRAME_HEADER_1)
		{
			ctx->buffer[ctx->buffer_pos++] = byte_in;

			return UART_DECODE_IN_PROGRESS;
		}
		else
		{
			uart_decode_reset(ctx);

			return UART_DECODE_IDLE;
		}
	}

	ctx->buffer[ctx->buffer_pos++] = byte_in;

	if(ctx->buffer_pos == 5)
	{
		ctx->msg_type = ctx->buffer[2];
		ctx->expected_length = (uint16_t)ctx->buffer[3] | ((uint16_t)ctx->buffer[4] << 8);

		if(ctx->expected_length > UART_MAX_PAYLOAD_SIZE)
		{
			uart_decode_reset(ctx);

			return UART_DECODE_IDLE;
		}
	}

	uint16_t total_expected = UART_FRAME_OVERHEAD + ctx->expected_length;

	if(ctx->buffer_pos < 5 || ctx->buffer_pos < total_expected)
	{
		return UART_DECODE_IN_PROGRESS;
	}

	uint16_t crc_received = (uint16_t)ctx->buffer[total_expected - 2] |
							((uint16_t)ctx->buffer[total_expected - 1] << 8);
	uint16_t crc_calculated = crc16_modbus(&ctx->buffer[2], total_expected - 2 - 2);

	if(crc_received != crc_calculated)
	{
		uart_decode_reset(ctx);

		return UART_DECODE_CRC_ERROR;
	}

	return UART_DECODE_FRAME_READY;
}

static inline const uint8_t *uart_decode_get_payload(const uart_decode_ctx_t *ctx)
{
	return &ctx->buffer[5];
}

#endif /* INC_UART_FRAME_CODEC_H_ */

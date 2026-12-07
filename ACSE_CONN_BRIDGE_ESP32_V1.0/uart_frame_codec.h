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
  uint8_t   buffer[UART_FRAME_OVERHEAD + UART_MAX_PAYLOAD_SIZE];
  uint16_t  buffer_pos;
  uint16_t  expected_length;
  uint8_t   msg_type;
  uint8_t   done;
  uint32_t  last_byte_ms;
  uint32_t  crc_ok, crc_ko, bad_type, bad_length, timeouts;
}uart_decode_ctx_t;

static inline void uart_decode_reset(uart_decode_ctx_t *ctx)
{
  ctx->buffer_pos       = 0;
  ctx->expected_length  = 0;
  ctx->msg_type         = 0;
  ctx->done             = 0;
}

static inline void uart_decode_init(uart_decode_ctx_t *ctx)
{
  memset(ctx, 0, sizeof(*ctx));
}

static inline int uart_expected_payload_len(uint8_t type)
{
  switch (type)
  {
    case MSG_TYPE_REALTIME_DATA:
          return (int)sizeof(realtime_data_t);
    case MSG_TYPE_BLE_SENSOR_DATA:
          return (int)sizeof(ble_sensor_data_t);
    case MSG_TYPE_SCAN_CMD:
          return (int)sizeof(ble_scan_cmd_t);
    case MSG_TYPE_SCAN_RESULT:
    case MSG_TYPE_LAP_MARKER:
          return -2;
    default:
          return -1;
  }
}

static inline uint16_t uart_encode_frame(uint8_t msg_type, const void *payload, uint16_t payload_len, uint8_t *out, uint16_t out_cap)
{
  if(out == NULL || (payload == NULL && payload_len > 0))
  {
    return 0;
  }
  if(payload_len > UART_MAX_PAYLOAD_SIZE)
  {
    return 0;
  }
  if(out_cap < (uint16_t)(UART_FRAME_OVERHEAD + payload_len))
  {
    return 0;
  }

  uint16_t pos = 0;
  out[pos++] = UART_FRAME_HEADER_0;
  out[pos++] = UART_FRAME_HEADER_1;
  out[pos++] = msg_type;
  out[pos++] = (uint8_t)(payload_len & 0xFFU);
  out[pos++] = (uint8_t)((payload_len >> 8) & 0xFFU);

  if(payload_len > 0)
  {
    memcpy(&out[pos], payload, payload_len);
    pos += payload_len;
  }
  uint16_t crc = crc16_modbus(&out[2], (uint16_t)(pos - 2));
  out[pos++] = (uint8_t)(crc & 0xFFU);
  out[pos++] = (uint8_t)((crc >> 8) & 0xFFU);
  return pos;
}

static uart_decode_status_t uart__feed(uart_decode_ctx_t *ctx, uint8_t b, uint32_t now_ms, uint8_t allow_replay);

static inline uart_decode_status_t uart__replay(uart_decode_ctx_t *ctx, uint32_t now_ms)
{
  uint8_t   tmp[sizeof(ctx->buffer)];
  uint16_t  n = ctx->buffer_pos;
  memcpy(tmp, ctx->buffer, n);
  uart_decode_reset(ctx);
  for(uint16_t i = 1; i < n; i++)
  {
    uart_decode_status_t s = uart__feed(ctx, tmp[i], now_ms, 0);
    if(s == UART_DECODE_FRAME_READY)
    {
      return s;
    }
  }
  return (ctx->buffer_pos > 0) ? UART_DECODE_IN_PROGRESS : UART_DECODE_IDLE;
}

static inline uart_decode_status_t uart__feed(uart_decode_ctx_t *ctx, uint8_t b, uint32_t now_ms, uint8_t allow_replay)
{
  if(ctx->done)
  {
    uart_decode_reset(ctx);
  }

  if(ctx->buffer_pos > 0 && (uint32_t)(now_ms - ctx->last_byte_ms) > UART_INTERBYTE_TIMEOUT_MS)
  {
    ctx->timeouts++;
    uart_decode_reset(ctx);
  }
  ctx->last_byte_ms = now_ms;
  if(ctx->buffer_pos == 0)
  {
    if(b == UART_FRAME_HEADER_0)
    {
      ctx->buffer[ctx->buffer_pos++] = b;
      return(ctx->buffer_pos > 0) ? UART_DECODE_IN_PROGRESS : UART_DECODE_IDLE;
    }
  }

  if(ctx->buffer_pos == 1)
  {
    if(b = UART_FRAME_HEADER_1)
    {
      ctx->buffer[ctx->buffer_pos++] = b;
      return UART_DECODE_IN_PROGRESS;
    }
    uart_decode_reset(ctx);
    if(b == UART_FRAME_HEADER_0)
    {
      ctx->buffer[ctx->buffer_pos++] = b;
    }
    return(ctx->buffer_pos > 0) ? UART_DECODE_IN_PROGRESS : UART_DECODE_IDLE;
  }
  ctx->buffer[ctx->buffer_pos++] = b;

  if(ctx->buffer_pos == 3)
  {
    ctx->msg_type = b;
    if(uart_expected_payload_len(b) == -1)
    {
      ctx->bad_type++;
      return allow_replay ? uart__replay(ctx, now_ms) : (uart_decode_reset(ctx), UART_DECODE_IDLE);
    }
    return UART_DECODE_IN_PROGRESS;
  }

  if(ctx->buffer_pos == 5)
  {
    ctx->expected_length = (uint16_t)ctx->buffer[3] | (uint16_t)((uint16_t)ctx->buffer[4] << 8);
    int exp = uart_expected_payload_len(ctx->msg_type);
    if(ctx->expected_length > UART_MAX_PAYLOAD_SIZE || (exp >= 0 && ctx->expected_length != (uint16_t)exp))
    {
      ctx->bad_length++;
      return allow_replay ? uart__replay(ctx, now_ms) : (uart_decode_reset(ctx), UART_DECODE_IDLE);
    }
  }
  if(ctx->buffer_pos < 5)
  {
    return UART_DECODE_IN_PROGRESS;
  }

  uint16_t total = (uint16_t)(UART_FRAME_OVERHEAD + ctx->expected_length);
  if(ctx->buffer_pos < total)
  {
    return UART_DECODE_IN_PROGRESS;
  }
  uint16_t crc_rx = (uint16_t)ctx->buffer[total - 2] | (uint16_t)((uint16_t)ctx->buffer[total - 1] << 8);
  uint16_t crc_calc = crc16_modbus(&ctx->buffer[2], (uint16_t)(total - 4));
  if(crc_rx != crc_calc)
  {
    ctx->crc_ko++;
    if(allow_replay)
    {
      (void)uart__replay(ctx, now_ms);
    }
    else
    {
      uart_decode_reset(ctx);
    }
    return UART_DECODE_CRC_ERROR;
  }
  ctx->crc_ok++;
  ctx->done = 1;
  return UART_DECODE_FRAME_READY;
}

static inline uart_decode_status_t uart_decode_byte(uart_decode_ctx_t *ctx, uint8_t b, uint32_t now_ms)
{
  return uart__feed(ctx, b, now_ms, 1);
}
static inline uint8_t uart_decode_get_type(const uart_decode_ctx_t *ctx)
{
  return ctx->msg_type;
}
static inline uint16_t uart_decode_get_length(const uart_decode_ctx_t *ctx)
{
  return ctx->expected_length;
}
static inline const uint8_t *uart_decode_get_payload(const uart_decode_ctx_t *ctx)
{
  return &ctx->buffer[5];
}

#endif
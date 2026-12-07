#ifndef INC_UART_PROTOCOL_H_
#define INC_UART_PROTOCOL_H_

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#define UART_FRAME_HEADER_0       0xAA
#define UART_FRAME_HEADER_1       0x55
#define MSG_TYPE_REALTIME_DATA    0x01
#define MSG_TYPE_BLE_SENSOR_DATA  0xA1
#define MSG_TYPE_SCAN_CMD         0x02
#define MSG_TYPE_SCAN_RESULT      0xA2
#define MSG_TYPE_LAP_MARKER       0x03
#define UART_MAX_PAYLOAD_SIZE     64
#define UART_FRAME_OVERHEAD       7
#define UART_INTERBYTE_TIMEOUT_MS 50

typedef struct __attribute__((packed)){
  uint32_t  timestamp_ms;
  float     speed_kmh;
  uint8_t   heart_rate_bpm;
  float     altitude_m;
  float     pente_pct;
  float     temperature_c;
  double    latitude;
  double    longitude;
  uint8_t   cadence_rpm;
  uint8_t   ai_effort_score;
  uint8_t   ai_fatigue_score;
  uint8_t   ai_anomaly_flag;
  uint16_t  ai_power_watts;
  uint16_t  calories_kcal;
  uint16_t  tss;
  uint8_t   battery_pct;
  uint8_t   gps_fix_quality;
  uint8_t   gps_satellites;
  uint16_t  vam_mh;
}realtime_data_t;

typedef struct __attribute__((packed)){
  uint8_t   hr_bpm;
  uint8_t   hr_quality;
  uint16_t  rr_interval_ms;
  uint8_t   cadence_rpm;
  uint8_t   cadence_quality;
  uint16_t  link_status;
}ble_sensor_data_t;

#define LINK_STATE_DISCONNECTED 0U
#define LINK_STATE_SCANNING     1U
#define LINK_STATE_CONNECTING   2U
#define LINK_STATE_CONNECTED    3U

static inline uint16_t link_status_pack(uint8_t hr_state, bool hr_bonded, uint8_t cad_state, bool cad_bonded, bool phone)
{
  uint16_t v = 0;
  v |= (uint16_t)(hr_state & 0x03U);
  v |= (uint16_t)((hr_bonded ? 1U : 0U) << 2);
  v |= (uint16_t)((cad_state & 0x03U) << 3);
  v |= (uint16_t)((cad_bonded ? 1U : 0U) << 5);
  v |= (uint16_t)((phone ? 1U : 0U) << 6);

  return v;
}

static inline uint8_t link_status_hr_state(uint16_t v)
{
  return (uint8_t)(v & 0x03U);
}
static inline bool link_status_hr_bonded(uint16_t v)
{
  return ((v >> 2) & 0x01U) != 0U;
}
static inline uint8_t link_status_cad_state(uint16_t v)
{
  return (uint8_t)((v >> 3) & 0x03U);
}
static inline bool link_status_cad_bonded(uint16_t v)
{
  return ((v >> 5) & 0x01U) != 0U;
}
static inline bool link_status_phone(uint16_t v)
{
  return ((v >> 6) & 0x01U) != 0U;
}

#define BLE_SCAN_TYPE_HR      0U
#define BLE_SCAN_TYPE_CADENCE 1U

#define BLE_CMD_PAIR      0U
#define BLE_CMD_CANCEL    1U
#define BLE_CMD_RECONNECT 2U
#define BLE_CMD_FORGET    3U

typedef struct __attribute__((packed)){
  uint8_t scan_type;
  uint8_t action;
  uint8_t target_index;
}ble_scan_cmd_t;

#ifdef __cplusplus
  #define ACSE_STATIC_ASSERT(cond, msg) static_assert(cond, msg)
#else
  #define ACSE_STATIC_ASSERT(cond, msg) _Static_assert(cond, msg)
#endif

ACSE_STATIC_ASSERT(sizeof(realtime_data_t) == 52, "realtime_data_t doit faire 52 octets");
ACSE_STATIC_ASSERT(sizeof(ble_sensor_data_t) == 8, "ble_sensor_data_t doit faire 8 octets");
ACSE_STATIC_ASSERT(sizeof(ble_scan_cmd_t) == 3, "ble_scan_cmd_t doit faire 3 octets");
ACSE_STATIC_ASSERT(offsetof(realtime_data_t, latitude) == 21, "offset latitude != 21");
ACSE_STATIC_ASSERT(offsetof(realtime_data_t, longitude) == 29, "offset longitude != 29");
ACSE_STATIC_ASSERT(offsetof(realtime_data_t, cadence_rpm) == 37, "offset cadence != 37");
ACSE_STATIC_ASSERT(offsetof(realtime_data_t, vam_mh) == 50, "offset vam != 50");

static inline uint16_t crc16_modbus(const uint8_t *data, uint16_t length)
{
  uint16_t crc = 0xFFFF;
  for(uint16_t pos = 0; pos < length; pos++)
  {
    crc ^= (uint16_t)data[pos];
    for(uint8_t bit = 0; bit < 8; bit++)
    {
      if(crc & 0x0001U)
      {
        crc = (uint16_t)((crc >> 1) ^0xA001U);
      }
      else
      {
        crc = (uint16_t)(crc >> 1);
      }
    }
  }
  return crc;
}

#endif
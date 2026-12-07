#ifndef BLE_CENTRAL_MGR_H
#define BLE_CENTRAL_MGR_H

#include <Arduino.h>
#include "nvs_bonds.h"


#define AUTO_RECONNECT_TIMEOUT_MS (3UL * 60UL * 1000UL)
#define PAIRING_TIMEOUT_MS        (60UL * 1000UL)
#define PAIRING_MIN_RSSI          (-75)
#define SCAN_RETRY_PAUSE_MS       2000
#define SCAN_CYCLE_DURATION_S     4

#define BLE_POST_CONNECT_SETTLE_MS  300
#define CADENCE_ZERO_TIMEOUT_MS     3000
#define HR_STALE_TIMEOUT_MS         5000

#define AUTO_PAIR_IF_NO_BOND      0
#define AUTO_RECONNECT_AT_BOOT    0

typedef enum {
  BLE_STATE_DISCONNECTED  = 0,
  BLE_STATE_SCANNING      = 1,
  BLE_STATE_CONNECTING    = 2,
  BLE_STATE_CONNECTED     = 3
}ble_conn_state_t;

typedef enum {
  SCAN_MODE_PAIRING         = 0,
  SCAN_MODE_AUTO_RECONNECT  = 1
}ble_scan_mode_t;


typedef struct {
  uint8_t   bpm;
  uint16_t  rr_interval_ms;
  uint8_t   quality;
  uint32_t  last_update_ms;
  uint32_t  seq;
}hr_data_t;

typedef struct {
  uint8_t   rpm;
  uint8_t   quality;
  uint16_t  crank_revs;
  uint16_t  crank_time;
  uint32_t  last_update_ms;
  uint32_t  seq;
  uint32_t  raw_seq;
}cadence_data_t;

void ble_central_init(void);
void ble_central_start_task(void);

ble_conn_state_t ble_central_get_state(sensor_type_t type);

hr_data_t       ble_central_get_hr_data(void);
cadence_data_t  ble_central_get_cadence_data(void);

void ble_central_clear_hr_fresh(void);
void ble_central_clear_cadence_fresh(void);

void ble_central_force_scan(sensor_type_t type, ble_scan_mode_t mode);
void ble_central_cancel_scan(sensor_type_t type);
void ble_central_forget(sensor_type_t type);

bool ble_central_has_bond(sensor_type_t type);

void ble_central_print_status(void);

#endif
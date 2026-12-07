#ifndef BLE_PERIPHERAL_MGR_H
#define BLE_PERIPHERAL_MGR_H

#include <Arduino.h>

typedef struct {
  uint8_t   effort_score;
  uint8_t   fatigue_score;
  uint16_t  tss;
  bool      anomaly_flag;
}ble_ai_data_t;

void ble_peripheral_init(void);

void ble_peripheral_update_csc(uint16_t crank_revs, uint16_t crank_time);
void ble_peripheral_update_hr(uint8_t bpm);
void ble_peripheral_update_power(uint16_t watts);
void ble_peripheral_update_ai(ble_ai_data_t data);

bool ble_peripheral_is_connected(void);

#endif
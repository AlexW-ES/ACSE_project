#ifndef NVS_BONDS_H
#define NVS_BONDS_H

#include <Arduino.h>
#include <BLEAddress.h>

typedef enum {
  SENSOR_TYPE_HR = 0,
  SENSOR_TYPE_CADENCE = 1,
  SENSOR_TYPE_COUNT = 2
}sensor_type_t;

typedef struct {
  bool      is_valid;
  String    mac_address;
  String    device_name;
  uint32_t  last_seen_ms;
}ble_bond_t;

void nvs_bonds_init(void);

bool nvs_bonds_save(sensor_type_t type, const String &mac_address, const String &device_name);

ble_bond_t nvs_bonds_load(sensor_type_t type);

void nvs_bond_clear(sensor_type_t type);
void nvs_bonds_clear_all(void);

#endif
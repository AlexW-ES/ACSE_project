#include "nvs_bonds.h"
#include "ble_central_mgr.h"
#include "ble_peripheral_mgr.h"
#include "acse_link.h"
#include <BLEDevice.h>
#include <BLEScan.h>
#include <BLEAdvertisedDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

#define ENABLE_SERIAL_CMD   1
#define STATUS_PRINT_MS     5000

static uint32_t last_hr_seq = 0;
static uint32_t last_raw_seq = 0;
static uint32_t last_status_ms = 0;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  delay(500);

  Serial.printf("===== ACSE ESP32 - Démarrage =====\r\n");

  nvs_bonds_init();
  ble_central_init();
  ble_peripheral_init();
  ble_central_start_task();
  acse_link_init();

  Serial.printf("Commandes : h = appairer FC c = appairer cadence H = oublier FC C = oublier cadende s = statut\r\n");
}

static void handle_serial_commands(void){
#if ENABLE_SERIAL_CMD
  while(Serial.available() > 0)
  {
    char ch = (char)Serial.read();
    switch (ch)
    {
      case 'h' : ble_central_force_scan(SENSOR_TYPE_HR, SCAN_MODE_PAIRING);
                  break;
      case 'c' : ble_central_force_scan(SENSOR_TYPE_CADENCE, SCAN_MODE_PAIRING);
                  break;
      case 'H' : ble_central_forget(SENSOR_TYPE_HR);
                  break;
      case 'C' : ble_central_forget(SENSOR_TYPE_CADENCE);
                  break;
      case 's' : ble_central_print_status();
                  break;
      default  : 
                  break;
    }
  }
#endif
}

void loop() {
  // put your main code here, to run repeatedly:
  handle_serial_commands();
  acse_link_poll();

  hr_data_t hr = ble_central_get_hr_data();
  if(hr.seq != last_hr_seq)
  {
    last_hr_seq = hr.seq;
    ble_peripheral_update_hr(hr.bpm);
  }

  cadence_data_t cad = ble_central_get_cadence_data();
  if(cad.raw_seq != last_raw_seq)
  {
    last_raw_seq = cad.raw_seq;
    ble_peripheral_update_csc(cad.crank_revs, cad.crank_time);
  }

  uint32_t now = millis();
  if(now - last_status_ms >= STATUS_PRINT_MS)
  {
    last_status_ms = now;
    ble_central_print_status();
  }
  delay(20);
}

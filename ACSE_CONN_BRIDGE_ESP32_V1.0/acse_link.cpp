#include "acse_link.h"
#include "uart_protocol.h"
#include "uart_frame_codec.h"
#include "ble_central_mgr.h"
#include "ble_peripheral_mgr.h"

static uart_decode_ctx_t  s_dec;
static uint32_t           s_last_tx_ms    = 0;
static uint32_t           s_last_rx_ms    = 0;
static uint32_t           s_tx_count      = 0;
static uint32_t           s_rx_count      = 0;
static bool               s_silence_said  = 0;

void acse_link_init(void)
{
  Serial2.setRxBufferSize(512);
  Serial2.begin(ACSE_LINK_BAUD, SERIAL_8N1, ACSE_LINK_RX_PIN, ACSE_LINK_TX_PIN);

  uart_decode_init(&s_dec);
  s_last_rx_ms = millis();

  Serial.printf("[link] UART2 prêt : RX = GPIO%d  TX = GPIO%d  %d bauds\r\n",
                  ACSE_LINK_RX_PIN, ACSE_LINK_TX_PIN, ACSE_LINK_BAUD);
}

static void send_ble_sensor_frame(void)
{
  hr_data_t       hr  = ble_central_get_hr_data();
  cadence_data_t  cad = ble_central_get_cadence_data();

  ble_sensor_data_t p;
  memset(&p, 0, sizeof(p));
  p.hr_bpm          = hr.bpm;
  p.hr_quality      = hr.quality;
  p.rr_interval_ms  = hr.rr_interval_ms;
  p.cadence_rpm     = cad.rpm;
  p.cadence_quality = cad.quality;
  p.link_status     = link_status_pack((uint8_t)ble_central_get_state(SENSOR_TYPE_HR), ble_central_has_bond(SENSOR_TYPE_HR),
                                        (uint8_t)ble_central_get_state(SENSOR_TYPE_CADENCE), ble_central_has_bond(SENSOR_TYPE_CADENCE),
                                        ble_peripheral_is_connected());

  uint8_t   frame[UART_FRAME_OVERHEAD + sizeof(ble_sensor_data_t)];
  uint16_t  n = uart_encode_frame(MSG_TYPE_BLE_SENSOR_DATA, &p, sizeof(p), frame, sizeof(frame));
  if(n > 0)
  {
    Serial2.write(frame, n);
    s_tx_count++;
  }
}

static void handle_scan_cmd(void)
{
  ble_scan_cmd_t cmd;
  memcpy(&cmd, uart_decode_get_payload(&s_dec), sizeof(cmd));

  sensor_type_t type;
  if(cmd.scan_type == BLE_SCAN_TYPE_HR)
  {
    type = SENSOR_TYPE_HR;
  }
  else if(cmd.scan_type == BLE_SCAN_TYPE_CADENCE)
  {
    type = SENSOR_TYPE_CADENCE;
  }
  else
  {
    Serial.printf("[link commande ignorée : type de capteur %u inconnu]\r\n", (unsigned)cmd.scan_type);
    return;
  }

  Serial.printf("[link] commande STM32 : capteur = %u action = %u\r\n", (unsigned)cmd.scan_type, (unsigned)cmd.action);
  switch(cmd.action)
  {
    case BLE_CMD_PAIR:
          ble_central_force_scan(type, SCAN_MODE_PAIRING);
          break;
    case BLE_CMD_RECONNECT:
          ble_central_force_scan(type, SCAN_MODE_AUTO_RECONNECT);
          break;
    case BLE_CMD_CANCEL:
          ble_central_cancel_scan(type);
          break;
    case BLE_CMD_FORGET: 
          ble_central_forget(type);
          break;
    default:
          Serial.printf("[link] commande ignorée : action %u inconnue\r\n", (unsigned)cmd.action);
          break;
  }
  s_last_rx_ms = millis();
}

static void handle_frame(void)
{
  if(uart_decode_get_type(&s_dec) == MSG_TYPE_SCAN_CMD && uart_decode_get_length(&s_dec) == sizeof(ble_scan_cmd_t))
  {
    handle_scan_cmd();
    return;
  }
  if(uart_decode_get_type(&s_dec) != MSG_TYPE_REALTIME_DATA || uart_decode_get_length(&s_dec) != sizeof(realtime_data_t))
  {
    return;
  }
  realtime_data_t rt;

  memcpy(&rt, uart_decode_get_payload(&s_dec), sizeof(rt));
  s_rx_count++;
  s_last_rx_ms = millis();
  s_silence_said = false;

#if ACSE_LINK_LOG_RX
  Serial.printf("[link] 0x01 #%lu t = %lu v = %.1f HR = %u alt = %.0f pente = %.1f T = %.1f cad = %u sats = %u fix = %u lat = %.5f lon =  %.5f\r\n",
                (unsigned long)s_rx_count, (unsigned long)rt.timestamp_ms, rt.speed_kmh, (unsigned)rt.heart_rate_bpm,
                rt.altitude_m, rt.pente_pct, rt.temperature_c, (unsigned)rt.cadence_rpm, (unsigned)rt.gps_satellites,
                (unsigned)rt.gps_fix_quality, rt.latitude, rt.longitude);
#endif

#if ACSE_LINK_RELAY_TO_PHONE
  ble_peripheral_update_power(rt.ai_power_watts);
  ble_ai_data_t ai;
  ai.effort_score   = rt.ai_effort_score;
  ai.fatigue_score  = rt.ai_fatigue_score;
  ai.tss            = rt.tss;
  ai.anomaly_flag   = (rt.ai_anomaly_flag != 0);
  ble_peripheral_update_ai(ai);
#endif
}

void acse_link_poll(void)
{
  while(Serial2.available() > 0)
  {
    uint8_t b = (uint8_t)Serial2.read();
    uart_decode_status_t st = uart_decode_byte(&s_dec, b, millis());

    if(st == UART_DECODE_FRAME_READY)
    {
      handle_frame();
    }
  }

  uint32_t now = millis();

  if((uint32_t)(now - s_last_tx_ms) >= ACSE_LINK_TX_PERIOD_MS)
  {
    s_last_tx_ms = now;
    send_ble_sensor_frame();
    if((s_tx_count % 10U) == 0U)
    {
      Serial.printf("[link] TX = %lu RX ok = %lu ko = %lu type = %lu len = %lu to = %lu\r\n",
                    (unsigned long)s_tx_count, (unsigned long)s_dec.crc_ok, (unsigned long)s_dec.crc_ko,
                    (unsigned long)s_dec.bad_type, (unsigned long)s_dec.bad_length, (unsigned long)s_dec.timeouts);
    }
  }

  if(!s_silence_said && (uint32_t)(now - s_last_rx_ms) > ACSE_LINK_SILENCE_MS)
  {
    s_silence_said = true;
    Serial.printf("[link] STM32 silencieux depuis %lu ms (câblage ? STM32 éteint ?)\r\n",
                  (unsigned long)(now - s_last_rx_ms));
  }
}
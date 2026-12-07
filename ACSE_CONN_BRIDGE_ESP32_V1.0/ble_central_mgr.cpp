#include "ble_central_mgr.h"
#include "ble_parsers.h"
#include <BLEDevice.h>
#include <BLEScan.h>
#include <BLEAdvertisedDevice.h>
#include <BLEClient.h>


static BLEUUID UUID_SVC_HR((uint16_t)0x180D);
static BLEUUID UUID_CHR_HR((uint16_t)0x2A37);

static BLEUUID UUID_SVC_CSC((uint16_t)0x1816);
static BLEUUID UUID_CHR_CSC((uint16_t)0x2A5B);

typedef void (*notify_fn_t)(BLERemoteCharacteristic *, uint8_t *, size_t, bool);

typedef struct{
  const char  *label;
  const char  *default_name;
  BLEUUID     *service_uuid;
  BLEUUID     *char_uuid;
  notify_fn_t notify_cb;

  volatile ble_conn_state_t state;
  ble_scan_mode_t           mode;
  uint32_t                  search_started_ms;

  BLEClient           *client;
  BLEAdvertisedDevice *found;
  String              bond_mac;
}sensor_ctx_t;

static sensor_ctx_t S[SENSOR_TYPE_COUNT];
static BLEScan  *pBLEScan = nullptr;
static uint32_t last_scan_end_ms = 0;

static portMUX_TYPE data_mux  = portMUX_INITIALIZER_UNLOCKED;
static hr_data_t        g_hr  = {0, 0, 0, 0, 0};
static cadence_data_t   g_cad = {0, 0, 0, 0, 0, 0, 0};
static cadence_calc_t   g_cad_calc;
static uint32_t         g_last_crank_event_ms = 0;

typedef enum {
  CMD_NONE = 0,
  CMD_PAIR,
  CMD_RECONNECT,
  CMD_CANCEL,
  CMD_FORGET
}ble_cmd_t;

static volatile uint8_t pending_cmd[SENSOR_TYPE_COUNT];

static void free_found(sensor_ctx_t &s)
{
  if(s.found != nullptr)
  {
    delete s.found;
    s.found = nullptr;
  }
}

static void reset_data(sensor_type_t t)
{
  portENTER_CRITICAL(&data_mux);

  if(t == SENSOR_TYPE_HR)
  {
    uint32_t seq = g_hr.seq + 1;
    memset(&g_hr, 0, sizeof(g_hr));
    g_hr.seq = seq;
  }
  else
  {
    uint32_t seq = g_cad.seq + 1;
    uint32_t raw = g_cad.raw_seq;
    memset(&g_cad, 0, sizeof(g_cad));
    g_cad.seq = seq;
    g_cad.raw_seq = raw;
    cadence_calc_reset(&g_cad_calc);
    g_last_crank_event_ms = 0;
  }
  portEXIT_CRITICAL(&data_mux);
}

static void begin_search(sensor_type_t t, ble_scan_mode_t mode)
{
  sensor_ctx_t &s = S[t];
  s.state = BLE_STATE_DISCONNECTED;
  free_found(s);
  s.mode = mode;
  s.search_started_ms = millis();
  s.state = BLE_STATE_SCANNING;
  Serial.printf("[BLE] %s : recherche %s (budget %lu s)\r\n", s.label,
                mode == SCAN_MODE_PAIRING ? "APPAIRAGE" : "RECONNEXION AUTO",
                (unsigned long)((mode == SCAN_MODE_PAIRING ? PAIRING_TIMEOUT_MS :
                AUTO_RECONNECT_TIMEOUT_MS) / 1000UL));
}

static void drop_connection(sensor_type_t t)
{
  sensor_ctx_t &s = S[t];
  s.state = BLE_STATE_DISCONNECTED;

  if(s.client != nullptr && s.client->isConnected())
  {
    s.client->disconnect();
  }
  free_found(s);
  reset_data(t);
}

static void notifyCallbackHR(BLERemoteCharacteristic *pChar, uint8_t *pData, size_t length, bool isNotify)
{
  hr_parsed_t p;
  if(!ble_parse_hr(pData, length, &p))
  {
    return;
  }
  uint32_t now = millis();
  portENTER_CRITICAL(&data_mux);
  g_hr.bpm = p.bpm;
  g_hr.rr_interval_ms = p.rr_ms;
  g_hr.quality = p.quality;
  g_hr.last_update_ms = now;
  g_hr.seq++;
  portEXIT_CRITICAL(&data_mux);
}
static void notifyCallbackCadence(BLERemoteCharacteristic *pChar, uint8_t *pData, size_t length, bool isNotify)
{
  csc_parsed_t c;
  if(!ble_parse_csc(pData, length, &c) || !c.has_crank)
  {
    return;
  }
  uint32_t now = millis();
  portENTER_CRITICAL(&data_mux);
  float rpm = 0.0f;
  bool have_rpm = cadence_calc_update(&g_cad_calc, c.crank_revs, c.crank_time, & rpm);
  g_cad.crank_revs = c.crank_revs;
  g_cad.crank_time = c.crank_time;
  g_cad.last_update_ms = now;
  g_cad.raw_seq++;

  if(have_rpm)
  {
    float r = rpm + 0.5f;
    g_cad.rpm = (uint8_t)(r > 255.0f ? 255.0f : r);
    g_cad .quality = 2;
    g_last_crank_event_ms = now;
    g_cad.seq++;
  }
  portEXIT_CRITICAL(&data_mux);
}

class ScanCallbacks : public BLEAdvertisedDeviceCallbacks
{
  void onResult(BLEAdvertisedDevice advertisedDevice) override{
    if(!advertisedDevice .haveServiceUUID())
    {
      return;
    }
    for(int t = 0; t < SENSOR_TYPE_COUNT; t++)
    {
      sensor_ctx_t &s = S[t];
      if(s.state != BLE_STATE_SCANNING)
      {
        continue;
      }
      if(s.found != nullptr)
      {
        continue;
      }
      if(!advertisedDevice.isAdvertisingService(*s.service_uuid))
      {
        continue;
      }
      String mac(advertisedDevice.getAddress().toString().c_str());
      if(s.mode == SCAN_MODE_AUTO_RECONNECT)
      {
        if(!mac.equalsIgnoreCase(s.bond_mac))
        {
          continue;
        }
      }
      else
      {
        if(advertisedDevice.getRSSI() < PAIRING_MIN_RSSI)
        {
          continue;
        }
        int other = (t == SENSOR_TYPE_HR) ? SENSOR_TYPE_CADENCE : SENSOR_TYPE_HR;

        if(S[other].state == BLE_STATE_CONNECTED && mac.equalsIgnoreCase(S[other].bond_mac))
        {
          continue;
        }
      }
      Serial.printf("[BLE] %s : capteur détecté '%s' MAC = %s RSSI = %d dBm\r\n", s.label,
                    advertisedDevice.getName().c_str(), mac.c_str(), advertisedDevice.getRSSI());
      s.found = new BLEAdvertisedDevice(advertisedDevice);
      s.state = BLE_STATE_CONNECTING;
      pBLEScan->stop();

      return;
      
    }
  }
};
static ScanCallbacks scanCallbacks;

static void try_connect(sensor_type_t t)
{
  sensor_ctx_t &s = S[t];
  if(s.found == nullptr)
  {
    s.state = BLE_STATE_SCANNING;
    return;
  }
  Serial.printf("[BLE] %s : connexion en cours... \r\n", s.label);

  if(s.client == nullptr)
  {
    s.client = BLEDevice :: createClient();
  }
  bool ok = false;
  if(s.client->connect(s.found))
  {
    delay(BLE_POST_CONNECT_SETTLE_MS);
    BLERemoteService *svc = s.client->getService(*s.service_uuid);

    if(svc != nullptr)
    {
      BLERemoteCharacteristic *chr = svc->getCharacteristic(*s.char_uuid);
      if(chr != nullptr && chr->canNotify())
      {
        reset_data(t);
        chr->registerForNotify(s.notify_cb);
        ok = true;
      }
      else
      {
        Serial.printf("[BLE] %s : ERREUR caractéristique absente ou sans notification\r\n", s.label);
      }
    }
    else
    {
      Serial.printf("[BLE] %s : ERREUR service introuvable\r\n", s.label);
    }
  }
  else
  {
    Serial.printf("[BLE] %s : ERREUR connexion échouée\r\n", s.label);
  }

  if(!ok)
  {
    if(s.client->isConnected())
    {
      s.client->disconnect();
    }
    free_found(s);
    s.state = BLE_STATE_SCANNING;
    last_scan_end_ms = millis();
    return;
  }
  String mac(s.found->getAddress().toString().c_str());
  String name(s.found->getName().c_str());
  if(name.length() == 0)
  {
    name = s.default_name;
  }
  if(s.mode == SCAN_MODE_PAIRING || !mac.equalsIgnoreCase(s.bond_mac))
  {
    nvs_bonds_save(t, mac, name);
    s.bond_mac = mac;
  }
  free_found(s);
  s.mode = SCAN_MODE_AUTO_RECONNECT;
  s.state = BLE_STATE_CONNECTED;
  Serial.printf("[BLE] %s : CONNECTE (%s, %s)\r\n", s.label, name.c_str(), mac.c_str());
}

static void process_commands(void)
{
  for(int t = 0; t < SENSOR_TYPE_COUNT; t++)
  {
    uint8_t cmd = pending_cmd[t];
    if(cmd == CMD_NONE)
    {
      continue;
    }
    pending_cmd[t] = CMD_NONE;
    sensor_type_t type = (sensor_type_t)t;
    switch(cmd)
    {
      case CMD_PAIR:
                drop_connection(type);
                begin_search(type, SCAN_MODE_PAIRING);
                break;
      case CMD_RECONNECT:
                if(S[t].bond_mac.length() == 0)
                {
                  Serial.printf("[BLE] %s : aucune MAC mémorséé, lancez un appairage\r\n", S[t].label);
                  break;
                }
                drop_connection(type);
                begin_search(type, SCAN_MODE_AUTO_RECONNECT);
                break;
      case CMD_CANCEL:
                if(S[t].state == BLE_STATE_SCANNING || S[t].state == BLE_STATE_CONNECTING)
                {
                  drop_connection(type);
                  Serial.printf("[BLE] %s : recherche annulée\r\n", S[t].label);
                }
                break;
      case CMD_FORGET:
                drop_connection(type);
                nvs_bond_clear(type);
                S[t].bond_mac = "";
                break;
      default:
                break;
    }
  }
}

static void poll_link_loss(void)
{
  for(int t = 0; t < SENSOR_TYPE_COUNT; t++)
  {
    sensor_ctx_t &s = S[t];
    if(s.state == BLE_STATE_CONNECTED && (s.client == nullptr || !s.client->isConnected()))
    {
      Serial.printf("[BLE] %s : lien PERDU -> reconnexion automatique\r\n", s.label);
      reset_data((sensor_type_t)t);
      begin_search((sensor_type_t)t, SCAN_MODE_AUTO_RECONNECT);
    }
  }
}

static void check_timeouts(void)
{
  uint32_t now = millis();
  for(int t = 0; t < SENSOR_TYPE_COUNT; t++)
  {
    sensor_ctx_t &s = S[t];
    if(s.state != BLE_STATE_SCANNING)
    {
      continue;
    }
    uint32_t limit = (s.mode == SCAN_MODE_PAIRING) ? PAIRING_TIMEOUT_MS : AUTO_RECONNECT_TIMEOUT_MS;
    if((uint32_t)(now - s.search_started_ms) > limit)
    {
      if(s.mode == SCAN_MODE_PAIRING && s.bond_mac.length() > 0)
      {
        Serial.printf("[BLE] %s : appairage expiré -> retour à l'ancien capteur\r\n", s.label);
        begin_search((sensor_type_t)t, SCAN_MODE_AUTO_RECONNECT);
      }
      else
      {
        Serial.printf("[BLE] %s : budget épuisé -> abandon (relancer par commande)\r\n", s.label);
        s.state = BLE_STATE_DISCONNECTED;
      }
    }
  }
}

static void update_watchdogs(void)
{
  portENTER_CRITICAL(&data_mux);
  uint32_t now = millis();

  if(S[SENSOR_TYPE_CADENCE].state == BLE_STATE_CONNECTED && g_cad.rpm != 0 &&
      (int32_t)(now - g_last_crank_event_ms) > (int32_t)CADENCE_ZERO_TIMEOUT_MS)
  {
    g_cad.rpm = 0;
    g_cad.seq++;
  }
  if(S[SENSOR_TYPE_HR].state == BLE_STATE_CONNECTED && g_hr.bpm != 0 &&
  (int32_t)(now - g_hr.last_update_ms) > (int32_t)HR_STALE_TIMEOUT_MS)
  {
    g_hr.bpm = 0;
    g_hr.quality = 0;
    g_hr.seq++;
  }
  portEXIT_CRITICAL(&data_mux);
}

static void central_step(void)
{
  process_commands();
  poll_link_loss();
  check_timeouts();

  for(int t = 0; t < SENSOR_TYPE_COUNT; t++)
  {
    if(S[t].state == BLE_STATE_CONNECTING)
    {
      try_connect((sensor_type_t)t);
    }
  }
  bool need_scan = false;
  for(int t = 0; t < SENSOR_TYPE_COUNT; t++)
  {
    if(S[t].state == BLE_STATE_SCANNING)
    {
      need_scan = true;
    }
  }
  if(need_scan && (uint32_t)(millis() - last_scan_end_ms) > SCAN_RETRY_PAUSE_MS)
  {
    pBLEScan->start(SCAN_CYCLE_DURATION_S, false);
    pBLEScan->clearResults();
    last_scan_end_ms = millis();
  }
  update_watchdogs();
}

static void central_task_entry(void *arg)
{
  for(;;)
  {
    central_step();
    vTaskDelay(pdMS_TO_TICKS(50));
  }
}

static void init_ctx(sensor_type_t t, const char *label, const char *def_name, 
                      BLEUUID *svc, BLEUUID *chr, notify_fn_t cb)
{
  sensor_ctx_t &s = S[t];
  s.label = label;
  s.default_name = def_name;
  s.service_uuid = svc;
  s.char_uuid = chr;
  s.notify_cb = cb;
  s.state = BLE_STATE_DISCONNECTED;
  s.mode = SCAN_MODE_AUTO_RECONNECT;
  s.search_started_ms = 0;
  s.client = nullptr;
  s.found = nullptr;
  s.bond_mac = "";
  pending_cmd[t] = CMD_NONE;
}

void ble_central_init(void)
{
  Serial.printf("[BLE] Initialisation du module central v1.1...\r\n");
  BLEDevice::init("ACSE");
  pBLEScan = BLEDevice::getScan();
  pBLEScan->setAdvertisedDeviceCallbacks(&scanCallbacks);
  pBLEScan->setActiveScan(true);
  pBLEScan->setInterval(100);
  pBLEScan->setWindow(60);

  cadence_calc_reset(&g_cad_calc);

  init_ctx(SENSOR_TYPE_HR, "FC", "Ceinture FC", &UUID_SVC_HR, &UUID_CHR_HR, notifyCallbackHR);
  init_ctx(SENSOR_TYPE_CADENCE, "Cadence", "Capteur Cadence", &UUID_SVC_CSC, &UUID_CHR_CSC, notifyCallbackCadence);

  for(int t = 0; t < SENSOR_TYPE_COUNT; t++)
  {
    ble_bond_t b = nvs_bonds_load((sensor_type_t)t);
    if(b.is_valid)
    {
      S[t].bond_mac = b.mac_address;
#if AUTO_RECONNECT_AT_BOOT
      begin_search((sensor_type_t)t, SCAN_MODE_AUTO_RECONNECT);
#endif
    }
    else if(AUTO_PAIR_IF_NO_BOND)
    {
      begin_search((sensor_type_t)t, SCAN_MODE_PAIRING);
    }
  }
  Serial.printf("[BLE] Module central initialisé.\r\n");
}

void ble_central_start_task(void)
{
  xTaskCreatePinnedToCore(central_task_entry, "ble_central", 10240, nullptr, 1, nullptr, 1);
}

ble_conn_state_t ble_central_get_state(sensor_type_t type)
{
  return (type < SENSOR_TYPE_COUNT) ? S[type].state : BLE_STATE_DISCONNECTED;
}

hr_data_t ble_central_get_hr_data(void)
{
  portENTER_CRITICAL(&data_mux);
  hr_data_t copy = g_hr;
  portEXIT_CRITICAL(&data_mux);
  return copy;
}

cadence_data_t ble_central_get_cadence_data(void)
{
  portENTER_CRITICAL(&data_mux);
  cadence_data_t copy = g_cad;
  portEXIT_CRITICAL(&data_mux);
  return copy;
}

bool ble_central_has_bond(sensor_type_t type)
{
  return(type < SENSOR_TYPE_COUNT) ? (S[type].bond_mac.length() > 0) : false;
}

void ble_central_force_scan(sensor_type_t type, ble_scan_mode_t mode)
{
  if(type >= SENSOR_TYPE_COUNT)
  {
    return;
  }
  pending_cmd[type] = (mode == SCAN_MODE_PAIRING) ? CMD_PAIR : CMD_RECONNECT;
}

void ble_central_cancel_scan(sensor_type_t type)
{
  if(type >= SENSOR_TYPE_COUNT)
  {
    return;
  }
  pending_cmd[type] = CMD_CANCEL;
}

void ble_central_forget(sensor_type_t type)
{
  if(type >= SENSOR_TYPE_COUNT)
  {
    return;
  }
  pending_cmd[type] = CMD_FORGET;
}

void ble_central_print_status(void)
{
  static const char *names[] = {"INACTIF", "RECHERCHE", "CONNEXION", "CONNECTE"};

  hr_data_t h = ble_central_get_hr_data();
  cadence_data_t c = ble_central_get_cadence_data();
  Serial.printf("[STATUS] FC: %s %s | %u bpm (q%u) | Cad: %s %s | %u rpm | RAM libre: %u o\r\n",
                names[S[SENSOR_TYPE_HR].state], S[SENSOR_TYPE_HR].bond_mac.c_str(), h.bpm, h.quality,
                names[S[SENSOR_TYPE_CADENCE].state], S[SENSOR_TYPE_CADENCE].bond_mac.c_str(), c.rpm, 
                (unsigned)ESP.getFreeHeap());
}
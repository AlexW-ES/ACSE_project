#include "ble_peripheral_mgr.h"
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#include <string.h>

#define SERVICE_UUID_CSC          "1816"
#define CHAR_UUID_CSC_MEASUREMENT "2A5B"
#define CHAR_UUID_CSC_FEATURE     "2A5C"

#define SERVICE_UUID_HRS          "180D"
#define CHAR_UUID_HR_MEASUREMENT  "2A37"

#define SERVICE_UUID_CPS          "1818"
#define CHAR_UUID_CPS_MEASUREMENT "2A63"
#define CHAR_UUID_CPS_FEATURE     "2A65"

#define CHAR_UUID_SENSOR_LOCATION "2A5D"

#define SERVICE_UUID_AI_CUSTOM    "a1e10000-b5a3-4c7e-9f21-ac5e00000001"
#define CHAR_UUID_AI_CUSTOM       "a1e10000-b5a3-4c7e-9f21-ac5e00000002"

static BLEServer          *pServer  = nullptr;
static BLECharacteristic  *pCharCSC = nullptr;
static BLECharacteristic  *pCharHR  = nullptr;
static BLECharacteristic  *pCharCPS = nullptr;
static BLECharacteristic  *pCharAI  = nullptr;

static volatile bool deviceConnected   = false;

static uint8_t s_phone_bda[6] = {0, 0, 0, 0, 0, 0};

#define PHONE_PAIRING_ENABLE    1

#if PHONE_PAIRING_ENABLE

class SecCallbacks : public BLESecurityCallbacks{
  uint32_t onPassKeyRequest() override{
    return 0;
  }
  void onPassKeyNotify(uint32_t pass_key) override{
    (void)pass_key;
  }
  bool onConfirmPIN(uint32_t pin) override{
    (void)pin;
    return true;
  }
  bool onSecurityRequest() override{
    return true;
  }
  void onAuthenticationComplete(esp_ble_auth_cmpl_t cmpl) override{
    if(cmpl.success)
    {
      Serial.printf("[BLE-P] appairage telephone : SUCCES\r\n");
    }
    else
    {
      Serial.printf("[BLE-P] appairage telephone : ECHEC (raison = 0x%02X)\r\n", (unsigned)cmpl.fail_reason);
    }
  }
};
#endif


class ServerCallbacks : public BLEServerCallbacks{
  void onConnect(BLEServer *srv) override{
    (void)srv;
  }

  void onConnect(BLEServer *srv, esp_ble_gatts_cb_param_t *param) override{
    (void)srv;
    uint8_t *m = param->connect.remote_bda;

    if(param->connect.link_role == 1)
    {
      memcpy(s_phone_bda, m, 6);
      deviceConnected = true;
      Serial.printf("[BLE-P] Smartphone connecté au serveur GATT. MAC = %02X:%02X:%02X:%02X:%02X:%02X\r\n", m[0], m[1], m[2], m[3], m[4], m[5]);
    }
    else
    {
      Serial.printf("[BLE-P] liaison sortante (capteur) ignorée. MAC = %02X:%02X:%02X:%02X:%02X:%02X\r\n", m[0], m[1], m[2], m[3], m[4], m[5]);
    }
  }

  void onDisconnect(BLEServer *srv) override{
    (void)srv;
  }

  void onDisconnect(BLEServer *srv, esp_ble_gatts_cb_param_t *param) override{
    (void)srv;
    if(deviceConnected && memcmp(param->disconnect.remote_bda, s_phone_bda, 6) == 0)
    {
      deviceConnected = false;
      Serial.printf("[BLE-P] Smartphone déconnecté\r\n");
      BLEDevice :: startAdvertising();
    }
  }
};

void ble_peripheral_init(void)
{
  Serial.printf("[BLE-P] Initialisation du serveur GATT...\r\n");

#if PHONE_PAIRING_ENABLE
  BLEDevice :: setSecurityCallbacks(new SecCallbacks());
  BLESecurity *pSecurity = new BLESecurity();
  pSecurity->setAuthenticationMode(ESP_LE_AUTH_BOND);
  pSecurity->setCapability(ESP_IO_CAP_NONE);
  pSecurity->setInitEncryptionKey(ESP_BLE_ENC_KEY_MASK | ESP_BLE_ID_KEY_MASK);
  pSecurity->setRespEncryptionKey(ESP_BLE_ENC_KEY_MASK | ESP_BLE_ID_KEY_MASK);
#endif

  pServer = BLEDevice :: createServer();
  pServer->setCallbacks(new ServerCallbacks());

  BLEService *svcCSC = pServer->createService(SERVICE_UUID_CSC);
  pCharCSC = svcCSC->createCharacteristic(CHAR_UUID_CSC_MEASUREMENT, BLECharacteristic :: PROPERTY_NOTIFY);
  pCharCSC->addDescriptor(new BLE2902());
  BLECharacteristic *cscFeature = svcCSC->createCharacteristic(CHAR_UUID_CSC_FEATURE, BLECharacteristic :: PROPERTY_READ);

  uint16_t feature_flags = 0x0002;
  cscFeature->setValue((uint8_t *)&feature_flags, 2);

  svcCSC->start();


  BLEService *svcHR = pServer->createService(SERVICE_UUID_HRS);
  pCharHR = svcHR->createCharacteristic(CHAR_UUID_HR_MEASUREMENT, BLECharacteristic :: PROPERTY_NOTIFY);
  pCharHR->addDescriptor(new BLE2902());

  svcHR->start();


  BLEService *svcCPS = pServer->createService(SERVICE_UUID_CPS);
  pCharCPS = svcCPS->createCharacteristic(CHAR_UUID_CPS_MEASUREMENT, BLECharacteristic :: PROPERTY_NOTIFY);
  pCharCPS->addDescriptor(new BLE2902());
  BLECharacteristic *cpsFeature = svcCPS->createCharacteristic(CHAR_UUID_CPS_FEATURE, BLECharacteristic :: PROPERTY_READ);
  uint32_t cpsFeatureFlags = 0x00000000;
  cpsFeature->setValue((uint8_t *)&cpsFeatureFlags, 4);
  BLECharacteristic *cpsLocation = svcCPS->createCharacteristic(CHAR_UUID_SENSOR_LOCATION, BLECharacteristic :: PROPERTY_READ);
  uint8_t sensorLocation = 0;
  cpsLocation->setValue(&sensorLocation, 1);

  svcCPS->start();


  BLEService *svcAI = pServer->createService(SERVICE_UUID_AI_CUSTOM);
  pCharAI = svcAI->createCharacteristic(CHAR_UUID_AI_CUSTOM, BLECharacteristic :: PROPERTY_NOTIFY);
  pCharAI->addDescriptor(new BLE2902());

  svcAI->start();


  BLEAdvertising *adv = BLEDevice :: getAdvertising();
  adv->addServiceUUID(SERVICE_UUID_CSC);
  adv->addServiceUUID(SERVICE_UUID_HRS);
  adv->addServiceUUID(SERVICE_UUID_CPS);

  adv->setScanResponse(true);
  adv->setMinPreferred(0x06);
  adv->setMaxPreferred(0x12);

  BLEDevice :: startAdvertising();

  Serial.printf("[BLE-P] Serveur GATT démarré (CSC + HRS + CPS + IA).\r\n");
}

void ble_peripheral_update_csc(uint16_t crank_revs, uint16_t crank_time)
{
  if(pCharCSC == nullptr) return;

  uint8_t b[5];
  b[0] = 0x02;
  b[1] = (uint8_t)(crank_revs & 0xFF);
  b[2] = (uint8_t)(crank_revs >> 8);
  b[3] = (uint8_t)(crank_time & 0xFF);
  b[4] = (uint8_t)(crank_time >> 8);
  pCharCSC->setValue(b, 5);

  if(deviceConnected)
  {
    pCharCSC->notify();
  }
}

void ble_peripheral_update_hr(uint8_t bpm)
{
  if(pCharHR == nullptr) return;

  uint8_t b[2] = {0x00, bpm};
  pCharHR->setValue(b, 2);

  if(deviceConnected)
  {
    pCharHR->notify();
  }
}

void ble_peripheral_update_power(uint16_t watts)
{
  if(pCharCPS == nullptr) return;

  uint8_t b[4];
  b[0] = 0x00;
  b[1] = 0x00;
  b[2] = (uint8_t)(watts & 0xFF);
  b[3] = (uint8_t)(watts >> 8);
  
  pCharCPS->setValue(b, 4);

  if(deviceConnected)
  {
    pCharCPS->notify();
  }
}

void ble_peripheral_update_ai(ble_ai_data_t data)
{
  if(pCharAI == nullptr) return;

  uint8_t b[5];
  b[0] = data.effort_score;
  b[1] = data.fatigue_score;
  b[2] = (uint8_t)(data.tss & 0xFF);
  b[3] = (uint8_t)(data.tss >> 8);
  b[4] = data.anomaly_flag ? 0x01 : 0x00;

  pCharAI->setValue(b, 5);
  if(deviceConnected)
  {
    pCharAI->notify();
  }
}

bool ble_peripheral_is_connected(void)
{
  return deviceConnected;
}
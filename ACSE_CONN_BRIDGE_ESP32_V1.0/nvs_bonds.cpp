#include "nvs_bonds.h"
#include <Preferences.h>

static Preferences prefs;

#define NVS_NAMESPACE "acse_ble"

static String key_prefix(sensor_type_t type){
  return (type == SENSOR_TYPE_HR) ? "hr" : "cad";
}

void nvs_bonds_init(void)
{
  prefs.begin(NVS_NAMESPACE, false);
  Serial.printf("[NVS] Namespace 'acse_ble' initialisé.");
}

bool nvs_bonds_save(sensor_type_t type, const String &mac_address, const String &device_name)
{
  if(type >= SENSOR_TYPE_COUNT)
  {
    Serial.printf("[NVS] ERREUR : type de capteur invalide.");
    return false;
  }

  String prefix = key_prefix(type);

  size_t written_mac = prefs.putString((prefix + "_mac").c_str(), mac_address);
  size_t written_name = prefs.putString((prefix + "_name").c_str(), device_name);

  prefs.putULong((prefix + "_seen").c_str(), millis());

  bool success = (written_mac > 0 && written_name > 0);
  if(success)
  {
    Serial.printf("[NVS] Bond sauvegardé (%s) : MAC=%s, Nom=%s\r\n",
                    prefix.c_str(), mac_address.c_str(), device_name.c_str());
  }
  else
  {
    Serial.printf("[NVS] ERREUR lors de l'écriture du bond.");
  }
  return success;
}

ble_bond_t nvs_bonds_load(sensor_type_t type)
{
  ble_bond_t bond;
  bond.is_valid = false;

  if(type >= SENSOR_TYPE_COUNT)
  {
    return bond;
  }

  String prefix = key_prefix(type);

  String mac = prefs.getString((prefix + "_mac").c_str(), "");

  if(mac.length() == 0)
  {
    Serial.printf("[NVS] Aucun bond existant pour '%s'.\r\n", prefix.c_str());
    return bond;
  }

  bond.is_valid     = true;
  bond.mac_address  = mac;
  bond.device_name  = prefs.getString((prefix + "_name").c_str(), "Inconnu");
  bond.last_seen_ms = prefs.getULong((prefix + "_seen").c_str(), 0);

  Serial.printf("[NVS] Bond chargé (%s) : MAC=%s, Nom=%s\r\n",
                  prefix.c_str(), bond.mac_address.c_str(), bond.device_name.c_str());

  return bond;
}

void nvs_bond_clear(sensor_type_t type)
{
  if(type >= SENSOR_TYPE_COUNT) return;

  String prefix = key_prefix(type);

  prefs.remove((prefix + "_mac").c_str());
  prefs.remove((prefix + "_name").c_str());
  prefs.remove((prefix + "_seen").c_str());

  Serial.printf("[NVS] Bond '%s' effacé.\r\n", prefix.c_str());
}

void nvs_bonds_clear_all(void)
{
  prefs.clear();
  Serial.printf("[NVS] Tous les bonds effacés.");
}
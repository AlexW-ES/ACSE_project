#include <cstdio>
#include <cstdlib>
#include <cmath>
#include "ble_parsers.h"

static int fails = 0;

#define CHECK(cond, msg)  do { if(!(cond)) { printf("ECHEC: %s\n", msg); fails++; } else { printf("ok    : %s\n", msg);} } while(0)

int main()
{
  hr_parsed_t h;
  csc_parsed_t c;
  cadence_calc_t cc;
  float rpm = 0;

  {
    uint8_t d[] = {0x00, 72};
    CHECK(ble_parse_hr(d, 2, &h) && h.bpm == 72 && h.rr_ms == 0 && h.quality == 2, "HR 8 bits simple");
  }
  {
    uint8_t d[] = {0x01, 0x2C, 0x01};
    CHECK(ble_parse_hr(d, 3, &h) && h.bpm == 255, "HR 16 bits (300) sature à 255");
  }
  {
    uint8_t d[] = {0x01, 0x96, 0x00};
    CHECK(ble_parse_hr(d, 3, &h) && h.bpm == 150, "HR 16 bits (150)");
  }
  {
    uint8_t d[] = {0x10, 80, 0x00, 0x04};
    CHECK(ble_parse_hr(d, 4, &h) && h.bpm == 80 && h.rr_ms == 1000, "HR + RR 1024 ticks = 1000 ms");
  }
  {
    uint8_t d[] = {0x10, 80, 0x00, 0x02, 0x00, 0x04};
    CHECK(ble_parse_hr(d, 6, &h) && h.rr_ms == 1000, "HR + 2 RR : dernier retenu");
  }
  {
    uint8_t d[] = {0x18, 90, 0x10, 0x00, 0x00, 0x03};
    CHECK(ble_parse_hr(d, 6, &h) && h.bpm == 90 && h.rr_ms == 750, "HR + energie + RR (offset correct)");
  }
  {
    uint8_t d[] = {0x04, 60};
    CHECK(ble_parse_hr(d, 2, &h) && h.quality == 1, "contact supporté mais non détecté -> qualité 1");
  }
  {
    uint8_t d[] = {0x06, 60};
    CHECK(ble_parse_hr(d, 2, &h) && h.quality == 2, "contact détecté -> qualité 2");
  }
  {
    uint8_t d[] = {0x01, 0x96};
    CHECK(!ble_parse_hr(d, 2, &h), "HR 16 bits tronqué rejeté");
  }
  {
    uint8_t d[] = {0x00};
    CHECK(!ble_parse_hr(d, 1, &h), "HR trop court rejeté");
  }


  {
    uint8_t d[] = {0x02, 0x0A, 0x00, 0x00, 0x04};
    CHECK(ble_parse_csc(d, 5, &c) && c.has_crank && c.crank_revs == 10 && c.crank_time == 1024, "CSC pedalier seul (5 octets)");
  }
  {
    uint8_t d[] = {0x03, 1, 0, 0, 0, 2, 0, 0x0B, 0x00, 0x00, 0x06};
    CHECK(ble_parse_csc(d, 11, &c) && c.has_crank && c.crank_revs == 11 && c.crank_time == 1536, "CSC roue + pedalier (11 octets)");
  }
  {
    uint8_t d[] = {0x01, 1, 0, 0, 0, 2, 0};
    CHECK(ble_parse_csc(d, 7, &c) && !c.has_crank, "CSC roue seule : pas de cadence");
  }
  {
    uint8_t d[] = {0x02, 0x0A, 0x00};
    CHECK(!ble_parse_csc(d, 3, &c), "CSC pédalier tronqué rejeté");
  }

  cadence_calc_reset(&cc);
  CHECK(!cadence_calc_update(&cc, 10, 1000, &rpm), "cadence : 1er échantillon sans résultat");
  CHECK(cadence_calc_update(&cc, 11, 1512, &rpm) && fabsf(rpm - 120.0f) < 0.5f, "cadence : 1 tour en 512 ticks = 120 rpm");
  CHECK(cadence_calc_update(&cc, 12, 2126, &rpm) && fabsf(rpm - 100.0f) < 0.2f, "cadence : 1 tour en 614 ticks = 100 rpm");
  CHECK(!cadence_calc_update(&cc, 12, 2126, &rpm), "cadence : même évènement = pas de nouveau rpm");
  cadence_calc_reset(&cc);
  cadence_calc_update(&cc, 65535, 65000, &rpm);

  {
    uint16_t t2 = (uint16_t)(65000 + 600);
    CHECK(cadence_calc_update(&cc, 0, t2, &rpm) && fabsf(rpm - 102.4f) < 0.5f, "cadence : débordement des tours (65535->0) ET du temps");
  }

  cadence_calc_reset(&cc);
  cadence_calc_update(&cc, 5, 100, &rpm);
  CHECK(!cadence_calc_update(&cc, 6, 100 + 5000, &rpm), "cadence : démarrage après arrêt (>4s) ignoré");
  cadence_calc_reset(&cc);
  cadence_calc_update(&cc, 5, 100, &rpm);
  CHECK(!cadence_calc_update(&cc, 15, 100 + 100, &rpm), "cadence : valeur aberrante (>250 rpm) ignorée");

  printf("\n%s (%d échec)\n", fails ? "ECHEC GLOBAL" : "TOUS LES TESTS PASSENT", fails);
  
  return fails ? 1 : 0;
}
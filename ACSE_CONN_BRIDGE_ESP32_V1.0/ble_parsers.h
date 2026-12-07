#ifndef BLE_PARSERS_H
#define BLE_PARSERS_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#define CAD_MAX_RPM         250
#define CAD_RESTART_TICKS   4096

typedef struct{
  uint8_t   bpm;
  uint16_t  rr_ms;
  uint8_t   quality;
}hr_parsed_t;

static inline bool ble_parse_hr(const uint8_t *d, size_t len, hr_parsed_t *out)
{
  if(d == NULL || out == NULL || len < 2)
  {
    return false;
  }
  uint8_t flags = d[0];
  size_t idx = 1;
  uint16_t bpm16;

  if(flags & 0x01)
  {
    if(len < idx + 2)
    {
      return false;
    }
    bpm16 = (uint16_t)(d[idx] | (d[idx + 1] << 8));
    idx += 2;
  }
  else
  {
    bpm16 = d[idx];
    idx += 1;
  }
  
  if(flags & 0x08)
  {
    if(len < idx + 2)
    {
      return false;
    }
    idx += 2;
  }

  uint16_t rr_ms = 0;
  if(flags & 0x10)
  {
    uint16_t rr_raw = 0;
    bool have = false;
    while(idx + 2 <= len)
    {
      rr_raw = (uint16_t)(d[idx] | (d[idx + 1] << 8));
      idx += 2;
      have = true;
    }
    if(have)
    {
      rr_ms = (uint16_t)(((uint32_t)rr_raw * 1000UL) / 1024UL);
    }
  }
  bool contact_supportes = (flags & 0x04) != 0;
  bool contact_detected = (flags & 0x02) != 0;
  out->quality = (contact_supportes && !contact_detected) ? 1 : 2;
  out->bpm = (bpm16 > 255) ? 255 : (uint8_t)bpm16;
  out->rr_ms = rr_ms;
  return true;
}

typedef struct{
  bool has_crank;
  uint16_t crank_revs;
  uint16_t crank_time;
}csc_parsed_t;

static inline bool ble_parse_csc(const uint8_t *d, size_t len, csc_parsed_t *out)
{
  if(d == NULL || out == NULL || len < 1)
  {
    return false;
  }
  out->has_crank = false;
  out->crank_revs = 0;
  out->crank_time = 0;
  uint8_t flags = d[0];
  size_t idx = 1;

  if(flags & 0x01)
  {
    if(len < idx + 6)
    {
      return false;
    }
    idx += 6;
  }
  if(flags & 0x02)
  {
    if(len < idx + 4)
    {
      return false;
    }
    out->crank_revs = (uint16_t)(d[idx] | (d[idx + 1] << 8));
    out->crank_time = (uint16_t)(d[idx + 2] | (d[idx + 3] <<8));
    out->has_crank = true;
  }
  return true;
}

typedef struct{
  bool have_prev;
  uint16_t prev_revs;
  uint16_t prev_time;
}cadence_calc_t;

static inline void cadence_calc_reset(cadence_calc_t *c)
{
  c->have_prev = false;
  c->prev_revs = 0;
  c->prev_time = 0;
}

static inline bool cadence_calc_update(cadence_calc_t *c, uint16_t revs, uint16_t t, float *rpm)
{
  if(!c->have_prev)
  {
    c->prev_revs = revs;
    c->prev_time = t;
    c->have_prev = true;
    return false;
  }
  uint16_t dr = (uint16_t)(revs - c->prev_revs);
  uint16_t dt = (uint16_t)(t - c->prev_time);
  if(dr == 0)
  {
    return false;
  }
  c->prev_revs = revs;
  c->prev_time = t;
  if(dt == 0)
  {
    return false;
  }

  if(dt > CAD_RESTART_TICKS)
  {
    return false;
  }
  float v = (float)dr * 60.0f * 1024.0f / (float)dt;

  if(v > (float)CAD_MAX_RPM)
  {
    return false;
  }
  *rpm = v;

  return true;
}

#endif
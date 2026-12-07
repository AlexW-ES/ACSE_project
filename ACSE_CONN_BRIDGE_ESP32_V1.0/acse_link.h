#ifndef ACSE_LINK_H
#define ACSE_LINK_H

#include <Arduino.h>

#define ACSE_LINK_RX_PIN          16
#define ACSE_LINK_TX_PIN          17
#define ACSE_LINK_BAUD            115200
#define ACSE_LINK_TX_PERIOD_MS    250UL
#define ACSE_LINK_LOG_RX          1
#define ACSE_LINK_SILENCE_MS      3000UL
#define ACSE_LINK_RELAY_TO_PHONE  0

void acse_link_init(void);
void acse_link_poll(void);

#endif
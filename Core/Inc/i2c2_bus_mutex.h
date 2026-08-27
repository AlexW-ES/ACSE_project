/*
 * i2c2_bus_mutex.h
 *
 *  Created on: 26 Aug 2026
 *      Author: alexa
 */

#ifndef INC_I2C2_BUS_MUTEX_H_
#define INC_I2C2_BUS_MUTEX_H_

#include "cmsis_os2.h"

extern osMutexId_t i2c2_bus_mutex_handle;

void i2c2_bus_mutex_init(void);

#endif /* INC_I2C2_BUS_MUTEX_H_ */

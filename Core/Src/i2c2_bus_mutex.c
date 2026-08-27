/*
 * i2c2_bus_mutex.c
 *
 *  Created on: 26 Aug 2026
 *      Author: alexa
 */

#include "i2c2_bus_mutex.h"
#include "stm32h7xx.h"

osMutexId_t i2c2_bus_mutex_handle = NULL;

static const osMutexAttr_t i2c2_bus_mutex_attribute = { .name = "I2C2_Bus_Mutex"};

void i2c2_bus_mutex_init(void)
{
	i2c2_bus_mutex_handle = osMutexNew(&i2c2_bus_mutex_attribute);

	if(i2c2_bus_mutex_handle == NULL)
	{
		__disable_irq();
		while(1){}
	}
}


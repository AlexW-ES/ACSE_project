/*
 * comm_avg.h
 *
 *  Created on: 19 Nov 2026
 *      Author: alexa
 */

#ifndef INC_COMM_AVG_H_
#define INC_COMM_AVG_H_

#include <stdint.h>
#include <stdbool.h>

typedef struct{
	uint32_t sum;
	uint32_t count;
}comm_avg_t;

static inline void comm_avg_reset(comm_avg_t *a)
{
	a->sum = 0U;
	a->count = 0U;
}

static inline void comm_avg_add(comm_avg_t *a, uint8_t value)
{
	if(a->sum > (0xFFFFFFFFU - 255U))
	{
		return;
	}
	a->sum += value;
	a->count++;
}

static inline bool comm_avg_get(const comm_avg_t *a, uint8_t *out)
{
	if(a->count == 0U)
	{
		*out = 0U;
		return false;
	}

	*out = (uint8_t)((a->sum + (a->count / 2U)) / a->count);

	return true;
}

#endif /* INC_COMM_AVG_H_ */

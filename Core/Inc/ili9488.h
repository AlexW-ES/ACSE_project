/*
 * ili9488.h
 *
 *  Created on: 16 Jul 2026
 *      Author: alexa
 */

#ifndef INC_ILI9488_H_
#define INC_ILI9488_H_

#include "stm32h7xx_hal.h"
#include <stdint.h>

#define ILI9488_WIDTH	320
#define ILI9488_HEIGHT	480

void	ILI9488_Reset(void);
void	ILI9488_Init(void);

void	ILI9488_SetWindow(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2);
void	ILI9488_WritePixels(const uint16_t *pixels, uint32_t count);
void	ILI9488_FillColor(uint16_t color, uint32_t count);


#endif /* INC_ILI9488_H_ */

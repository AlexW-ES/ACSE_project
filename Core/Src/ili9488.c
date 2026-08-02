/*
 * ili9488.c
 *
 *  Created on: 16 Jul 2026
 *      Author: alexa
 */


#include "ili9488.h"
#include "stm32h7xx_hal.h"
#include "cmsis_os.h"

#define	LCD_CS_PORT		GPIOD
#define	LCD_CS_PIN		GPIO_PIN_7

#define	LCD_WR_PORT		GPIOD
#define	LCD_WR_PIN		GPIO_PIN_5

#define	LCD_RD_PORT		GPIOD
#define	LCD_RD_PIN		GPIO_PIN_4

#define	LCD_RS_PORT		GPIOE
#define	LCD_RS_PIN		GPIO_PIN_4

#define	LCD_RST_PORT	GPIOE
#define	LCD_RST_PIN		GPIO_PIN_11

#define	LCD_DB0_PORT	GPIOD
#define	LCD_DB0_PIN		GPIO_PIN_14

#define	LCD_DB1_PORT	GPIOD
#define	LCD_DB1_PIN		GPIO_PIN_15

#define	LCD_DB2_PORT	GPIOD
#define	LCD_DB2_PIN		GPIO_PIN_0

#define	LCD_DB3_PORT	GPIOD
#define	LCD_DB3_PIN		GPIO_PIN_1

#define	LCD_DB4_PORT	GPIOE
#define	LCD_DB4_PIN		GPIO_PIN_7

#define	LCD_DB5_PORT	GPIOE
#define	LCD_DB5_PIN		GPIO_PIN_8

#define	LCD_DB6_PORT	GPIOE
#define	LCD_DB6_PIN		GPIO_PIN_9

#define	LCD_DB7_PORT	GPIOE
#define	LCD_DB7_PIN		GPIO_PIN_10

#define	LCD_CS_LOW()	(LCD_CS_PORT->BSRR = (uint32_t)LCD_CS_PIN << 16)
#define LCD_CS_HIGH()	(LCD_CS_PORT->BSRR = LCD_CS_PIN)
#define	LCD_WR_LOW()	(LCD_WR_PORT->BSRR = (uint32_t)LCD_WR_PIN << 16)
#define LCD_WR_HIGH()	(LCD_WR_PORT->BSRR = LCD_WR_PIN)
#define LCD_RD_HIGH()	(LCD_RD_PORT->BSRR = LCD_RD_PIN)
#define	LCD_RS_CMD()	(LCD_RS_PORT->BSRR = (uint32_t)LCD_RS_PIN << 16)
#define LCD_RS_DATA()	(LCD_RS_PORT->BSRR = LCD_RS_PIN)
#define	LCD_RST_LOW()	(LCD_RST_PORT->BSRR = (uint32_t)LCD_RST_PIN << 16)
#define LCD_RST_HIGH()	(LCD_RST_PORT->BSRR = LCD_RST_PIN)

static inline void write_bus(uint8_t data)
{
	LCD_DB0_PORT->BSRR = (data & 0x01)
			? LCD_DB0_PIN
			: (uint32_t)LCD_DB0_PIN << 16;

	LCD_DB1_PORT->BSRR = (data & 0x02)
				? LCD_DB1_PIN
				: (uint32_t)LCD_DB1_PIN << 16;

	LCD_DB2_PORT->BSRR = (data & 0x04)
				? LCD_DB2_PIN
				: (uint32_t)LCD_DB2_PIN << 16;

	LCD_DB3_PORT->BSRR = (data & 0x08)
				? LCD_DB3_PIN
				: (uint32_t)LCD_DB3_PIN << 16;

	LCD_DB4_PORT->BSRR = (data & 0x10)
				? LCD_DB4_PIN
				: (uint32_t)LCD_DB4_PIN << 16;

	LCD_DB5_PORT->BSRR = (data & 0x20)
				? LCD_DB5_PIN
				: (uint32_t)LCD_DB5_PIN << 16;

	LCD_DB6_PORT->BSRR = (data & 0x40)
				? LCD_DB6_PIN
				: (uint32_t)LCD_DB6_PIN << 16;

	LCD_DB7_PORT->BSRR = (data & 0x80)
				? LCD_DB7_PIN
				: (uint32_t)LCD_DB7_PIN << 16;
}

static void write_cmd(uint8_t cmd)
{
	LCD_CS_LOW();
	LCD_RS_CMD();
	__NOP();__NOP();
	write_bus(cmd);
	__NOP();__NOP();
	LCD_WR_LOW();
	__NOP();__NOP();
	LCD_WR_HIGH();
	__NOP();__NOP();
	LCD_CS_HIGH();
}

static void write_data(uint8_t data)
{
	LCD_CS_LOW();
	LCD_RS_DATA();
	__NOP();__NOP();
	write_bus(data);
	__NOP();__NOP();
	LCD_WR_LOW();
	__NOP();__NOP();
	LCD_WR_HIGH();
	__NOP();__NOP();
	LCD_CS_HIGH();
}

static void write_cmd_data(uint8_t cmd, uint8_t *data, uint8_t len)
{
	write_cmd(cmd);
	for(uint8_t i = 0; i < len; i++)
	{
		write_data(data[i]);
	}
}

void ILI9488_Reset(void)
{
	LCD_RST_HIGH();
	osDelay(5);
	LCD_RST_LOW();
	osDelay(20);
	LCD_RST_HIGH();
	osDelay(150);
}

void ILI9488_Init(void)
{
	LCD_CS_HIGH();
	LCD_RD_HIGH();
	LCD_WR_HIGH();

	ILI9488_Reset();

	write_cmd(0x11);
	osDelay(120);

	{
		uint8_t d[] = {0x17, 0x15};
		write_cmd_data(0xC0, d, 2);
	}

	{
		uint8_t d[] = {0x41};
		write_cmd_data(0xC1, d, 1);
	}

	{
		uint8_t d[] = {0x44};
		write_cmd_data(0xC2, d, 1);
	}

	{
		uint8_t d[] = {0x00, 0x12, 0x80};
		write_cmd_data(0xC5, d, 3);
	}

	{
		uint8_t d[] = {0x58};
		write_cmd_data(0x36, d, 1);
	}

	write_cmd(0x21);

	{
		uint8_t d[] = {0x55};
		write_cmd_data(0x3A, d, 1);
	}

	{
		uint8_t d[] = {0x00};
		write_cmd_data(0xB0, d, 1);
	}

	{
		uint8_t d[] = {0xA0};
		write_cmd_data(0xB1, d, 1);
	}

	{
		uint8_t d[] = {0x02};
		write_cmd_data(0xB4, d, 1);
	}

	{
	    uint8_t d[] = {
	        0x02,
	        0x02,
	        0x00,
	        0x04
	    };
	    write_cmd_data(0xB5, d, 4);
	}

	{
		uint8_t d[] = {0x02, 0x02};
		write_cmd_data(0xB6, d, 2);
	}

	{
		uint8_t d[] = {0x00, 0x04, 0x0E, 0x08, 0x17,
						0x0A, 0x40, 0x79, 0x4D, 0x07,
						0x0E, 0x0A, 0x1A, 0x1D,0x0F};
		write_cmd_data(0xE0, d, 15);
	}

	{
		uint8_t d[] = {0x00, 0x1B, 0x1F, 0x02, 0x10,
						0x05, 0x32, 0x34, 0x43, 0x02,
						0x0A, 0x09, 0x33, 0x37, 0x0F};
		write_cmd_data(0xE1, d, 15);
	}

	write_cmd(0x29);
	osDelay(20);

	ILI9488_SetWindow(0, 0, ILI9488_WIDTH - 1, ILI9488_HEIGHT-1);
	ILI9488_FillColor(0x0000, (uint32_t)ILI9488_WIDTH*ILI9488_HEIGHT);
}

void ILI9488_SetWindow(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2)
{
	{
		uint8_t d[] = {
				(uint8_t)(x1 >> 8),
				(uint8_t)(x1 & 0xFF),
				(uint8_t)(x2 >> 8),
				(uint8_t)(x2 & 0xFF)
		};
		write_cmd_data(0x2A, d, 4);
	}

	{
		uint8_t d[] = {
				(uint8_t)(y1 >> 8),
				(uint8_t)(y1 & 0xFF),
				(uint8_t)(y2 >> 8),
				(uint8_t)(y2 & 0xFF)
		};
		write_cmd_data(0x2B, d, 4);
	}

	write_cmd(0x2C);

	__NOP();__NOP();
}

void ILI9488_WritePixels(const uint16_t *pixels, uint32_t count)
{
	LCD_CS_LOW();
	LCD_RS_DATA();

	for(uint32_t i = 0; i < count; i++)
	{
		uint16_t color = pixels[i];

		write_bus((uint8_t)(color >> 8));
		__NOP();__NOP();
		LCD_WR_LOW();
		__NOP();__NOP();
		LCD_WR_HIGH();
		__NOP();__NOP();

		write_bus((uint8_t)(color & 0xFF));
		__NOP();__NOP();
		LCD_WR_LOW();
		__NOP();__NOP();
		LCD_WR_HIGH();
		__NOP();__NOP();
	}

	LCD_CS_HIGH();
}

void ILI9488_FillColor(uint16_t color, uint32_t count)
{
	uint8_t hi = (color >> 8);
	uint8_t lo = (color & 0xFF);

	LCD_CS_LOW();
	LCD_RS_DATA();

	for(uint32_t i = 0; i < count; i++)
	{
		write_bus(hi);
		__NOP();__NOP();
		LCD_WR_LOW();
		__NOP();__NOP();
		LCD_WR_HIGH();
		__NOP();__NOP();

		write_bus(lo);
		__NOP();__NOP();
		LCD_WR_LOW();
		__NOP();__NOP();
		LCD_WR_HIGH();
		__NOP();__NOP();
	}

	LCD_CS_HIGH();
}

#ifndef BOARD_H
#define BOARD_H

#include <stdint.h>

#define DISPLAY_SPI_HOST    SPI2_HOST

#define SCL_GPIO 21
#define SDA_GPIO 8

#define BOARD_SPI_CLK 6
#define BOARD_SPI_DATA0 2
#define BOARD_SPI_DATA1 7
#define BOARD_SPI_DATA2 5
#define BOARD_SPI_DATA3 4

#define LVGL_BUFFER 466*22*3

#define LCD_H_RES 466
#define LCD_V_RES 466

#define LCD_BIT_PER_PIXEL 24

#define BATTERY_ASK_PERIOD_MS 5000

#define MS_TO_US(ms) ((ms) * 1000)

static uint16_t vbus;
static int16_t ibus;
static uint16_t vbat;
static int16_t ibat;

void board_init(void);

#endif

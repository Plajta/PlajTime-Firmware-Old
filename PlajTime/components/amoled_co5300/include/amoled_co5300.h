#ifndef AMOLED_CO5300_H
#define AMOLED_CO5300_H

#include "driver/i2c_types.h"
#include "driver/spi_master.h"
#include "misc/lv_area.h"
#include "misc/lv_types.h"

#define LCD_SPI_HOST    SPI2_HOST // must be imported from spiinit.h or something like that
#define LCD_H_RES   466
#define LCD_V_RES   466
#define LCD_PIN_CS            (GPIO_NUM_10)
#define LVGL_BUFFER 466*22*3
extern spi_device_handle_t spi_lcd_handle;
void init_CO5300(i2c_master_dev_handle_t i2c);
void Fill_Display_24bit_Optimized(uint32_t color);
void FlushBuff_CO5300(uint8_t* buff, int32_t x1, int32_t x2, int32_t y1, int32_t y2, size_t buff_size);
void Flush_CO5300_cb(lv_display_t * display, const lv_area_t * area, uint8_t * px_map);
#endif

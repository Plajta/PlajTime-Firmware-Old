#ifndef AMOLED_CO5300_H
#define AMOLED_CO5300_H

#include "driver/spi_master.h"
#include "misc/lv_area.h"
#include "misc/lv_types.h"

extern spi_device_handle_t spi_lcd_handle;

#define AMOLED_SPI_CS 10
#define DISPLAY_SPI_HOST    SPI2_HOST

esp_err_t display_minimal_init(void);
esp_err_t display_full_init(void);
esp_err_t display_set_draw_zone(uint16_t Xstart, uint16_t Xend, uint16_t Ystart, uint16_t Yend);
esp_err_t display_send_pixels(uint8_t* data, size_t data_len);
esp_err_t display_sleep(void);
esp_err_t display_wakeup(void);
esp_err_t display_set_brightness(uint8_t brightness);
esp_err_t display_get_brightness(uint8_t *brightness);
esp_err_t display_set_all_pixels_on_mode(void);
esp_err_t display_set_normal_mode(void);

esp_err_t display_enable_hbm(void);
esp_err_t display_disable_hbm(void);

void display_flush_cb(lv_display_t * display, const lv_area_t * area, uint8_t * px_map);
void display_rounder_event_cb(lv_event_t * e);
#endif

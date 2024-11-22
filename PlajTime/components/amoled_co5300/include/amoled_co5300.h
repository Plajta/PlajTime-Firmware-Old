#ifndef AMOLED_CO5300_H
#define AMOLED_CO5300_H

#include "driver/spi_master.h"
#include "misc/lv_area.h"
#include "misc/lv_types.h"

extern spi_device_handle_t spi_lcd_handle;

struct InitCommand {
    uint8_t* data;
    size_t data_len_bytes;
    TickType_t delay_after_ms;
};

static const struct InitCommand init_commands[] = {
    {(uint8_t[]){0xFE, 0x00}, 2, 0}, // Switch the Manufacture Command Pages and User Commands sets
    {(uint8_t[]){0xC4, 0x80}, 2, 0}, // SPI write SRAM control
    {(uint8_t[]){0x3A, 0x77}, 2, 0}, // Pixel format
    {(uint8_t[]){0x35, 0x00}, 2, 0}, // Tering efect on
    {(uint8_t[]){0x53, 0x20}, 2, 0}, // Brightness Control Block On/Off. idk what it is
    {(uint8_t[]){0x51, 0x00}, 2, 0}, // Write Display Brightness
    {(uint8_t[]){0x63, 0xFF}, 2, 0}, // Adjust HBM mode brightness value.
    {(uint8_t[]){0x2A, 0x00, 0x08, 0x01, 0xD9}, 5, 0}, // Set display size
    {(uint8_t[]){0x2B, 0x00, 0x00, 0x01, 0xD1}, 5, 0}, // Set display size
    {(uint8_t[]){0x36, 0b00001000}, 2, 0}, // Set memory access to BGR
    {(uint8_t[]){0x11}, 1, 120}, // Sleep out
    {(uint8_t[]){0x29}, 1, 0}, // Display on
    {(uint8_t[]){0x51, 0x66}, 2, 0}, // Write Display Brightness

};
void init_CO5300(void);
void display_flush_cb(lv_display_t * display, const lv_area_t * area, uint8_t * px_map);
#endif

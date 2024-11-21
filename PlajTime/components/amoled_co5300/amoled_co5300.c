#include "amoled_co5300.h"
#include "display/lv_display.h"
#include "driver/i2c_master.h"
#include "esp_log.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <sys/types.h>
#include "amoled_co5300.h"

static const char *TAG = "CO5300";

spi_device_handle_t spi_lcd_handle;


void add_spi_CO5300_dev(spi_device_handle_t *spi_lcd_handle) {
    spi_device_interface_config_t lcd_interface_conf = {
        .spics_io_num = LCD_PIN_CS,          // Chip Select pin
        .clock_speed_hz = 80 * 1000 * 1000, // 80 MHz clock
        .mode = 0,                          // SPI mode 0
        .queue_size = 1,                    // Transaction queue size
        .flags = SPI_DEVICE_NO_DUMMY | SPI_DEVICE_HALFDUPLEX // Config flags
    };
    ESP_ERROR_CHECK(spi_bus_add_device(LCD_SPI_HOST, &lcd_interface_conf, spi_lcd_handle));

}

void lsdWriteCMD(int argc, uint8_t *argv) {
    if (argc < 1) {
        return;
    }
    size_t tx_len = 4 + (argc - 1);
    uint8_t tx_buffer[tx_len];
    tx_buffer[0] = 0x02;
    tx_buffer[1] = 0x00;
    tx_buffer[2] = argv[0];
    tx_buffer[3] = 0x00;
    for (int i = 1; i < argc; i++) {
        tx_buffer[3 + i] = argv[i];
    }
    spi_transaction_t t = {
        .length = tx_len * 8,
        .tx_buffer = tx_buffer,
    };
    ESP_ERROR_CHECK(spi_device_polling_transmit(spi_lcd_handle, &t));
}

void init_CO5300(i2c_master_dev_handle_t i2c)
{
    add_spi_CO5300_dev(&spi_lcd_handle);
    uint8_t reset_high[] = {0b00000001, 0b00000010};
    uint8_t reset_low[] = {0b00000001, 0b00000000};
    ESP_ERROR_CHECK(i2c_master_transmit(i2c, reset_low, 2, -1));
    vTaskDelay(pdMS_TO_TICKS(200));
    ESP_ERROR_CHECK(i2c_master_transmit(i2c, reset_high, 2, -1));
    vTaskDelay(pdMS_TO_TICKS(100));
    ESP_ERROR_CHECK(i2c_master_transmit(i2c, reset_low, 2, -1));
    vTaskDelay(pdMS_TO_TICKS(200));
    ESP_ERROR_CHECK(i2c_master_transmit(i2c, reset_high, 2, -1));
    vTaskDelay(pdMS_TO_TICKS(50));

    lsdWriteCMD(2, (uint8_t[]){0xFE, 0x00}); // Switch the Manufacture Command Pages and User Commands sets
    lsdWriteCMD(2, (uint8_t[]){0xC4, 0x80}); // SPI write SRAM control
    lsdWriteCMD(2, (uint8_t[]){0x3A, 0x77}); // Pixel format
    lsdWriteCMD(2, (uint8_t[]){0x35, 0x00}); // Tering efect on
    lsdWriteCMD(2, (uint8_t[]){0x53, 0x20}); // Brightness Control Block On/Off. idk what it is
    lsdWriteCMD(2, (uint8_t[]){0x51, 0x00}); // Write Display Brightness
    lsdWriteCMD(2, (uint8_t[]){0x63, 0xFF}); // Adjust HBM mode brightness value.
    lsdWriteCMD(5, (uint8_t[]){0x2A, 0x00, 0x08, 0x01, 0xD9});  // Set column start adress idk why it in init
    lsdWriteCMD(5, (uint8_t[]){0x2B, 0x00, 0x00, 0x01, 0xD1});  // Set column row adress
    lsdWriteCMD(2, (uint8_t[]){0x36, 0b00001000}); // Set memory access to BGR
    lsdWriteCMD(1, (uint8_t[]){0x11}); // Sleep out
    vTaskDelay(pdMS_TO_TICKS(120));
    lsdWriteCMD(1, (uint8_t[]){0x29}); // Display on
    lsdWriteCMD(2, (uint8_t[]){0x51, 0x66});  // Write Display Brightness

    ESP_LOGI(TAG, "INIT DONE!");
}


void AMOLED_Block_Write(uint16_t Xstart, uint16_t Xend, uint16_t Ystart, uint16_t Yend){
	Xstart=Xstart+0x06;
	Xend=Xend+0x06;
	lsdWriteCMD(5, (uint8_t[]){0x2A, Xstart>>8, Xstart&0xff, Xend>>8, Xend&0xff}); //Set Column Start Address
	lsdWriteCMD(5, (uint8_t[]){0x2B, Ystart>>8, Ystart&0xff, Yend>>8, Yend&0xff}); //Set Row Start Address
	lsdWriteCMD(1, (uint8_t[]){0x2C});//Memory Write
}

void Fill_Display_24bit_Optimized(uint32_t color) {
    AMOLED_Block_Write(0, LCD_H_RES, 0, LCD_V_RES);
    int buffside = 32;
    //write start
    spi_transaction_t t;
    memset(&t, 0, sizeof(t));
    uint8_t start_command[] = {0x02, 0x00, 0x2C, 0x00};
    t.length = sizeof(start_command) * 8;
    t.tx_buffer = start_command;
    t.flags = SPI_TRANS_CS_KEEP_ACTIVE;

    spi_device_acquire_bus(spi_lcd_handle, portMAX_DELAY);

    ESP_ERROR_CHECK(spi_device_polling_transmit(spi_lcd_handle, &t));
    //send colors
    uint8_t color_data[3] = { color >> 16, color >> 8, color };
    const int buffer_size = buffside*buffside*3;
    uint8_t tx_buffer[buffer_size];
    for (int i = 0; i < buffer_size; i += 3) {
        memcpy(&tx_buffer[i], color_data, 3);
    }
    t.tx_buffer = tx_buffer;
    t.length = buffer_size * 8;
    t.flags = SPI_TRANS_CS_KEEP_ACTIVE;
    for (int i = 0; i < 15*15; i++) {
            ESP_ERROR_CHECK(spi_device_polling_transmit(spi_lcd_handle, &t));
    }
    // Release CS line
    spi_device_release_bus(spi_lcd_handle);
    ESP_LOGI(TAG, "FILL DONE Optimased!");
}

void FlushBuff_CO5300(uint8_t* buff, int32_t x1, int32_t x2, int32_t y1, int32_t y2, size_t buff_size) {
    // Set the block to write
    AMOLED_Block_Write(x1, x2, y1, y2);

    // Initialize the SPI transaction
    spi_transaction_t t;
    memset(&t, 0, sizeof(t));

    // Start command
    uint8_t start_command[] = {0x02, 0x00, 0x2C, 0x00};
    t.length = sizeof(start_command) * 8;
    t.tx_buffer = start_command;
    t.flags = SPI_TRANS_CS_KEEP_ACTIVE;

    // Acquire the SPI bus and transmit the start command
    spi_device_acquire_bus(spi_lcd_handle, portMAX_DELAY);
    ESP_ERROR_CHECK(spi_device_polling_transmit(spi_lcd_handle, &t));

    // Transmit the buffer
    t.tx_buffer = buff;
    t.length = buff_size * 8; // Use the correct size of the buffer
    t.flags = SPI_TRANS_CS_KEEP_ACTIVE;
    ESP_ERROR_CHECK(spi_device_polling_transmit(spi_lcd_handle, &t));

    // Release the SPI bus
    spi_device_release_bus(spi_lcd_handle);
}


void Flush_CO5300_cb(lv_display_t * display, const lv_area_t * area, uint8_t * px_map){
    AMOLED_Block_Write(area->x1, area->x2, area->y1, area->y2);
    spi_transaction_t t;
    memset(&t, 0, sizeof(t));
    uint8_t start_command[] = {0x02, 0x00, 0x2C, 0x00};
    t.length = sizeof(start_command) * 8;
    t.tx_buffer = start_command;
    t.flags = SPI_TRANS_CS_KEEP_ACTIVE;
    spi_device_acquire_bus(spi_lcd_handle, portMAX_DELAY);
    ESP_ERROR_CHECK(spi_device_polling_transmit(spi_lcd_handle, &t));
    t.tx_buffer = px_map;
    t.length = LVGL_BUFFER * 8;
    t.flags = SPI_TRANS_CS_KEEP_ACTIVE;
    ESP_ERROR_CHECK(spi_device_polling_transmit(spi_lcd_handle, &t));
    spi_device_release_bus(spi_lcd_handle);
    lv_display_flush_ready(display);
    ESP_LOGI(TAG, "flushed! X: %"PRIu32" -> %"PRIu32", Y: %"PRIu32" -> %"PRIu32"", area->x1, area->x2, area->y1, area->y2);
}

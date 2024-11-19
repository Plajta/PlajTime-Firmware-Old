#include "amoled_co5300.h"
#include "driver/i2c_master.h"
#include "esp_log.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <sys/types.h>
#include "amoled_co5300.h"

static const char *TAG = "CO5300";

spi_device_handle_t add_spi_CO5300_dev() {
    spi_device_interface_config_t lcd_interface_conf = {
        .spics_io_num = LCD_PIN_CS,          // Chip Select pin
        .clock_speed_hz = 80 * 1000 * 1000, // 80 MHz clock
        .mode = 0,                          // SPI mode 0
        .queue_size = 1,                    // Transaction queue size
        .flags = SPI_DEVICE_NO_DUMMY | SPI_DEVICE_HALFDUPLEX // Config flags
    };

    spi_device_handle_t spi_lcd_handle;
    ESP_ERROR_CHECK(spi_bus_add_device(LCD_SPI_HOST, &lcd_interface_conf, &spi_lcd_handle));

    return spi_lcd_handle;
}

void lsdWriteCMD(spi_device_handle_t spi, int argc, uint8_t *argv) {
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
    ESP_ERROR_CHECK(spi_device_polling_transmit(spi, &t));
}

spi_device_handle_t init_CO5300(i2c_master_dev_handle_t i2c)
{
    spi_device_handle_t spi_lcd_handle = add_spi_CO5300_dev();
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

    lsdWriteCMD(spi_lcd_handle, 2, (uint8_t[]){0xFE, 0x00}); // Switch the Manufacture Command Pages and User Commands sets
    lsdWriteCMD(spi_lcd_handle, 2, (uint8_t[]){0xC4, 0x80}); // SPI write SRAM control
    lsdWriteCMD(spi_lcd_handle, 2, (uint8_t[]){0x3A, 0x77}); // Pixel format
    lsdWriteCMD(spi_lcd_handle, 2, (uint8_t[]){0x35, 0x00}); // Tering efect on
    lsdWriteCMD(spi_lcd_handle, 2, (uint8_t[]){0x53, 0x20}); // Brightness Control Block On/Off. idk what it is
    lsdWriteCMD(spi_lcd_handle, 2, (uint8_t[]){0x51, 0x00}); // Write Display Brightness
    lsdWriteCMD(spi_lcd_handle, 2, (uint8_t[]){0x63, 0xFF}); // Adjust HBM mode brightness value.
    lsdWriteCMD(spi_lcd_handle, 5, (uint8_t[]){0x2A, 0x00, 0x08, 0x01, 0xD9});  // Set column start adress idk why it in init
    lsdWriteCMD(spi_lcd_handle, 5, (uint8_t[]){0x2B, 0x00, 0x00, 0x01, 0xD1});  // Set column row adress
    lsdWriteCMD(spi_lcd_handle, 1, (uint8_t[]){0x11}); // Sleep out
    vTaskDelay(pdMS_TO_TICKS(120));
    lsdWriteCMD(spi_lcd_handle, 1, (uint8_t[]){0x29}); // Display on
    lsdWriteCMD(spi_lcd_handle, 2, (uint8_t[]){0x51, 0x66});  // Write Display Brightness

    ESP_LOGI(TAG, "INIT DONE!");
    return spi_lcd_handle;
}


void AMOLED_Block_Write(spi_device_handle_t spi, uint16_t Xstart, uint16_t Xend, uint16_t Ystart, uint16_t Yend){
	Xstart=Xstart+0x08;
	Xend=Xend+0x08;
	lsdWriteCMD(spi, 5, (uint8_t[]){0x2A, Xstart>>8, Xstart&0xff, Xend>>8, Xend&0xff}); //Set Column Start Address
	lsdWriteCMD(spi, 5, (uint8_t[]){0x2B, Ystart>>8, Ystart&0xff, Yend>>8, Yend&0xff}); //Set Row Start Address
	lsdWriteCMD(spi, 1, (uint8_t[]){0x2C});//Memory Write
}


void lsdSend(spi_device_handle_t spi, const uint8_t buf, bool keep_cs_active){
    spi_transaction_t t;
    memset(&t, 0, sizeof(t));
    t.length = 8;
    t.tx_buffer = &buf;
    if (keep_cs_active) {
        t.flags = SPI_TRANS_CS_KEEP_ACTIVE;   //Keep CS active after data transfer
    }
    ESP_ERROR_CHECK(spi_device_polling_transmit(spi, &t));
}



void Fill_Display_24bit(spi_device_handle_t spi, uint32_t color) {
    // Define the memory write area with AMOLED_Block_Write
    AMOLED_Block_Write(spi, 0, LCD_H_RES - 1, 0, LCD_V_RES - 1);

    // Start the memory write command
    spi_transaction_t t;
    memset(&t, 0, sizeof(t));
    uint8_t start_command[] = {0x02, 0x00, 0x2C, 0x00};  // Memory write command

    // Start transaction with command
    t.length = sizeof(start_command) * 8;  // Length in bits
    t.tx_buffer = start_command;
    t.flags = SPI_TRANS_CS_KEEP_ACTIVE;  // Keep CS active after data transfer

    spi_device_acquire_bus(spi, portMAX_DELAY);


    ESP_ERROR_CHECK(spi_device_polling_transmit(spi, &t));

    // Prepare color data in RGB format
    uint8_t color_data[3];
    color_data[0] = color >> 16;  // Red
    color_data[1] = color >> 8;   // Green
    color_data[2] = color;        // Blue

    // Set up for pixel fill with 24-bit color
    t.length = 8*sizeof(color_data);  // 3 bytes = 24 bits
    t.tx_buffer = color_data;

    for (int y = 0; y < LCD_V_RES; y++) {
        for (int x = 0; x < LCD_H_RES; x++) {
            ESP_ERROR_CHECK(spi_device_polling_transmit(spi, &t));
        }
    }

    // Release CS line
    spi_device_release_bus(spi);
    ESP_LOGI(TAG, "FILL DONE!");
    int frequency = 0;
    spi_device_get_actual_freq(spi, &frequency);
    ESP_LOGI(TAG, "Frequency: %i MHz", frequency/1000);
}

void Fill_Display_24bit_Optimized(spi_device_handle_t spi, uint32_t color) {
    AMOLED_Block_Write(spi, 0, LCD_H_RES, 0, LCD_V_RES);
    //write start
    spi_transaction_t t;
    memset(&t, 0, sizeof(t));
    uint8_t start_command[] = {0x02, 0x00, 0x2C, 0x00};
    t.length = sizeof(start_command) * 8;
    t.tx_buffer = start_command;
    t.flags = SPI_TRANS_CS_KEEP_ACTIVE;

    spi_device_acquire_bus(spi, portMAX_DELAY);

    ESP_ERROR_CHECK(spi_device_polling_transmit(spi, &t));
    //send colors
    uint8_t color_data[3] = { color >> 16, color >> 8, color };
    const int buffer_size = 32*32*3;
    uint8_t tx_buffer[buffer_size];
    for (int i = 0; i < buffer_size; i += 3) {
        memcpy(&tx_buffer[i], color_data, 3);
    }
    t.tx_buffer = tx_buffer;
    t.length = buffer_size * 8;
    t.flags = SPI_TRANS_CS_KEEP_ACTIVE;
    for (int i = 0; i < 15*15; i++) {
            ESP_ERROR_CHECK(spi_device_polling_transmit(spi, &t));
    }
    // Release CS line
    spi_device_release_bus(spi);
    // ESP_LOGI(TAG, "FILL DONE Optimased!");
}

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/spi_common.h"
#include "driver/spi_master.h"
#include "esp_log.h"
#include "driver/gpio.h"
#include <math.h>
#include <stdbool.h>
#include <string.h>
#include <sys/types.h>

static const char *TAG = "PlajTime";

#define LCD_SPI_HOST    SPI2_HOST

#define LCD_PIN_CS            (GPIO_NUM_10)
#define LCD_PIN_CLK           (GPIO_NUM_6)
#define LCD_PIN_DATA0         (GPIO_NUM_7)
#define LCD_PIN_DATA1         (GPIO_NUM_2)
#define LCD_PIN_DATA2         (GPIO_NUM_5)
#define LCD_PIN_DATA3         (GPIO_NUM_4)
#define LCD_PIN_RST           (GPIO_NUM_3) //ADC input but now mee ned test and do not fire

#define LCD_H_RES   466
#define LCD_V_RES   466

#define LCD_BIT_PER_PIXEL   (24)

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

void lsdSend(spi_device_handle_t spi, const uint8_t buf, bool keep_cs_active)
{
    spi_transaction_t t;
    memset(&t, 0, sizeof(t));
    t.length = 8;
    t.tx_buffer = &buf;
    if (keep_cs_active) {
        t.flags = SPI_TRANS_CS_KEEP_ACTIVE;   //Keep CS active after data transfer
    }
    ESP_ERROR_CHECK(spi_device_polling_transmit(spi, &t));
}

void initResetPin(){
    gpio_reset_pin(LCD_PIN_RST);
    gpio_set_direction(LCD_PIN_RST, GPIO_MODE_OUTPUT);
}

void initLSD(spi_device_handle_t spi) {
    // hw reset
    initResetPin();
    gpio_set_level(LCD_PIN_RST, 0);
    vTaskDelay(pdMS_TO_TICKS(200));
    gpio_set_level(LCD_PIN_RST, 1);
    vTaskDelay(pdMS_TO_TICKS(100));
    gpio_set_level(LCD_PIN_RST, 0);
    vTaskDelay(pdMS_TO_TICKS(200));
    gpio_set_level(LCD_PIN_RST, 1);
    vTaskDelay(pdMS_TO_TICKS(50));

    lsdWriteCMD(spi, 2, (uint8_t[]){0xFE, 0x00}); // Switch the Manufacture Command Pages and User Commands sets
    lsdWriteCMD(spi, 2, (uint8_t[]){0xC4, 0x80}); // SPI write SRAM control
    lsdWriteCMD(spi, 2, (uint8_t[]){0x3A, 0x77}); // Pixel format
    lsdWriteCMD(spi, 2, (uint8_t[]){0x35, 0x00}); // Tering efect on
    lsdWriteCMD(spi, 2, (uint8_t[]){0x53, 0x20}); // Brightness Control Block On/Off. idk what it is
    lsdWriteCMD(spi, 2, (uint8_t[]){0x51, 0x00}); // Write Display Brightness
    lsdWriteCMD(spi, 2, (uint8_t[]){0x63, 0xFF}); // Adjust HBM mode brightness value.
    lsdWriteCMD(spi, 5, (uint8_t[]){0x2A, 0x00, 0x08, 0x01, 0xD9});  // Set column start adress idk why it in init
    lsdWriteCMD(spi, 5, (uint8_t[]){0x2B, 0x00, 0x00, 0x01, 0xD1});  // Set column row adress
    lsdWriteCMD(spi, 1, (uint8_t[]){0x11}); // Sleep out
    vTaskDelay(pdMS_TO_TICKS(120));
    lsdWriteCMD(spi, 1, (uint8_t[]){0x29}); // Display on
    lsdWriteCMD(spi, 2, (uint8_t[]){0x51, 0xFF});  // Write Display Brightness

    ESP_LOGI(TAG, "INIT DONE!");
}

void AMOLED_Block_Write(spi_device_handle_t spi, uint16_t Xstart, uint16_t Xend, uint16_t Ystart, uint16_t Yend){
	Xstart=Xstart+0x08;
	Xend=Xend+0x08;
	lsdWriteCMD(spi, 5, (uint8_t[]){0x2A, Xstart>>8, Xstart&0xff, Xend>>8, Xend&0xff}); //Set Column Start Address
	lsdWriteCMD(spi, 5, (uint8_t[]){0x2B, Ystart>>8, Ystart&0xff, Yend>>8, Yend&0xff}); //Set Row Start Address
	lsdWriteCMD(spi, 1, (uint8_t[]){0x2C});//Memory Write
}

bool inOnCircle(int i, float radius){
    static bool whats2write[15*15];
    static bool saved = false;
    radius = radius/15;
    if (!saved){
        for (int j = 0; j<15*15; j++){
            int g = i/15.0;
            int y = floor(g);
            int x = g - y;
            whats2write[i] = ((radius*radius) < (x*x + y*y));
            ESP_LOGI(TAG, "Canculated! circle params");
        }
        saved = true;
    }
    return whats2write[i];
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
    const int buffer_size = 40*32*3;
    uint8_t tx_buffer[buffer_size];
    for (int i = 0; i < buffer_size; i += 3) {
        memcpy(&tx_buffer[i], color_data, 3);
    }
    t.tx_buffer = tx_buffer;
    t.length = buffer_size * 8;
    t.flags = SPI_TRANS_CS_KEEP_ACTIVE;
    for (int i = 0; i < 12*15; i++) {
            ESP_ERROR_CHECK(spi_device_polling_transmit(spi, &t));
    }
    // Release CS line
    spi_device_release_bus(spi);
    ESP_LOGI(TAG, "FILL DONE Optimased!");
}


void Fill_Display_24bit_Optimized2(spi_device_handle_t spi, uint32_t color) {
    for (int j = 0; j<15; j++){
        int end_y = j*15;
        if(end_y<LCD_V_RES){
            AMOLED_Block_Write(spi, 0, LCD_H_RES, 0, end_y);
        }else {
            AMOLED_Block_Write(spi, 0, LCD_H_RES, 0, LCD_V_RES);
        }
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
        ESP_ERROR_CHECK(spi_device_polling_transmit(spi, &t));
        // Release CS line
        spi_device_release_bus(spi);
    }
    ESP_LOGI(TAG, "FILL DONE Optimased2S!");
}



void app_main() {
    spi_bus_config_t lcd_bus_conf = {
        .sclk_io_num = LCD_PIN_CLK,
        .data0_io_num = LCD_PIN_DATA0,
        .data1_io_num = LCD_PIN_DATA1,
        .data2_io_num = LCD_PIN_DATA2,
        .data3_io_num = LCD_PIN_DATA3,
        .max_transfer_sz = LCD_H_RES * LCD_V_RES * LCD_BIT_PER_PIXEL / 8,
    };
    ESP_ERROR_CHECK(spi_bus_initialize(LCD_SPI_HOST, &lcd_bus_conf, SPI_DMA_CH_AUTO));
    ESP_LOGI(TAG, "Spi bus inited!");
    spi_device_interface_config_t lcd_interface_conf = {
        .spics_io_num = LCD_PIN_CS,
        .clock_speed_hz = 80000000,
        .mode = 0,
        .queue_size = 1,
        .flags = SPI_DEVICE_NO_DUMMY | SPI_DEVICE_HALFDUPLEX,
    };
    spi_device_handle_t spi_lcd_handle;
    ESP_ERROR_CHECK(spi_bus_add_device(LCD_SPI_HOST, &lcd_interface_conf, &spi_lcd_handle));
    ESP_LOGI(TAG, "Spi device added!");



    // initLSD(spi_lcd_handle);
    // Fill_Display_24bit(spi_lcd_handle, 0xFF00FF);
    // while (1) {
    //     Fill_Display_24bit(spi_lcd_handle, 0xFF0000);
    //     Fill_Display_24bit(spi_lcd_handle, 0x0000FF);
    //     Fill_Display_24bit(spi_lcd_handle, 0x00FF00);
    // }
}

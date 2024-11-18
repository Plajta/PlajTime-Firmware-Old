#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/spi_common.h"
#include "driver/spi_master.h"
#include "driver/i2c_master.h"
#include "esp_log.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <sys/types.h>
#include "amoled_co5300.h"
static const char *TAG = "PlajTime";

#define LCD_SPI_HOST    SPI2_HOST

#define LCD_PIN_CS            (GPIO_NUM_10)
#define LCD_PIN_CLK           (GPIO_NUM_6)
#define LCD_PIN_DATA0         (GPIO_NUM_2)
#define LCD_PIN_DATA1         (GPIO_NUM_7)
#define LCD_PIN_DATA2         (GPIO_NUM_5)
#define LCD_PIN_DATA3         (GPIO_NUM_4)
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

void initLSD(spi_device_handle_t spi, i2c_master_dev_handle_t i2c) {
    // hw reset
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
    lsdWriteCMD(spi, 2, (uint8_t[]){0x51, 0x66});  // Write Display Brightness

    ESP_LOGI(TAG, "INIT DONE!");

    // // read state
    // uint8_t rx_buf[2];
    // memset(rx_buf, 0, 2);
    // spi_transaction_t t;
    // memset(&t, 0, sizeof(t));
    // t.cmd = 0x03;                  // Command to send (e.g., 0x03 for "read")
    // t.length = 8 * 3;              // 24 bit status cmd
    // t.tx_buffer = (uint8_t[]){0x00, 0x0A, 0x00}; // Data to send (after command)
    // t.rxlength = 2*8;
    // t.rx_buffer = rx_buf;

    // // Execute the transaction
    // ESP_ERROR_CHECK(spi_device_polling_transmit(spi, &t));
    // ESP_LOGI(TAG, "status: %i, %i", rx_buf[0], rx_buf[1]);
}

void AMOLED_Block_Write(spi_device_handle_t spi, uint16_t Xstart, uint16_t Xend, uint16_t Ystart, uint16_t Yend){
	Xstart=Xstart+0x08;
	Xend=Xend+0x08;
	lsdWriteCMD(spi, 5, (uint8_t[]){0x2A, Xstart>>8, Xstart&0xff, Xend>>8, Xend&0xff}); //Set Column Start Address
	lsdWriteCMD(spi, 5, (uint8_t[]){0x2B, Ystart>>8, Ystart&0xff, Yend>>8, Yend&0xff}); //Set Row Start Address
	lsdWriteCMD(spi, 1, (uint8_t[]){0x2C});//Memory Write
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



struct Rect{
    int x1;
    int x2;
    int y1;
    int y2;
    int timestofill;
    uint32_t color;
};

#define WRITING_BUFFER_SIZE (32 * 32)
void DrawFilledRect_24bit(spi_device_handle_t spi, struct Rect rect) {
    // Set the rectangular area to fill on the display
    AMOLED_Block_Write(spi, rect.x1, rect.x2, rect.y1, rect.y2);

    // Initialize SPI transaction for the command
    spi_transaction_t t;
    memset(&t, 0, sizeof(t));

    // Start command for initiating data write on the display
    uint8_t start_command[] = {0x02, 0x00, 0x2C, 0x00};
    t.length = sizeof(start_command) * 8;      // 4 bytes * 8 bits
    t.tx_buffer = start_command;
    t.flags = SPI_TRANS_CS_KEEP_ACTIVE;

    // Acquire SPI bus (retaining CS line) and transmit start command
    spi_device_acquire_bus(spi, portMAX_DELAY);
    ESP_ERROR_CHECK(spi_device_polling_transmit(spi, &t));

    // Prepare color data in RGB format
    uint8_t color_data[3] = {
        (rect.color >> 16) & 0xFF,   // Red
        (rect.color >> 8) & 0xFF,    // Green
        rect.color & 0xFF            // Blue
    };

    // Calculate buffer size for RGB data and prepare buffer for filling the rectangle
    const int buffer_size = WRITING_BUFFER_SIZE * 3;   // RGB per pixel
    uint8_t tx_buffer[buffer_size];
    for (int i = 0; i < buffer_size; i += 3) {
        memcpy(&tx_buffer[i], color_data, 3);
    }

    // Set up SPI transaction for color data
    t.tx_buffer = tx_buffer;
    t.length = buffer_size * 8;                       // Convert byte length to bits
    t.flags = SPI_TRANS_CS_KEEP_ACTIVE;

    // Send the color data multiple times to fill the entire rectangle
    for (int i = 0; i < rect.timestofill; i++) {
        ESP_ERROR_CHECK(spi_device_polling_transmit(spi, &t));
    }

    // Release the SPI bus after finishing the transaction
    spi_device_release_bus(spi);

    // Log message (optional)
    // ESP_LOGI(TAG, "FILL DONE Rect!");
}





#define START_PX_1 57  // i think hard code is more faster that calculate sqrt every time, boot or idk
#define END_PX_1 409
#define AMOUNT_1 121
void app_main() {
// init SPI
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
        .flags = SPI_DEVICE_NO_DUMMY | SPI_DEVICE_HALFDUPLEX,  // SPI_DEVICE_HALFDUPLEX
    };
    spi_device_handle_t spi_lcd_handle;
    ESP_ERROR_CHECK(spi_bus_add_device(LCD_SPI_HOST, &lcd_interface_conf, &spi_lcd_handle));
    ESP_LOGI(TAG, "Spi device added!");
// i2c init
    i2c_master_bus_config_t i2c_mst_config = {
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .i2c_port = 0,
        .scl_io_num = 21,
        .sda_io_num = 8,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };

    i2c_master_bus_handle_t bus_handle;
    ESP_ERROR_CHECK(i2c_new_master_bus(&i2c_mst_config, &bus_handle));

    i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = 0x21,
        .scl_speed_hz = 100000,
    };

    i2c_master_dev_handle_t dev_handle;
    ESP_ERROR_CHECK(i2c_master_bus_add_device(bus_handle, &dev_cfg, &dev_handle));

    uint8_t init_pin_buf[] = {0b00000011, 0b11110101}; //Init register

    ESP_ERROR_CHECK(i2c_master_transmit(dev_handle, init_pin_buf, 2, -1)); //Init reset pin

    initLSD(spi_lcd_handle, dev_handle);
// Draw
    struct Rect rect = {
        .x1 = START_PX_1,
        .x2 = END_PX_1,
        .y1 = START_PX_1,
        .y2 = END_PX_1,
        .timestofill = AMOUNT_1,
        .color = 0x00FFFF
    };
    DrawFilledRect_24bit(spi_lcd_handle, rect);
}

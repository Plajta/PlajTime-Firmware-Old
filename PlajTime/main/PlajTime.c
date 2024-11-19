#include "driver/spi_common.h"
#include "esp_log.h"
#include <stdbool.h>
#include <stdint.h>
#include <sys/types.h>
#include "driver/i2c_types.h"
#include "driver/i2c_master.h"
#include "amoled_co5300.h"
#include "i2c.h"
static const char *TAG = "PlajTime";

#define LCD_SPI_HOST    SPI2_HOST

#define LCD_PIN_CS            (GPIO_NUM_10)
#define LCD_PIN_CLK           (GPIO_NUM_6)
#define LCD_PIN_DATA0         (GPIO_NUM_2)
#define LCD_PIN_DATA1         (GPIO_NUM_7)
#define LCD_PIN_DATA2         (GPIO_NUM_5)
#define LCD_PIN_DATA3         (GPIO_NUM_4)

#define LCD_BIT_PER_PIXEL   (24)

void app_main() {
// init SPI
    spi_bus_config_t spi_bus_conf = {
        .sclk_io_num = LCD_PIN_CLK,
        .data0_io_num = LCD_PIN_DATA0,
        .data1_io_num = LCD_PIN_DATA1,
        .data2_io_num = LCD_PIN_DATA2,
        .data3_io_num = LCD_PIN_DATA3,
        .max_transfer_sz = LCD_H_RES * LCD_V_RES * LCD_BIT_PER_PIXEL / 8,
    };
    ESP_ERROR_CHECK(spi_bus_initialize(LCD_SPI_HOST, &spi_bus_conf, SPI_DMA_CH_AUTO));
    ESP_LOGI(TAG, "Spi bus inited!");
    i2c_master_bus_handle_t i2c_bus = init_i2c();
    i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = 0x21,
        .scl_speed_hz = 100000,
    };
    i2c_master_dev_handle_t i2c_handle;
    ESP_ERROR_CHECK(i2c_master_bus_add_device(i2c_bus, &dev_cfg, &i2c_handle));
    uint8_t init_pin_buf[] = {0b00000011, 0b11110101}; //Init register
    ESP_ERROR_CHECK(i2c_master_transmit(i2c_handle, init_pin_buf, 2, -1)); //Init reset pin
    spi_device_handle_t spi = init_CO5300(i2c_handle);
    Fill_Display_24bit_Optimized(spi, 0xFFFFFF);
}
